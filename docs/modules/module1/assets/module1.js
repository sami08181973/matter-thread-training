/**
 * Module 1 — Interactive GUI
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

const DEMO_DEVICES = [
  { vendor: "VendorA", name: "Zigbee Color Bulb", cls: "Light", proto: "Zigbee", matter: false, hub: true },
  { vendor: "VendorB", name: "Wi-Fi Door Cam", cls: "Camera", proto: "Wi-Fi", matter: false, hub: true },
  { vendor: "VendorC", name: "Matter Smart Lock", cls: "Lock", proto: "Thread", matter: true, hub: false },
  { vendor: "VendorD", name: "Matter Thermostat", cls: "Thermostat", proto: "Wi-Fi", matter: true, hub: false },
  { vendor: "VendorE", name: "BLE Temp Sensor", cls: "Sensor", proto: "BLE", matter: false, hub: true },
];

const PROTOCOL_ROWS = [
  { name: "Wi-Fi", layer: "L2/L3", range: "Whole home", interop: "Vendor cloud silos", ip: true, matterRole: "Transport" },
  { name: "BLE", layer: "L2", range: "Room", interop: "GATT / commissioning", ip: false, matterRole: "Commissioning" },
  { name: "Zigbee", layer: "L3 mesh", range: "Mesh", interop: "Profile silos", ip: false, matterRole: "Legacy" },
  { name: "Thread", layer: "IPv6 mesh", range: "Mesh", interop: "IP transport", ip: true, matterRole: "Matter transport" },
  { name: "Matter", layer: "L7 app", range: "IP anywhere", interop: "Unified clusters", ip: true, matterRole: "Application" },
];

const SDK_LAYERS = [
  { idx: 0, name: "Physical Radio", spec: "802.15.4 / 802.11", repo: "Cloud VHW / ESP-IDF / Nordic" },
  { idx: 1, name: "IPv6 Transport", spec: "Thread / Wi-Fi", repo: "src/thread/" },
  { idx: 2, name: "Matter Transport", spec: "UDP :5540", repo: "src/security/" },
  { idx: 3, name: "Interaction Model", spec: "Commands/Attrs", repo: "matter_interaction.c" },
  { idx: 4, name: "Data Model", spec: "Nodes/Endpoints", repo: "matter_data_model.c" },
  { idx: 5, name: "Clusters", spec: "CSA clusters", repo: "matter_cluster_std.c" },
  { idx: 6, name: "Commissioning", spec: "PASE/CASE", repo: "matter_commissioning.c" },
  { idx: 7, name: "Application", spec: "Product logic", repo: "mtt_reference_app.c" },
];

const WIRESHARK_FILTERS = [
  { name: "Matter operational UDP", filter: "udp.port == 5540", purpose: "Operational session traffic", req: "MAT-REQ-033" },
  { name: "BLE commissioning", filter: "btle", purpose: "Commissioning advertisements", req: "MAT-REQ-008" },
  { name: "Thread MLE", filter: "thread.mle", purpose: "Mesh attach/join", req: "MAT-REQ-020" },
  { name: "IPv6 over Thread", filter: "ipv6 && thread", purpose: "IPv6 on Thread mesh", req: "MAT-REQ-021" },
  { name: "mDNS discovery", filter: "mdns", purpose: "_matter._tcp discovery", req: "MAT-REQ-001" },
];

const WIRESHARK_FRAMES = [
  { no: 1, stack: "BLE > L2CAP > ATT", info: "Commissioning advertisement", filter: "btle" },
  { no: 12, stack: "Wi-Fi > IPv6 > UDP", info: "PASE session", filter: "udp.port == 5540" },
  { no: 45, stack: "Thread > IPv6 > UDP", info: "CASE Sigma1", filter: "ipv6 && thread && udp.port == 5540" },
  { no: 78, stack: "Thread > Matter", info: "On/Off cluster invoke", filter: "udp.port == 5540" },
];

function analyzeEcosystem(devices) {
  const n = devices.length || 1;
  const hub = devices.filter((d) => d.hub).length;
  const matter = devices.filter((d) => d.matter).length;
  return {
    interop: Math.round((matter / n) * 100),
    fragmentation: Math.round((hub / n) * 100),
    bridges: matter > 0 && hub > 0,
    summary: `${devices.length} devices: ${matter} Matter-ready, ${hub} hub-locked.`,
  };
}

function renderEcosystemTable() {
  const tbody = document.getElementById("eco-tbody");
  if (!tbody) return;
  tbody.innerHTML = DEMO_DEVICES.map(
    (d, i) => `<tr>
      <td>${i + 1}</td><td>${d.vendor}</td><td>${d.name}</td><td>${d.cls}</td>
      <td>${d.proto}</td><td>${d.matter ? "Yes" : "No"}</td><td>${d.hub ? "Yes" : "No"}</td>
    </tr>`
  ).join("");
  const score = analyzeEcosystem(DEMO_DEVICES);
  document.getElementById("interop-pct").textContent = score.interop + "%";
  document.getElementById("frag-pct").textContent = score.fragmentation + "%";
  document.getElementById("matter-bridge").textContent = score.bridges ? "Yes" : "No";
  document.getElementById("eco-summary").textContent = score.summary;
}

function renderProtocolTable() {
  const tbody = document.getElementById("proto-tbody");
  if (!tbody) return;
  tbody.innerHTML = PROTOCOL_ROWS.map(
    (p) => `<tr>
      <td><strong>${p.name}</strong></td><td>${p.layer}</td><td>${p.range}</td>
      <td>${p.interop}</td><td>${p.ip ? "Yes" : "No"}</td><td>${p.matterRole}</td>
    </tr>`
  ).join("");
}

function renderSdkStack() {
  const el = document.getElementById("sdk-stack");
  if (!el) return;
  el.innerHTML = SDK_LAYERS.map(
    (l) => `<div class="sdk-layer" data-idx="${l.idx}">
      <span class="sdk-idx">${l.idx}</span>
      <div><strong>${l.name}</strong><br><small>Spec: ${l.spec} · Repo: <code>${l.repo}</code></small></div>
    </div>`
  ).join("");
}

function renderWireshark() {
  const fl = document.getElementById("ws-filters");
  const fr = document.getElementById("ws-frames");
  if (fl) {
    fl.innerHTML = WIRESHARK_FILTERS.map(
      (f) => `<div class="ws-card">
        <div class="ws-req">${f.req}</div>
        <strong>${f.name}</strong>
        <code class="ws-filter" title="Click to copy">${f.filter}</code>
        <p>${f.purpose}</p>
      </div>`
    ).join("");
    fl.querySelectorAll(".ws-filter").forEach((code) => {
      code.addEventListener("click", () => {
        navigator.clipboard.writeText(code.textContent);
        code.classList.add("copied");
        setTimeout(() => code.classList.remove("copied"), 1200);
      });
    });
  }
  if (fr) {
    fr.innerHTML = `<table class="data-table"><thead><tr>
      <th>Frame</th><th>Stack</th><th>Info</th><th>Filter</th></tr></thead><tbody>` +
      WIRESHARK_FRAMES.map(
        (f) => `<tr><td>${f.no}</td><td>${f.stack}</td><td>${f.info}</td><td><code>${f.filter}</code></td></tr>`
      ).join("") + "</tbody></table>";
  }
}

function renderArchDiagram() {
  const el = document.getElementById("arch-diagram");
  if (!el) return;
  el.innerHTML = `
    <div class="arch-row arch-cloud">
      <div class="arch-box">Mobile App / Voice Assistant</div>
      <div class="arch-arrow">↕ IP</div>
      <div class="arch-box">Matter Controller (CHIP Tool)</div>
    </div>
    <div class="arch-row">
      <div class="arch-box matter">Matter Application Layer<br><small>Clusters · CASE</small></div>
    </div>
    <div class="arch-row arch-transport">
      <div class="arch-box">Wi-Fi</div>
      <div class="arch-box">Thread IPv6</div>
      <div class="arch-box">Ethernet</div>
      <div class="arch-box ble">BLE<br><small>Commissioning</small></div>
    </div>
    <div class="arch-row arch-devices">
      <div class="arch-box dev">VendorA Bulb</div>
      <div class="arch-box dev">VendorC Lock</div>
      <div class="arch-box dev">VendorD Thermostat</div>
    </div>`;
}

document.addEventListener("DOMContentLoaded", () => {
  renderEcosystemTable();
  renderProtocolTable();
  renderSdkStack();
  renderWireshark();
  renderArchDiagram();
});
