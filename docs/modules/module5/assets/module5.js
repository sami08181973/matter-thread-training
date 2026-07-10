/**
 * Module 5 GUI — Thread Protocol Fundamentals
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd.
 */

const TOPOLOGY = [
  { id: 0, name: "OTBR-Gateway", role: "router", cls: "router", parent: "—", ip: "01", online: true },
  { id: 1, name: "Floor-Leader", role: "leader", cls: "leader", parent: "OTBR-Gateway", ip: "10", online: true },
  { id: 2, name: "Router-Floor2", role: "router", cls: "router", parent: "Floor-Leader", ip: "20", online: true },
  { id: 3, name: "Router-Floor3", role: "router", cls: "router", parent: "Floor-Leader", ip: "30", online: true },
  { id: 4, name: "REED-Corridor", role: "reed", cls: "reed", parent: "Router-Floor2", ip: "40", online: true },
  { id: 5, name: "Light-Office-A", role: "end", cls: "end", parent: "REED-Corridor", ip: "50", online: true },
  { id: 6, name: "Sensor-Lobby", role: "end", cls: "end", parent: "Router-Floor2", ip: "60", online: true },
  { id: 7, name: "Plug-Kitchen", role: "end", cls: "end", parent: "Router-Floor3", ip: "70", online: true },
];

const FILTERS = [
  { name: "Thread MLE attach", expr: "thread.mle.type == 2" },
  { name: "IPv6 over Thread", expr: "ipv6 && thread" },
  { name: "Matter over Thread", expr: "udp.port == 5540 && thread" },
  { name: "ICMPv6 ping", expr: "icmpv6.type == 128" },
];

function renderTopology() {
  const el = document.getElementById("mesh-topology");
  if (!el) return;
  el.innerHTML = TOPOLOGY.map((n) => {
    const cls = n.online ? n.cls : "offline";
    return `<div class="${cls}">[${n.id}] ${n.name} — ${n.role} | parent: ${n.parent} | fd00::${n.ip}</div>`;
  }).join("");
}

function renderFilters() {
  const el = document.getElementById("filter-list");
  if (!el) return;
  el.innerHTML = FILTERS.map((f) =>
    `<div><strong>${f.name}</strong><br><span class="expr">${f.expr}</span></div>`
  ).join("<br>");
}

function bindFailover() {
  const btn = document.getElementById("btn-failover");
  const pingBtn = document.getElementById("btn-ping");
  const pingEl = document.getElementById("ping-result");

  if (btn) btn.addEventListener("click", () => {
    const node = TOPOLOGY.find((n) => n.id === 2);
    if (node) {
      node.online = false;
      TOPOLOGY.filter((c) => c.parent === node.name).forEach((c) => {
        c.parent = "Floor-Leader";
      });
      renderTopology();
    }
  });

  if (pingBtn && pingEl) pingBtn.addEventListener("click", () => {
    pingEl.textContent = "Ping fd00::50 (Light-Office-A) — RTT=14 ms [OK]";
  });
}

document.addEventListener("DOMContentLoaded", () => {
  renderTopology();
  renderFilters();
  bindFailover();
});
