/**
 * Module 6 GUI — Thread Network Formation & Communication
 * Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd.
 */

const IOT_DEVICES = [
  { name: "Matter-SmartLight", role: "End Device", joined: false },
  { name: "Matter-SmartPlug", role: "End Device", joined: false },
  { name: "Matter-TempSensor", role: "End Device", joined: false },
  { name: "Matter-Relay-REED", role: "REED", joined: false },
];

let networkRunning = false;
let joinedCount = 0;

function renderDeviceList() {
  const el = document.getElementById("device-list");
  if (!el) return;
  el.innerHTML = IOT_DEVICES.map((d) => {
    const cls = d.joined ? "joined" : "";
    const status = d.joined ? "joined" : "pending";
    return `<div class="${cls}">[${status}] ${d.name} — ${d.role}</div>`;
  }).join("");
}

function updateNetworkStatus() {
  const el = document.getElementById("network-status");
  if (!el) return;
  el.textContent = networkRunning
    ? `MatterIoT-Mesh | PAN 0x1177 | ch=22 | Leader | joined=${joinedCount}/4`
    : "Network not formed — click Form Network";
}

function bindControls() {
  const formBtn = document.getElementById("btn-form-network");
  const joinBtn = document.getElementById("btn-join-devices");
  const unicastBtn = document.getElementById("btn-unicast");
  const mcastBtn = document.getElementById("btn-multicast");
  const cliEl = document.getElementById("cli-console");

  if (formBtn) formBtn.addEventListener("click", () => {
    networkRunning = true;
    updateNetworkStatus();
    if (cliEl) cliEl.textContent = "> thread start\nDone\n> state\nleader";
  });

  if (joinBtn) joinBtn.addEventListener("click", () => {
    if (!networkRunning) return;
    IOT_DEVICES.forEach((d) => { d.joined = true; });
    joinedCount = IOT_DEVICES.length;
    renderDeviceList();
    updateNetworkStatus();
    if (cliEl) cliEl.textContent += "\n> ipaddr\nfd00:0:0:0:0:0:0:1";
  });

  if (unicastBtn) unicastBtn.addEventListener("click", () => {
    if (joinedCount === 0) return;
    if (cliEl) cliEl.textContent += "\n> ping fd00::50\n14 ms\n[unicast Matter UDP :5540]";
  });

  if (mcastBtn) mcastBtn.addEventListener("click", () => {
    if (joinedCount === 0) return;
    if (cliEl) cliEl.textContent += "\n[multicast ff02::fd → 4 nodes]";
  });
}

document.addEventListener("DOMContentLoaded", () => {
  renderDeviceList();
  updateNetworkStatus();
  bindControls();
});
