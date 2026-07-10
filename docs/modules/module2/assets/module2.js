/**
 * Module 2 GUI — Matter Architecture & Smart Lighting
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd.
 */

const HIERARCHY = {
  nodeId: "0xAABBCCDD00112233",
  transport: "Thread",
  deviceType: "Dimmable Light (0x0101)",
  endpoint: 1,
  clusters: [
    { id: "0x0006", name: "On/Off", attrs: [{ id: "0x0000", name: "OnOff", type: "bool" }] },
    { id: "0x0008", name: "Level Control", attrs: [{ id: "0x0000", name: "CurrentLevel", type: "uint8" }] },
  ],
};

const TRANSPORTS = [
  { id: "thread", name: "Thread", desc: "IPv6 mesh, low power, Matter-over-Thread lab default" },
  { id: "wifi", name: "Wi-Fi", desc: "High bandwidth, mains-powered color bulbs" },
  { id: "ethernet", name: "Ethernet", desc: "Wired gateways and premium fixtures" },
  { id: "ble", name: "BLE", desc: "Commissioning only (QR / manual code)" },
];

let lightOn = false;
let lightLevel = 0;

function renderHierarchyTree() {
  const el = document.getElementById("hierarchy-tree");
  if (!el) return;
  let html = `<div class="node">Node ${HIERARCHY.nodeId}</div>`;
  html += `<div class="ep">  └── Endpoint ${HIERARCHY.endpoint} — ${HIERARCHY.deviceType}</div>`;
  HIERARCHY.clusters.forEach((c) => {
    html += `<div class="cluster">        └── Cluster ${c.id} ${c.name}</div>`;
    c.attrs.forEach((a) => {
      html += `<div class="attr">              └── Attr ${a.id} ${a.name} (${a.type})</div>`;
    });
  });
  el.innerHTML = html;
}

function renderTransportPicker() {
  const el = document.getElementById("transport-picker");
  if (!el) return;
  el.innerHTML = TRANSPORTS.map(
    (t, i) => `<div class="transport-card${i === 0 ? " selected" : ""}" data-id="${t.id}">
      <h4>${t.name}</h4><p>${t.desc}</p></div>`
  ).join("");
  el.querySelectorAll(".transport-card").forEach((card) => {
    card.addEventListener("click", () => {
      el.querySelectorAll(".transport-card").forEach((c) => c.classList.remove("selected"));
      card.classList.add("selected");
      document.getElementById("transport-choice").textContent = card.querySelector("h4").textContent;
    });
  });
}

function updateLightGui() {
  const bulb = document.getElementById("light-bulb");
  const levelLabel = document.getElementById("level-label");
  const onOffLabel = document.getElementById("onoff-label");
  if (bulb) {
    bulb.classList.toggle("on", lightOn && lightLevel > 0);
    bulb.style.opacity = lightOn ? 0.4 + (lightLevel / 254) * 0.6 : 0.3;
  }
  if (levelLabel) levelLabel.textContent = String(lightLevel);
  if (onOffLabel) onOffLabel.textContent = lightOn && lightLevel > 0 ? "On" : "Off";
}

function bindLightControls() {
  const slider = document.getElementById("level-slider");
  const btnOn = document.getElementById("btn-on");
  const btnOff = document.getElementById("btn-off");
  if (slider) {
    slider.addEventListener("input", () => {
      lightLevel = parseInt(slider.value, 10);
      lightOn = lightLevel > 0;
      updateLightGui();
    });
  }
  if (btnOn) btnOn.addEventListener("click", () => { lightOn = true; if (lightLevel === 0) lightLevel = 200; slider.value = lightLevel; updateLightGui(); });
  if (btnOff) btnOff.addEventListener("click", () => { lightOn = false; lightLevel = 0; slider.value = 0; updateLightGui(); });
}

function renderComponentTable() {
  const tbody = document.getElementById("component-tbody");
  if (!tbody) return;
  const rows = [
    ["Node", "NodeId", "Matter Node", "—", "One per virtual/physical ESP32"],
    ["Endpoint", "0x0001", "Lighting", "Node", "Dimmable light surface"],
    ["Cluster", "0x0006", "On/Off", "Endpoint 1", "Power state"],
    ["Cluster", "0x0008", "Level Control", "Endpoint 1", "Brightness"],
    ["Attribute", "0x0000", "OnOff", "On/Off", "bool"],
    ["Attribute", "0x0000", "CurrentLevel", "Level Control", "uint8 0–254"],
    ["Command", "0x0001", "On", "On/Off", "Invoke"],
    ["Command", "0x0000", "Off", "On/Off", "Invoke"],
  ];
  tbody.innerHTML = rows.map((r) => `<tr>${r.map((c) => `<td>${c}</td>`).join("")}</tr>`).join("");
}

document.addEventListener("DOMContentLoaded", () => {
  renderHierarchyTree();
  renderTransportPicker();
  renderComponentTable();
  bindLightControls();
  updateLightGui();
});
