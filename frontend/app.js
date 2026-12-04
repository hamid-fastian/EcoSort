(() => {
  const SVG_NS = 'http://www.w3.org/2000/svg';
  const POS_STORAGE_KEY = 'ecosort_map_positions_v2';

  const DEFAULT_POS = {
    101: { x: 105, y: 185 },
    102: { x: 245, y: 88 },
    103: { x: 385, y: 180 },
    104: { x: 250, y: 278 },
    105: { x: 530, y: 175 },
  };

  const WASTE_SAMPLES = [
    {
      id: 'plastic',
      name: 'Plastic Bottle',
      category: 'Plastic',
      emoji: '🧴',
      confidence: 96,
      binName: 'Blue Bin',
      binClass: 'bin-blue',
      tip: 'Rinse bottle and crush to save bin space before placing in the Blue Recycling Bin.',
    },
    {
      id: 'paper',
      name: 'Cardboard Box',
      category: 'Paper',
      emoji: '📦',
      confidence: 94,
      binName: 'Yellow Bin',
      binClass: 'bin-yellow',
      tip: 'Flatten cardboard boxes and keep dry before placing in the Yellow Paper Bin.',
    },
    {
      id: 'glass',
      name: 'Glass Jar',
      category: 'Glass',
      emoji: '🫙',
      confidence: 95,
      binName: 'Teal Bin',
      binClass: 'bin-teal',
      tip: 'Remove metal lids and rinse jars before recycling in the Teal Glass Bin.',
    },
    {
      id: 'metal',
      name: 'Aluminum Can',
      category: 'Metal',
      emoji: '🥫',
      confidence: 93,
      binName: 'Purple Bin',
      binClass: 'bin-purple',
      tip: 'Empty liquid completely and place aluminum or steel cans in the Purple Metal Bin.',
    },
    {
      id: 'organic',
      name: 'Organic Scraps',
      category: 'Organic',
      emoji: '🍎',
      confidence: 98,
      binName: 'Green Bin',
      binClass: 'bin-green',
      tip: 'Compostable food peels and garden waste belong in the Green Organic Bin.',
    },
    {
      id: 'ewaste',
      name: 'Old Smartphone',
      category: 'E-Waste',
      emoji: '📱',
      confidence: 91,
      binName: 'Amber Bin',
      binClass: 'bin-amber',
      tip: 'Never mix batteries or electronics with general waste—use the Amber E-Waste Bin.',
    },
  ];

  const DONUT_COLORS = {
    Plastic: '#38bdf8',
    Paper: '#facc15',
    Glass: '#2dd4bf',
    Metal: '#a78bfa',
    Organic: '#22c55e',
    'E-Waste': '#f59e0b',
    Others: '#94a3b8',
  };

  let appState = null;
  let selectedPriority = 'Medium';
  let selectedSample = WASTE_SAMPLES[0];
  let activeRoute = null; // { route: number[], totalDistance: number, label: string }
  let ecoPoints = 150;
  let notifications = [
    { icon: '✅', title: 'City collection network initialized', time: 'Just now' },
    { icon: '🚛', title: '3 collection trucks ready across city sectors', time: '2m ago' },
    { icon: '🧭', title: 'Route optimizer online for priority pickups', time: '5m ago' },
  ];
  let nodePositions = loadPositions();
  let dragState = null;

  const $ = (id) => document.getElementById(id);

  function loadPositions() {
    try {
      const raw = localStorage.getItem(POS_STORAGE_KEY);
      return raw ? JSON.parse(raw) : {};
    } catch {
      return {};
    }
  }

  function savePositions() {
    try {
      localStorage.setItem(POS_STORAGE_KEY, JSON.stringify(nodePositions));
    } catch {}
  }

  function getNodePos(bin, index, total) {
    if (nodePositions[bin.binId]) return nodePositions[bin.binId];
    if (DEFAULT_POS[bin.binId]) {
      nodePositions[bin.binId] = { ...DEFAULT_POS[bin.binId] };
      return nodePositions[bin.binId];
    }
    const cx = 320;
    const cy = 180;
    const rx = 215;
    const ry = 115;
    const angle = ((2 * Math.PI) / Math.max(total, 1)) * index - Math.PI / 2;
    const pos = {
      x: Math.round(cx + rx * Math.cos(angle)),
      y: Math.round(cy + ry * Math.sin(angle)),
    };
    nodePositions[bin.binId] = pos;
    return pos;
  }

  function showToast(message, variant = 'info') {
    if (!$('prefSoundToast').checked && variant === 'info') return;
    const container = $('toastContainer');
    const el = document.createElement('div');
    el.className = `toast ${variant}`;
    el.textContent = message;
    container.appendChild(el);
    setTimeout(() => el.remove(), 4000);
  }

  function addNotification(icon, title) {
    notifications.unshift({ icon, title, time: 'Just now' });
    if (notifications.length > 10) notifications.pop();
    renderNotifications();
  }

  function setOnlineStatus(online) {
    const dot = $('serviceStatusDot');
    const lbl = $('serviceStatusLabel');
    const sDot = $('settingsStatusDot');
    const sTxt = $('settingsStatusText');
    dot.classList.toggle('offline', !online);
    sDot.classList.toggle('offline', !online);
    lbl.textContent = online ? 'System Online' : 'Disconnected';
    sTxt.textContent = online ? 'Connected to EcoSort Service' : 'Unable to reach local server';
  }

  async function apiCall(url, options = {}) {
    try {
      const res = await fetch(url, {
        headers: { 'Content-Type': 'application/json' },
        ...options,
      });
      const data = await res.json();
      setOnlineStatus(true);
      if (!data.ok && data.error) {
        showToast(data.error, 'error');
      }
      if (data.state) {
        appState = data.state;
        renderAll();
      }
      return data;
    } catch (err) {
      setOnlineStatus(false);
      showToast(`Connection issue: ${err.message}`, 'error');
      throw err;
    }
  }

  function switchPage(pageName) {
    document.querySelectorAll('.page-view').forEach((v) => v.classList.remove('active'));
    document.querySelectorAll('.sidebar-nav .nav-item').forEach((n) => {
      n.classList.toggle('active', n.dataset.page === pageName);
    });
    const target = $(`page-${pageName}`);
    if (target) target.classList.add('active');
    $('sidebar').classList.remove('open');

    if (pageName === 'routes' && appState) {
      renderRoutesMap();
      if (!activeRoute && appState.bins.length >= 2) {
        exploreBetweenBins(appState.bins[0].binId, appState.bins[appState.bins.length - 1].binId);
      }
    }
  }

  function renderAll() {
    if (!appState) return;
    renderHomeDashboard();
    renderClassifyPage();
    renderRequestsPage();
    renderRoutesPage();
    renderAnalyticsPage();
    renderSettingsPage();
    renderNotifications();
  }

  function priorityLabel(num) {
    if (num >= 7) return { text: 'High', cls: 'prio-text-high' };
    if (num >= 4) return { text: 'Medium', cls: 'prio-text-med' };
    return { text: 'Low', cls: 'prio-text-low' };
  }

  function priorityNumber(label) {
    if (label === 'High') return 9;
    if (label === 'Low') return 2;
    return 5;
  }

  function formatStatus(status) {
    const s = (status || '').toLowerCase();
    if (s === 'complete' || s === 'completed') return { text: 'Complete', cls: 'st-complete' };
    if (s === 'assigned') return { text: 'Assigned', cls: 'st-assigned' };
    if (s === 'cancelled') return { text: 'Cancelled', cls: 'st-cancelled' };
    return { text: 'Pending', cls: 'st-pending' };
  }

  function renderHomeDashboard() {
    const { bins, requests, trucks } = appState;
    const pending = requests.filter((r) => r.status === 'Pending');
    const assigned = requests.filter((r) => r.status === 'Assigned');
    const completed = requests.filter((r) => r.status.toLowerCase() === 'complete');
    const availTrucks = trucks.filter((t) => t.available).length;

    const totalTons = (2.5 + completed.length * 0.4).toFixed(1);
    const recycleRate = Math.min(99, 90 + completed.length * 2);

    $('heroTotalTons').textContent = `${totalTons} Tons`;
    $('heroRecycleRate').textContent = `${recycleRate}%`;
    $('heroActiveRequests').textContent = String(pending.length + assigned.length);
    $('navPendingBadge').textContent = String(pending.length + assigned.length);

    $('homeSnapBins').textContent = String(bins.length);
    $('homeSnapTrucks').textContent = `${availTrucks} / ${trucks.length}`;
    $('homeSnapPending').textContent = String(pending.length);
    $('homeSnapCompleted').textContent = String(completed.length);

    if (activeRoute && activeRoute.route && activeRoute.route.length) {
      const names = activeRoute.route.map((id) => {
        const b = bins.find((x) => x.binId === id);
        return b ? b.location : `Bin ${id}`;
      });
      $('homeSnapRouteText').textContent = `${names.join(' → ')} (${activeRoute.totalDistance} km)`;
    } else {
      $('homeSnapRouteText').textContent = pending.length
        ? `Next up: Bin ${pending[0].binId} (${pending[0].status})`
        : 'All pending pickups cleared!';
    }

    renderEcoPoints();
  }

  function renderEcoPoints() {
    $('ecoPointsDisplay').textContent = `${ecoPoints} Eco Points`;
    const nextGoal = Math.ceil((ecoPoints + 1) / 100) * 100;
    const pct = Math.min(100, Math.round(((ecoPoints % 100) / 100) * 100) || 100);
    $('ecoRankProgress').style.width = `${pct}%`;
    $('ecoNextReward').textContent = `${nextGoal - ecoPoints} pts to next Eco Milestone`;
    $('pageEcoPoints').textContent = `${ecoPoints} Eco Points`;
  }

  function renderNotifications() {
    const list = $('homeNotifList');
    list.innerHTML = notifications
      .map(
        (n) => `
      <li class="notif-item">
        <span>${n.icon}</span>
        <div>
          <strong>${escapeHtml(n.title)}</strong>
          <span>${escapeHtml(n.time)}</span>
        </div>
      </li>`
      )
      .join('');
  }

  function renderClassifyPage() {
    const grid = $('classifySampleGrid');
    grid.innerHTML = WASTE_SAMPLES.map(
      (s) => `
      <button type="button" class="sample-card-btn ${selectedSample.id === s.id ? 'active' : ''}" data-sample="${s.id}">
        <span style="font-size:1.5rem;">${s.emoji}</span>
        <span>${s.name}</span>
      </button>`
    ).join('');

    grid.querySelectorAll('.sample-card-btn').forEach((btn) => {
      btn.addEventListener('click', () => {
        selectedSample = WASTE_SAMPLES.find((x) => x.id === btn.dataset.sample) || WASTE_SAMPLES[0];
        $('classifyPreviewImg').classList.add('hidden');
        $('classifyPreviewEmoji').classList.remove('hidden');
        renderClassifyPage();
      });
    });

    $('classifyPreviewEmoji').textContent = selectedSample.emoji;
    $('clsDetailEmoji').textContent = selectedSample.emoji;
    $('clsDetailCategory').textContent = selectedSample.category;
    $('clsDetailConf').textContent = `${selectedSample.confidence}% Confidence`;
    $('clsDetailConfPct').textContent = `${selectedSample.confidence}%`;
    $('clsDetailBar').style.width = `${selectedSample.confidence}%`;

    const binBadge = $('clsDetailBinBadge');
    binBadge.className = `bin-color-pill ${selectedSample.binClass}`;
    binBadge.textContent = `🗑️ ${selectedSample.binName}`;
    $('clsDetailTip').textContent = selectedSample.tip;
  }

  function renderRequestsPage() {
    const { bins, requests, trucks } = appState;

    // Populate location datalist suggestions
    $('locationSuggestions').innerHTML = bins
      .map((b) => `<option value="${escapeHtml(b.location)}">Bin ${b.binId} (${escapeHtml(b.type)})</option>`)
      .join('');

    const totalActive = requests.filter((r) => r.status === 'Pending' || r.status === 'Assigned').length;
    $('pageReqCountBadge').textContent = `${requests.length} Total (${totalActive} Active)`;

    const tbody = $('pageQueueBody');
    if (requests.length === 0) {
      tbody.innerHTML = `<tr><td colspan="7" style="text-align:center;padding:22px;color:#64748b;">No collection requests in queue. Submit one on the left!</td></tr>`;
    } else {
      tbody.innerHTML = requests
        .map((r) => {
          const bin = bins.find((b) => b.binId === r.binId);
          const locName = bin ? `${bin.location} (#${bin.binId})` : `Bin #${r.binId}`;
          const wasteName = bin ? bin.type : 'General';
          const prio = priorityLabel(r.priority);
          const st = formatStatus(r.status);
          const truckObj = r.assignedTruckId !== -1 ? trucks.find((t) => t.truckId === r.assignedTruckId) : null;
          const truckLabel = truckObj
            ? `Truck #${truckObj.truckId} (${truckObj.driver})`
            : r.assignedTruckId !== -1
            ? `Truck #${r.assignedTruckId}`
            : 'Unassigned';

          let actions = '';
          if (r.status === 'Pending') {
            actions += `<button class="tbl-btn dispatch" data-act="dispatch" data-id="${r.requestId}">Dispatch</button> `;
            actions += `<button class="tbl-btn cancel" data-act="cancel" data-id="${r.requestId}">Cancel</button>`;
          } else if (r.status === 'Assigned') {
            actions += `<button class="tbl-btn complete" data-act="complete" data-id="${r.requestId}">Complete</button>`;
          } else {
            actions = `<span style="color:#64748b;">Done</span>`;
          }

          return `
            <tr>
              <td><strong>#${r.requestId}</strong></td>
              <td>${escapeHtml(locName)}</td>
              <td>${escapeHtml(wasteName)}</td>
              <td><span class="${prio.cls}">${prio.text}</span></td>
              <td><span class="status-badge ${st.cls}">${st.text}</span></td>
              <td>${escapeHtml(truckLabel)}</td>
              <td>${actions}</td>
            </tr>`;
        })
        .join('');

      tbody.querySelectorAll('button[data-act]').forEach((btn) => {
        btn.addEventListener('click', () => handleRequestRowAction(btn.dataset.act, Number(btn.dataset.id)));
      });
    }

    renderFleetList('pageFleetList');
  }

  function renderFleetList(containerId) {
    const el = $(containerId);
    const { trucks, bins } = appState;
    if (trucks.length === 0) {
      el.innerHTML = `<div class="muted-label">No trucks registered yet.</div>`;
      return;
    }
    el.innerHTML = trucks
      .map((t) => {
        const bin = bins.find((b) => b.binId === t.binId);
        const loc = bin ? bin.location : `Point ${t.binId}`;
        return `
        <div class="fleet-card">
          <div>
            <strong>🚛 Truck #${t.truckId} · ${escapeHtml(t.driver)}</strong>
            <div class="muted-label">At ${escapeHtml(loc)}</div>
          </div>
          <span class="status-badge ${t.available ? 'st-complete' : 'st-assigned'}">${t.available ? 'Available' : 'In Transit'}</span>
        </div>`;
      })
      .join('');
  }

  async function handleRequestRowAction(act, reqId) {
    if (act === 'dispatch') {
      const res = await apiCall('/api/requests/process', {
        method: 'POST',
        body: JSON.stringify({ requestId: reqId }),
      });
      if (res.extra && res.extra.route) {
        activeRoute = {
          route: res.extra.route,
          totalDistance: res.extra.totalDistance,
          label: `Dispatched Route for Request #${reqId}`,
        };
        addNotification('🚛', `Truck dispatched for Request #${reqId} (${res.extra.totalDistance} km)`);
        showToast(`Truck dispatched! Route distance: ${res.extra.totalDistance} km.`);
        if ($('prefAutoRoute').checked) {
          renderRoutesPage();
        }
      } else {
        showToast('No available truck can currently reach that location.', 'warn');
      }
    } else if (act === 'complete') {
      await apiCall('/api/requests/complete', {
        method: 'POST',
        body: JSON.stringify({ requestId: reqId }),
      });
      ecoPoints += 25;
      addNotification('✅', `Collection completed for Request #${reqId} (+25 Eco Points)`);
      showToast(`Collection #${reqId} completed! +25 Eco Points earned.`);
      renderAll();
    } else if (act === 'cancel') {
      await apiCall('/api/requests/status', {
        method: 'POST',
        body: JSON.stringify({ requestId: reqId, status: 'Cancelled' }),
      });
      addNotification('ℹ️', `Request #${reqId} was cancelled`);
      showToast(`Request #${reqId} cancelled.`, 'warn');
    }
  }

  function renderRoutesPage() {
    const { bins, requests, graph } = appState;
    const binOptions = bins.map((b) => `<option value="${b.binId}">${escapeHtml(b.location)} (Bin ${b.binId})</option>`).join('');

    ['explorerFromSelect', 'explorerToSelect', 'addRoadFrom', 'addRoadTo'].forEach((id) => {
      const sel = $(id);
      const prev = sel.value;
      sel.innerHTML = binOptions || '<option value="">No locations</option>';
      if (prev && bins.some((b) => String(b.binId) === prev)) {
        sel.value = prev;
      } else if ((id === 'explorerToSelect' || id === 'addRoadTo') && bins.length > 1) {
        sel.value = String(bins[bins.length - 1].binId);
      }
    });

    const activeReqs = requests.filter((r) => r.status === 'Pending' || r.status === 'Assigned');
    const reqSel = $('explorerRequestSelect');
    reqSel.innerHTML =
      `<option value="">— Select Request —</option>` +
      activeReqs
        .map((r) => {
          const b = bins.find((x) => x.binId === r.binId);
          return `<option value="${r.requestId}">Req #${r.requestId} → ${b ? escapeHtml(b.location) : 'Bin ' + r.binId}</option>`;
        })
        .join('');

    // Connected Locations & Roads list
    const neighborsEl = $('routeNeighborsList');
    if (graph.adjList.length === 0) {
      neighborsEl.innerHTML = `<div class="muted-label">No locations on the map yet.</div>`;
    } else {
      neighborsEl.innerHTML = graph.adjList
        .map((node) => {
          const b = bins.find((x) => x.binId === node.binId);
          const title = b ? `${b.location} (Bin ${b.binId})` : `Bin ${node.binId}`;
          const pills = node.neighbors.length
            ? node.neighbors
                .map((n) => {
                  const nb = bins.find((x) => x.binId === n.binId);
                  return `<span class="neighbor-pill">${nb ? escapeHtml(nb.location) : 'Bin ' + n.binId} · ${n.weight} km</span>`;
                })
                .join('')
            : `<span class="muted-label">No roads connected</span>`;
          return `
            <div class="neighbor-item">
              <strong>${escapeHtml(title)}</strong>
              <div class="neighbor-pills">${pills}</div>
            </div>`;
        })
        .join('');
    }

    renderRoutesMap();
    renderRouteSummary();
  }

  function renderRouteSummary() {
    const stepsEl = $('routeSummarySteps');
    const distEl = $('routeSummaryDist');
    const timeEl = $('routeSummaryTime');
    const titleEl = $('routeSummaryTitle');

    if (!activeRoute || !activeRoute.route || activeRoute.route.length === 0) {
      titleEl.textContent = 'Optimized Route Order';
      stepsEl.innerHTML = `<li style="color:#70948e;">Choose Start & Destination or an Active Request above to view route steps.</li>`;
      distEl.textContent = '—';
      timeEl.textContent = '—';
      return;
    }

    titleEl.textContent = activeRoute.label || 'Optimized Route Order';
    stepsEl.innerHTML = activeRoute.route
      .map((id) => {
        const b = appState.bins.find((x) => x.binId === id);
        return `<li>${b ? `${escapeHtml(b.location)} (Bin ${b.binId})` : `Bin ${id}`}</li>`;
      })
      .join('');
    distEl.textContent = `${activeRoute.totalDistance} km`;
    timeEl.textContent = `${Math.max(4, Math.round(activeRoute.totalDistance * 3.2))} min`;
  }

  function isEdgeHighlighted(binA, binB) {
    if (!activeRoute || !activeRoute.route || activeRoute.route.length < 2) return false;
    const r = activeRoute.route;
    for (let i = 0; i < r.length - 1; i++) {
      if ((r[i] === binA && r[i + 1] === binB) || (r[i] === binB && r[i + 1] === binA)) {
        return true;
      }
    }
    return false;
  }

  function renderRoutesMap() {
    const svg = $('routesMapSvg');
    svg.innerHTML = '';

    // Decorative subtle city map backdrop (streets, green parks, river)
    const bgLayer = createSvgEl('g');
    bgLayer.appendChild(createSvgEl('rect', { width: 640, height: 360, fill: '#eaf3ee' }));
    bgLayer.appendChild(createSvgEl('path', { d: 'M0 290 Q 190 250, 360 305 T 640 275 L 640 360 L 0 360 Z', fill: '#cfe9f7' }));
    bgLayer.appendChild(createSvgEl('rect', { x: 42, y: 34, width: 120, height: 68, rx: 14, fill: '#d6eedc' }));
    bgLayer.appendChild(createSvgEl('rect', { x: 455, y: 40, width: 135, height: 74, rx: 14, fill: '#d6eedc' }));

    // Faint grid streets
    for (let x = 80; x < 640; x += 95) {
      bgLayer.appendChild(createSvgEl('line', { x1: x, y1: 0, x2: x, y2: 360, stroke: '#ffffff', 'stroke-width': 4, opacity: 0.7 }));
    }
    for (let y = 70; y < 360; y += 85) {
      bgLayer.appendChild(createSvgEl('line', { x1: 0, y1: y, x2: 640, y2: y, stroke: '#ffffff', 'stroke-width': 4, opacity: 0.7 }));
    }
    svg.appendChild(bgLayer);

    const { bins, graph, trucks } = appState;
    if (bins.length === 0) {
      const emptyTxt = createSvgEl('text', {
        x: 320,
        y: 180,
        'text-anchor': 'middle',
        fill: '#475569',
        'font-size': 14,
        'font-weight': 600,
      });
      emptyTxt.textContent = 'No collection locations added yet.';
      svg.appendChild(emptyTxt);
      return;
    }

    const posMap = new Map();
    bins.forEach((b, i) => posMap.set(b.binId, getNodePos(b, i, bins.length)));

    // Draw edges
    const edgesLayer = createSvgEl('g');
    graph.edges.forEach((e) => {
      const p1 = posMap.get(e.fromBinId);
      const p2 = posMap.get(e.toBinId);
      if (!p1 || !p2) return;
      const hl = isEdgeHighlighted(e.fromBinId, e.toBinId);

      edgesLayer.appendChild(
        createSvgEl('line', {
          x1: p1.x,
          y1: p1.y,
          x2: p2.x,
          y2: p2.y,
          stroke: hl ? '#0284c7' : '#94a3b8',
          'stroke-width': hl ? 5 : 2.5,
          'stroke-linecap': 'round',
        })
      );

      const mx = (p1.x + p2.x) / 2;
      const my = (p1.y + p2.y) / 2;
      edgesLayer.appendChild(
        createSvgEl('rect', {
          x: mx - 18,
          y: my - 10,
          width: 36,
          height: 18,
          rx: 6,
          fill: hl ? '#0284c7' : '#ffffff',
          stroke: hl ? '#0369a1' : '#cbd5e1',
        })
      );
      const wTxt = createSvgEl('text', {
        x: mx,
        y: my + 3,
        'text-anchor': 'middle',
        fill: hl ? '#ffffff' : '#334155',
        'font-size': 10,
        'font-weight': 700,
      });
      wTxt.textContent = `${e.weight} km`;
      edgesLayer.appendChild(wTxt);
    });
    svg.appendChild(edgesLayer);

    // Draw nodes
    const nodesLayer = createSvgEl('g');
    bins.forEach((b) => {
      const pos = posMap.get(b.binId);
      const inRoute = activeRoute && activeRoute.route && activeRoute.route.includes(b.binId);
      const trucksHere = trucks.filter((t) => t.binId === b.binId);

      const g = createSvgEl('g', {
        transform: `translate(${pos.x}, ${pos.y})`,
        style: 'cursor: grab;',
      });

      if (inRoute) {
        g.appendChild(
          createSvgEl('circle', {
            r: 23,
            fill: 'rgba(2, 132, 199, 0.2)',
            stroke: '#0284c7',
            'stroke-width': 2.5,
          })
        );
      }

      g.appendChild(
        createSvgEl('circle', {
          r: 17,
          fill: '#16a34a',
          stroke: '#ffffff',
          'stroke-width': 3,
        })
      );

      const ico = createSvgEl('text', {
        y: 4,
        'text-anchor': 'middle',
        fill: '#ffffff',
        'font-size': 12,
        'font-weight': 700,
      });
      ico.textContent = '♻';
      g.appendChild(ico);

      // Location label pill below
      g.appendChild(
        createSvgEl('rect', {
          x: -44,
          y: 21,
          width: 88,
          height: 18,
          rx: 6,
          fill: 'rgba(255,255,255,0.92)',
          stroke: '#cbd5e1',
        })
      );
      const lbl = createSvgEl('text', {
        y: 33,
        'text-anchor': 'middle',
        fill: '#0f172a',
        'font-size': 10,
        'font-weight': 700,
      });
      lbl.textContent = `${b.location} (${b.binId})`;
      g.appendChild(lbl);

      // Truck badge above
      trucksHere.forEach((tr, idx) => {
        const yOff = -28 - idx * 19;
        g.appendChild(
          createSvgEl('rect', {
            x: -38,
            y: yOff - 10,
            width: 76,
            height: 17,
            rx: 8,
            fill: tr.available ? '#0284c7' : '#f59e0b',
            stroke: '#ffffff',
            'stroke-width': 1.4,
          })
        );
        const tt = createSvgEl('text', {
          x: 0,
          y: yOff + 2,
          'text-anchor': 'middle',
          fill: '#ffffff',
          'font-size': 9.5,
          'font-weight': 700,
        });
        tt.textContent = `🚛 ${tr.driver}`;
        g.appendChild(tt);
      });

      g.addEventListener('pointerdown', (e) => {
        e.stopPropagation();
        const pt = svgPt(svg, e.clientX, e.clientY);
        dragState = { binId: b.binId, sx: pt.x, sy: pt.y, ox: pos.x, oy: pos.y, moved: false };
        g.setPointerCapture(e.pointerId);
      });

      g.addEventListener('pointermove', (e) => {
        if (!dragState || dragState.binId !== b.binId) return;
        const pt = svgPt(svg, e.clientX, e.clientY);
        const dx = pt.x - dragState.sx;
        const dy = pt.y - dragState.sy;
        if (Math.hypot(dx, dy) > 4) dragState.moved = true;
        nodePositions[b.binId] = {
          x: Math.max(50, Math.min(590, Math.round(dragState.ox + dx))),
          y: Math.max(46, Math.min(312, Math.round(dragState.oy + dy))),
        };
        renderRoutesMap();
      });

      g.addEventListener('pointerup', () => {
        if (!dragState || dragState.binId !== b.binId) return;
        const wasMoved = dragState.moved;
        dragState = null;
        if (wasMoved) {
          savePositions();
        } else {
          $('explorerFromSelect').value = String(b.binId);
          const toId = Number($('explorerToSelect').value);
          if (toId && toId !== b.binId) {
            exploreBetweenBins(b.binId, toId);
          }
        }
      });

      nodesLayer.appendChild(g);
    });
    svg.appendChild(nodesLayer);
  }

  function svgPt(svg, clientX, clientY) {
    const r = svg.getBoundingClientRect();
    const vb = svg.viewBox.baseVal;
    return {
      x: ((clientX - r.left) / r.width) * vb.width,
      y: ((clientY - r.top) / r.height) * vb.height,
    };
  }

  // Computes path over appState.graph.adjList and verifies distance with C++ /api/dijkstra/:src
  async function exploreBetweenBins(fromBinId, toBinId) {
    if (!fromBinId || !toBinId) return;
    if (fromBinId === toBinId) {
      activeRoute = { route: [fromBinId], totalDistance: 0, label: 'Start and destination are the same' };
      renderRoutesMap();
      renderRouteSummary();
      return;
    }

    const dijkRes = await apiCall(`/api/dijkstra/${fromBinId}`);
    const distInfo = dijkRes.extra && dijkRes.extra.distances
      ? dijkRes.extra.distances.find((d) => d.binId === toBinId)
      : null;

    if (!distInfo || !distInfo.reachable) {
      activeRoute = null;
      showToast(`No connected road path from Bin ${fromBinId} to Bin ${toBinId}.`, 'warn');
      renderRoutesMap();
      renderRouteSummary();
      return;
    }

    const path = findShortestPathOnAdj(fromBinId, toBinId);
    const fromBin = appState.bins.find((b) => b.binId === fromBinId);
    const toBin = appState.bins.find((b) => b.binId === toBinId);

    activeRoute = {
      route: path.length ? path : [fromBinId, toBinId],
      totalDistance: distInfo.distance,
      label: `Route: ${fromBin ? fromBin.location : fromBinId} → ${toBin ? toBin.location : toBinId}`,
    };
    addNotification('🧭', `Explored route ${fromBin ? fromBin.location : fromBinId} → ${toBin ? toBin.location : toBinId} (${distInfo.distance} km)`);
    renderRoutesMap();
    renderRouteSummary();
    renderHomeDashboard();
  }

  function findShortestPathOnAdj(startBinId, destBinId) {
    const adj = new Map();
    appState.graph.adjList.forEach((node) => adj.set(node.binId, node.neighbors));
    const dist = new Map();
    const prev = new Map();
    const visited = new Set();
    appState.bins.forEach((b) => dist.set(b.binId, Infinity));
    dist.set(startBinId, 0);

    while (true) {
      let u = null;
      let best = Infinity;
      for (const [id, d] of dist.entries()) {
        if (!visited.has(id) && d < best) {
          best = d;
          u = id;
        }
      }
      if (u === null || u === destBinId) break;
      visited.add(u);
      const neighbors = adj.get(u) || [];
      for (const n of neighbors) {
        const alt = dist.get(u) + n.weight;
        if (alt < (dist.get(n.binId) ?? Infinity)) {
          dist.set(n.binId, alt);
          prev.set(n.binId, u);
        }
      }
    }

    if (!prev.has(destBinId) && startBinId !== destBinId) return [];
    const path = [];
    let cur = destBinId;
    while (cur !== undefined) {
      path.unshift(cur);
      if (cur === startBinId) break;
      cur = prev.get(cur);
    }
    return path;
  }

  function renderAnalyticsPage() {
    const { bins, requests } = appState;
    const completed = requests.filter((r) => r.status.toLowerCase() === 'complete').length;
    const totalTons = (2.5 + completed * 0.4).toFixed(1);
    const co2Tons = (6.3 + completed * 1.1).toFixed(1);

    $('pageImpactTons').textContent = `${totalTons} Tons`;
    $('pageImpactCo2').textContent = `≈ ${co2Tons} Tons`;
    $('pageEcoPoints').textContent = `${ecoPoints} Eco Points`;

    // Tally waste types from bins + requests
    const counts = { Plastic: 0, Paper: 0, Metal: 0, Others: 0 };
    bins.forEach((b) => {
      if (b.type === 'Plastic') counts.Plastic += 2;
      else if (b.type === 'Paper') counts.Paper += 2;
      else if (b.type === 'Metal') counts.Metal += 2;
      else counts.Others += 2;
    });
    requests.forEach((r) => {
      const b = bins.find((x) => x.binId === r.binId);
      const t = b ? b.type : 'Others';
      if (t === 'Plastic') counts.Plastic += 1;
      else if (t === 'Paper') counts.Paper += 1;
      else if (t === 'Metal') counts.Metal += 1;
      else counts.Others += 1;
    });

    const total = Object.values(counts).reduce((a, b) => a + b, 0) || 1;
    const entries = Object.entries(counts).map(([name, val]) => ({
      name,
      pct: Math.round((val / total) * 100),
      color: DONUT_COLORS[name] || '#94a3b8',
    }));

    const svg = $('pageDonutSvg');
    svg.innerHTML = '';
    const r = 56;
    const circ = 2 * Math.PI * r;
    let offset = 0;

    entries.forEach((seg) => {
      const len = (seg.pct / 100) * circ;
      const circle = createSvgEl('circle', {
        cx: 80,
        cy: 80,
        r,
        fill: 'none',
        stroke: seg.color,
        'stroke-width': 22,
        'stroke-dasharray': `${len} ${circ - len}`,
        'stroke-dashoffset': -offset,
        transform: 'rotate(-90 80 80)',
      });
      svg.appendChild(circle);
      offset += len;
    });

    const centerTxt = createSvgEl('text', {
      x: 80,
      y: 85,
      'text-anchor': 'middle',
      fill: '#f0fdf4',
      'font-size': 18,
      'font-weight': 800,
    });
    centerTxt.textContent = '♻️';
    svg.appendChild(centerTxt);

    $('pageDonutLegend').innerHTML = entries
      .map((e) => `<li><i style="background:${e.color};"></i><span>${e.name}</span><strong>${e.pct}%</strong></li>`)
      .join('');

    // Weekly trend bars
    const days = ['Mon', 'Tue', 'Wed', 'Thu', 'Fri', 'Sat', 'Sun'];
    const baseHeights = [42, 58, 52, 72, 80, 68, Math.min(98, 62 + completed * 12)];
    $('analyticsTrendBars').innerHTML = days
      .map(
        (d, idx) => `
      <div class="trend-col">
        <div class="trend-bar" style="height:${baseHeights[idx]}%;"></div>
        <span class="trend-lbl">${d}</span>
      </div>`
      )
      .join('');
  }

  function renderSettingsPage() {
    const sel = $('newTruckStartBin');
    sel.innerHTML = appState.bins
      .map((b) => `<option value="${b.binId}">${escapeHtml(b.location)} (Bin ${b.binId})</option>`)
      .join('');
    renderFleetList('settingsFleetList');
  }

  async function submitCollectionRequest(wasteType, priorityLabelStr, locationText, confirmPrefix) {
    const cleanLoc = locationText.trim();
    if (!cleanLoc) return;

    const { bins, requests } = appState;
    let targetBin = bins.find(
      (b) =>
        b.location.toLowerCase() === cleanLoc.toLowerCase() ||
        String(b.binId) === cleanLoc
    );

    const activeOnBin = targetBin
      ? requests.find((r) => r.binId === targetBin.binId && (r.status === 'Pending' || r.status === 'Assigned'))
      : null;

    if (targetBin && activeOnBin) {
      // Allow user to submit new block/location cleanly or inform clearly
      $(`${confirmPrefix}ConfirmTitle`).textContent = 'Active Request Exists';
      $(`${confirmPrefix}ConfirmMsg`).textContent = `${targetBin.location} already has Request #${activeOnBin.requestId} (${activeOnBin.status}). Dispatch or complete it, or enter a new block name.`;
      showToast(`${targetBin.location} already has an active pickup request.`, 'warn');
      return;
    }

    if (!targetBin) {
      if (bins.length >= 25) {
        showToast('Maximum city collection points reached.', 'warn');
        return;
      }
      const nextBinId = bins.reduce((m, b) => Math.max(m, b.binId), 100) + 1;
      await apiCall('/api/bins', {
        method: 'POST',
        body: JSON.stringify({ binId: nextBinId, location: cleanLoc, type: wasteType }),
      });

      // Connect newly added location to the nearest/last existing bin so trucks can route to it
      if (bins.length > 0) {
        const anchorBin = bins[bins.length - 1];
        await apiCall('/api/roads', {
          method: 'POST',
          body: JSON.stringify({ binId1: anchorBin.binId, binId2: nextBinId, distance: 4 }),
        });
      }
      targetBin = appState.bins.find((b) => b.binId === nextBinId);
    }

    const nextReqId = appState.requests.reduce((m, r) => Math.max(m, r.requestId), 0) + 1;
    const prioVal = priorityNumber(priorityLabelStr);

    await apiCall('/api/requests', {
      method: 'POST',
      body: JSON.stringify({
        requestId: nextReqId,
        binId: targetBin.binId,
        priority: prioVal,
        status: 'Pending',
      }),
    });

    ecoPoints += 10;
    $(`${confirmPrefix}ConfirmTitle`).textContent = 'Request Submitted!';
    $(`${confirmPrefix}ConfirmMsg`).textContent = `Request #${nextReqId} for ${targetBin.location} (${priorityLabelStr}) has been added to the queue.`;
    addNotification('📋', `New ${priorityLabelStr} priority request at ${targetBin.location}`);
    showToast(`Request #${nextReqId} added to queue! +10 Eco Points.`);
    renderAll();
  }

  function createSvgEl(tag, attrs = {}) {
    const el = document.createElementNS(SVG_NS, tag);
    for (const [k, v] of Object.entries(attrs)) el.setAttribute(k, String(v));
    return el;
  }

  function escapeHtml(str) {
    return String(str)
      .replace(/&/g, '&amp;')
      .replace(/</g, '&lt;')
      .replace(/>/g, '&gt;')
      .replace(/"/g, '&quot;');
  }

  function wireEvents() {
    // Sidebar navigation
    document.querySelectorAll('.sidebar-nav .nav-item[data-page]').forEach((btn) => {
      btn.addEventListener('click', () => switchPage(btn.dataset.page));
    });

    // Quick-jump buttons
    document.querySelectorAll('[data-goto]').forEach((btn) => {
      btn.addEventListener('click', () => switchPage(btn.dataset.goto));
    });

    // Mobile drawer toggle
    $('mobileMenuBtn').addEventListener('click', () => {
      $('sidebar').classList.toggle('open');
    });

    // Logout / Sign back in
    $('btnLogout').addEventListener('click', () => {
      $('logoutOverlay').classList.remove('hidden');
    });
    $('btnSignBackIn').addEventListener('click', () => {
      $('logoutOverlay').classList.add('hidden');
    });

    // Priority segmented control on Collection Requests page
    $('pagePrioritySeg').querySelectorAll('.prio-btn').forEach((btn) => {
      btn.addEventListener('click', () => {
        $('pagePrioritySeg').querySelectorAll('.prio-btn').forEach((b) => b.classList.remove('active'));
        btn.classList.add('active');
        selectedPriority = btn.dataset.prio;
      });
    });

    // Submit request form
    $('pageRequestForm').addEventListener('submit', async (e) => {
      e.preventDefault();
      const waste = $('pageWasteType').value;
      const loc = $('pageLocationInput').value;
      await submitCollectionRequest(waste, selectedPriority, loc, 'page');
      $('pageLocationInput').value = '';
    });

    // Dispatch Highest Priority (Home & Requests page)
    const dispatchHighestHandler = async () => {
      const res = await apiCall('/api/requests/process-highest', { method: 'POST' });
      if (res.extra && res.extra.route) {
        activeRoute = {
          route: res.extra.route,
          totalDistance: res.extra.totalDistance,
          label: `Dispatched Route (Bin ${res.extra.startBin} → Bin ${res.extra.destBin})`,
        };
        addNotification('🚛', `Dispatched priority pickup to Bin ${res.extra.destBin} (${res.extra.totalDistance} km)`);
        showToast(`Dispatched nearest truck! Route: ${res.extra.route.join(' → ')} (${res.extra.totalDistance} km).`);
        renderAll();
      } else {
        showToast('No pending requests or available trucks to dispatch.', 'warn');
      }
    };

    $('btnHomeQuickDispatch').addEventListener('click', dispatchHighestHandler);
    $('btnDispatchHighestPage').addEventListener('click', dispatchHighestHandler);

    // Classify Waste upload + actions
    $('btnPickUpload').addEventListener('click', () => $('classifyFileInput').click());
    $('classifyFileInput').addEventListener('change', (e) => {
      const file = e.target.files[0];
      if (!file) return;
      const name = file.name.toLowerCase();
      if (name.includes('paper') || name.includes('box')) selectedSample = WASTE_SAMPLES[1];
      else if (name.includes('glass') || name.includes('jar')) selectedSample = WASTE_SAMPLES[2];
      else if (name.includes('metal') || name.includes('can')) selectedSample = WASTE_SAMPLES[3];
      else if (name.includes('food') || name.includes('organic')) selectedSample = WASTE_SAMPLES[4];
      else if (name.includes('phone') || name.includes('ewaste')) selectedSample = WASTE_SAMPLES[5];
      else selectedSample = WASTE_SAMPLES[0];

      const reader = new FileReader();
      reader.onload = (ev) => {
        $('classifyPreviewImg').src = ev.target.result;
        $('classifyPreviewImg').classList.remove('hidden');
        $('classifyPreviewEmoji').classList.add('hidden');
        renderClassifyPage();
      };
      reader.readAsDataURL(file);
    });

    $('btnTestAgain').addEventListener('click', () => {
      ecoPoints += 15;
      addNotification('♻️', `Classified ${selectedSample.category} (+15 Eco Points)`);
      showToast(`Verified ${selectedSample.category}! +15 Eco Points awarded.`);
      renderEcoPoints();
    });

    $('btnScheduleFromClassify').addEventListener('click', () => {
      $('pageWasteType').value = selectedSample.category;
      switchPage('requests');
      $('pageLocationInput').focus();
    });

    // Map & Routes Explorer
    $('btnExploreRoute').addEventListener('click', async () => {
      const reqId = Number($('explorerRequestSelect').value);
      if (reqId) {
        const req = appState.requests.find((r) => r.requestId === reqId);
        if (req) {
          const fromId = Number($('explorerFromSelect').value) || appState.bins[0]?.binId;
          await exploreBetweenBins(fromId, req.binId);
          return;
        }
      }
      const fromId = Number($('explorerFromSelect').value);
      const toId = Number($('explorerToSelect').value);
      await exploreBetweenBins(fromId, toId);
    });

    $('explorerRequestSelect').addEventListener('change', async () => {
      const reqId = Number($('explorerRequestSelect').value);
      if (!reqId) return;
      const req = appState.requests.find((r) => r.requestId === reqId);
      if (!req) return;
      // Start from nearest available truck or selected start location
      const availTruck = appState.trucks.find((t) => t.available && t.binId !== -1);
      const fromId = availTruck ? availTruck.binId : Number($('explorerFromSelect').value);
      if (fromId) {
        $('explorerFromSelect').value = String(fromId);
        $('explorerToSelect').value = String(req.binId);
        await exploreBetweenBins(fromId, req.binId);
      }
    });

    // Add Location
    $('formAddLocation').addEventListener('submit', async (e) => {
      e.preventDefault();
      const locName = $('newLocName').value.trim();
      const waste = $('newLocWaste').value;
      if (!locName) return;
      const nextBinId = appState.bins.reduce((m, b) => Math.max(m, b.binId), 100) + 1;
      await apiCall('/api/bins', {
        method: 'POST',
        body: JSON.stringify({ binId: nextBinId, location: locName, type: waste }),
      });
      $('newLocName').value = '';
      addNotification('📍', `Added collection point ${locName} (Bin ${nextBinId})`);
      showToast(`${locName} added to city network!`);
    });

    // Add Road
    $('formAddRoad').addEventListener('submit', async (e) => {
      e.preventDefault();
      const b1 = Number($('addRoadFrom').value);
      const b2 = Number($('addRoadTo').value);
      const dist = Number($('addRoadDist').value);
      if (!b1 || !b2 || b1 === b2) {
        showToast('Choose two different locations to connect.', 'warn');
        return;
      }
      await apiCall('/api/roads', {
        method: 'POST',
        body: JSON.stringify({ binId1: b1, binId2: b2, distance: dist }),
      });
      addNotification('🛣️', `Connected Bin ${b1} ↔ Bin ${b2} (${dist} km)`);
      showToast(`Road connected (${dist} km).`);
    });

    // Add Truck (Settings)
    $('formAddTruck').addEventListener('submit', async (e) => {
      e.preventDefault();
      const driver = $('newTruckDriver').value.trim();
      const startBin = Number($('newTruckStartBin').value);
      if (!driver || !startBin) return;
      const nextTruckId = appState.trucks.reduce((m, t) => Math.max(m, t.truckId), 0) + 1;
      await apiCall('/api/trucks', {
        method: 'POST',
        body: JSON.stringify({ truckId: nextTruckId, driver, available: true, startingBinId: startBin }),
      });
      $('newTruckDriver').value = '';
      addNotification('🚛', `Registered Truck #${nextTruckId} (${driver})`);
      showToast(`Truck #${nextTruckId} (${driver}) added to fleet.`);
    });

    // Settings Reset buttons
    $('btnSettingsResetDemo').addEventListener('click', async () => {
      activeRoute = null;
      await apiCall('/api/reset-demo', { method: 'POST' });
      addNotification('↻', 'Restored default city collection network');
      showToast('Default demo city data restored.');
    });

    $('btnSettingsResetEmpty').addEventListener('click', async () => {
      activeRoute = null;
      await apiCall('/api/reset-empty', { method: 'POST' });
      addNotification('🧹', 'Cleared all city locations and requests');
      showToast('Workspace cleared.');
    });
  }

  async function boot() {
    wireEvents();
    await apiCall('/api/state');
  }

  boot();
})();
