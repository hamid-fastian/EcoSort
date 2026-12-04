const http = require('http');
const fs = require('fs');
const path = require('path');
const { spawn } = require('child_process');
const readline = require('readline');

const PORT = Number(process.env.PORT) || 8080;
const BRIDGE_EXE = path.join(__dirname, 'ecosort_bridge.exe');
const FRONTEND_DIR = path.join(__dirname, 'frontend');

const MIME_TYPES = {
  '.html': 'text/html; charset=utf-8',
  '.css': 'text/css; charset=utf-8',
  '.js': 'application/javascript; charset=utf-8',
  '.json': 'application/json; charset=utf-8',
  '.svg': 'image/svg+xml',
  '.png': 'image/png',
  '.jpg': 'image/jpeg',
  '.jpeg': 'image/jpeg',
  '.ico': 'image/x-icon',
};

function sanitizeField(val) {
  return String(val ?? '')
    .replace(/[\t\r\n]/g, ' ')
    .trim();
}

class CppBridgeClient {
  constructor(exePath) {
    this.exePath = exePath;
    this.proc = null;
    this.rl = null;
    this.pending = [];
    this.queue = Promise.resolve();
    this.start();
  }

  start() {
    if (!fs.existsSync(this.exePath)) {
      throw new Error(`Compiled C++ bridge not found at ${this.exePath}`);
    }
    this.proc = spawn(this.exePath, [], {
      cwd: __dirname,
      stdio: ['pipe', 'pipe', 'pipe'],
    });

    this.rl = readline.createInterface({ input: this.proc.stdout });
    this.rl.on('line', (line) => {
      const next = this.pending.shift();
      if (!next) return;
      try {
        const parsed = JSON.parse(line);
        next.resolve(parsed);
      } catch (err) {
        next.reject(new Error(`Invalid JSON from C++ bridge: ${err.message}`));
      }
    });

    this.proc.stderr.on('data', (chunk) => {
      process.stderr.write(`[C++ bridge stderr] ${chunk}`);
    });

    this.proc.on('exit', (code, signal) => {
      while (this.pending.length > 0) {
        const item = this.pending.shift();
        item.reject(new Error(`C++ bridge exited (code=${code}, signal=${signal})`));
      }
      this.proc = null;
      this.rl = null;
    });
  }

  send(commandLine) {
    const run = () =>
      new Promise((resolve, reject) => {
        if (!this.proc || this.proc.killed) {
          try {
            this.start();
          } catch (e) {
            return reject(e);
          }
        }
        this.pending.push({ resolve, reject });
        this.proc.stdin.write(`${commandLine}\n`, (err) => {
          if (err) {
            const idx = this.pending.findIndex((p) => p.resolve === resolve);
            if (idx !== -1) this.pending.splice(idx, 1);
            reject(err);
          }
        });
      });

    this.queue = this.queue.then(run, run);
    return this.queue;
  }

  close() {
    if (this.proc && !this.proc.killed) {
      try {
        this.proc.stdin.write('QUIT\n');
      } catch (_) {}
      this.proc.kill();
    }
  }
}

const bridge = new CppBridgeClient(BRIDGE_EXE);

function readJsonBody(req) {
  return new Promise((resolve, reject) => {
    let raw = '';
    req.on('data', (chunk) => {
      raw += chunk;
      if (raw.length > 1024 * 1024) {
        reject(new Error('Request body too large'));
        req.destroy();
      }
    });
    req.on('end', () => {
      if (!raw.trim()) return resolve({});
      try {
        resolve(JSON.parse(raw));
      } catch (e) {
        reject(new Error('Invalid JSON request body'));
      }
    });
    req.on('error', reject);
  });
}

function sendJson(res, statusCode, payload) {
  const body = JSON.stringify(payload);
  res.writeHead(statusCode, {
    'Content-Type': 'application/json; charset=utf-8',
    'Cache-Control': 'no-store',
  });
  res.end(body);
}

function serveStatic(reqPath, res) {
  let rel = reqPath === '/' ? 'index.html' : reqPath.replace(/^\/+/, '');
  rel = decodeURIComponent(rel);
  const fullPath = path.resolve(FRONTEND_DIR, rel);
  if (!fullPath.startsWith(FRONTEND_DIR)) {
    res.writeHead(403, { 'Content-Type': 'text/plain; charset=utf-8' });
    res.end('Forbidden');
    return;
  }
  fs.readFile(fullPath, (err, data) => {
    if (err) {
      res.writeHead(404, { 'Content-Type': 'text/plain; charset=utf-8' });
      res.end('Not found');
      return;
    }
    const ext = path.extname(fullPath).toLowerCase();
    res.writeHead(200, {
      'Content-Type': MIME_TYPES[ext] || 'application/octet-stream',
      'Cache-Control': 'no-cache',
    });
    res.end(data);
  });
}

const server = http.createServer(async (req, res) => {
  const urlObj = new URL(req.url, `http://${req.headers.host || 'localhost'}`);
  const pathname = urlObj.pathname;

  try {
    if (req.method === 'GET' && pathname === '/api/state') {
      const result = await bridge.send('GET_STATE');
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/bins') {
      const body = await readJsonBody(req);
      const binId = Number(body.binId);
      const location = sanitizeField(body.location);
      const type = sanitizeField(body.type);
      if (!Number.isInteger(binId) || !location || !type) {
        return sendJson(res, 400, { ok: false, error: 'binId (integer), location, and type are required.' });
      }
      const result = await bridge.send(`ADD_BIN\t${binId}\t${location}\t${type}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/roads') {
      const body = await readJsonBody(req);
      const b1 = Number(body.binId1);
      const b2 = Number(body.binId2);
      const dist = Number(body.distance);
      if (!Number.isInteger(b1) || !Number.isInteger(b2) || !Number.isInteger(dist)) {
        return sendJson(res, 400, { ok: false, error: 'binId1, binId2, and distance (integers) are required.' });
      }
      const result = await bridge.send(`ADD_ROAD\t${b1}\t${b2}\t${dist}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/trucks') {
      const body = await readJsonBody(req);
      const truckId = Number(body.truckId);
      const driver = sanitizeField(body.driver);
      const available = body.available === false ? '0' : '1';
      const startingBinId = Number(body.startingBinId);
      if (!Number.isInteger(truckId) || !driver || !Number.isInteger(startingBinId)) {
        return sendJson(res, 400, { ok: false, error: 'truckId, driver, and startingBinId are required.' });
      }
      const result = await bridge.send(`INSERT_TRUCK\t${truckId}\t${driver}\t${available}\t${startingBinId}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/requests') {
      const body = await readJsonBody(req);
      const requestId = Number(body.requestId);
      const binId = Number(body.binId);
      const priority = Number(body.priority ?? 1);
      const status = sanitizeField(body.status || 'Pending') || 'Pending';
      if (!Number.isInteger(requestId) || !Number.isInteger(binId) || !Number.isInteger(priority)) {
        return sendJson(res, 400, { ok: false, error: 'requestId, binId, and priority (integers) are required.' });
      }
      const result = await bridge.send(`CREATE_REQUEST\t${requestId}\t${binId}\t${priority}\t${status}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/requests/process-highest') {
      const result = await bridge.send('PROCESS_HIGHEST');
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/requests/process') {
      const body = await readJsonBody(req);
      const requestId = Number(body.requestId);
      if (!Number.isInteger(requestId)) {
        return sendJson(res, 400, { ok: false, error: 'requestId (integer) is required.' });
      }
      const result = await bridge.send(`PROCESS_REQUEST\t${requestId}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/requests/complete') {
      const body = await readJsonBody(req);
      const requestId = Number(body.requestId);
      if (!Number.isInteger(requestId)) {
        return sendJson(res, 400, { ok: false, error: 'requestId (integer) is required.' });
      }
      const result = await bridge.send(`COMPLETE_REQUEST\t${requestId}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/requests/status') {
      const body = await readJsonBody(req);
      const requestId = Number(body.requestId);
      const status = sanitizeField(body.status);
      if (!Number.isInteger(requestId) || !status) {
        return sendJson(res, 400, { ok: false, error: 'requestId and status are required.' });
      }
      const result = await bridge.send(`UPDATE_REQUEST_STATUS\t${requestId}\t${status}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'GET' && pathname.startsWith('/api/search/bin/')) {
      const id = Number(pathname.split('/').pop());
      if (!Number.isInteger(id)) {
        return sendJson(res, 400, { ok: false, error: 'Invalid bin ID.' });
      }
      const result = await bridge.send(`FIND_BIN\t${id}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'GET' && pathname.startsWith('/api/search/request/')) {
      const id = Number(pathname.split('/').pop());
      if (!Number.isInteger(id)) {
        return sendJson(res, 400, { ok: false, error: 'Invalid request ID.' });
      }
      const result = await bridge.send(`FIND_REQUEST\t${id}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'GET' && pathname.startsWith('/api/dijkstra/')) {
      const id = Number(pathname.split('/').pop());
      if (!Number.isInteger(id)) {
        return sendJson(res, 400, { ok: false, error: 'Invalid source bin ID.' });
      }
      const result = await bridge.send(`SHORTEST_DISTANCES\t${id}`);
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/reset-demo') {
      const result = await bridge.send('RESET_DEMO');
      return sendJson(res, 200, result);
    }

    if (req.method === 'POST' && pathname === '/api/reset-empty') {
      const result = await bridge.send('RESET_EMPTY');
      return sendJson(res, 200, result);
    }

    if (req.method === 'GET') {
      return serveStatic(pathname, res);
    }

    sendJson(res, 404, { ok: false, error: 'Endpoint not found' });
  } catch (err) {
    sendJson(res, 500, { ok: false, error: err.message });
  }
});

process.on('SIGINT', () => {
  bridge.close();
  process.exit(0);
});
process.on('SIGTERM', () => {
  bridge.close();
  process.exit(0);
});

server.listen(PORT, '127.0.0.1', () => {
  console.log(`EcoSort Web UI & C++ Bridge listening at http://localhost:${PORT}`);
});
