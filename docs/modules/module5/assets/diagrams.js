window.MTT_MODULE_DIAGRAMS = `
<div class="matter-stack-ref">
  <strong>Overall Matter architecture:</strong>
  <a href="../matter-architecture.html">Matter-over-Thread System Architecture</a>
</div>

<section class="diagram-section" id="sys-arch">
  <h2>System Architecture — Thread Mesh &amp; Smart Building</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TB
  OTBR[OpenThread Border Router]
  LEADER[Thread Leader]
  REED[REED Router]
  ED1[End Device — Light]
  ED2[End Device — Sensor]
  ED3[End Device — Plug]
  OTBR --> LEADER
  LEADER --> REED
  REED --> ED1
  REED --> ED2
  REED --> ED3
  </pre></div>
</section>

<section class="diagram-section" id="seq-flow">
  <h2>Sequential Flow — MLE Attach &amp; Matter UDP</h2>
  <div class="diagram-wrap"><pre class="mermaid">
sequenceDiagram
  participant ED as End Device
  participant MLE as Thread MLE
  participant R as Parent Router
  participant OTBR as Border Router
  ED->>MLE: Parent Request
  MLE->>R: Parent Response
  R-->>ED: IPv6 fd00:: address
  ED->>OTBR: UDP 5540 Matter (via route)
  </pre></div>
</section>

<section class="diagram-section" id="state-diag">
  <h2>State Diagram — Thread Device Roles</h2>
  <div class="diagram-wrap"><pre class="mermaid">
stateDiagram-v2
  [*] --> Detached
  Detached --> Child: attach success
  Child --> Router: become REED
  Router --> Leader: partition leader
  Leader --> Router: step down
  Child --> Detached: timeout / leave
  Router --> Detached: network reset
  </pre></div>
</section>

<section class="diagram-section" id="behaviour">
  <h2>Behaviour Diagram — Mesh Failover</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TD
  FAIL[Parent router lost] --> SCAN[MLE scan beacons]
  SCAN --> NEW{New parent?}
  NEW -->|Yes| REATTACH[Reattach as Child]
  NEW -->|No| DETACHED[Detached state]
  REATTACH --> ROUTE[Restore IPv6 routes]
  ROUTE --> MAT[Matter sessions resume]
  </pre></div>
</section>

<section class="diagram-section" id="api-ref">
  <h2>Function API Reference — Module 5</h2>
  <table class="data-table api-table">
    <thead><tr><th>Function</th><th>Header</th><th>Description</th></tr></thead>
    <tbody>
      <tr><td><code>smart_building_mesh_design()</code></td><td>smart_building_mesh.h</td><td>Design building Thread topology</td></tr>
      <tr><td><code>smart_building_mesh_start()</code></td><td>smart_building_mesh.h</td><td>Start mesh + OTBR simulation</td></tr>
      <tr><td><code>thread_topology_lab_build()</code></td><td>thread_topology_lab.h</td><td>Build role tree for lab</td></tr>
      <tr><td><code>thread_packet_analyzer_print_guide()</code></td><td>thread_packet_analyzer.h</td><td>Wireshark MLE/UDP filter guide</td></tr>
      <tr><td><code>thread_routing_lab_run()</code></td><td>thread_routing_lab.h</td><td>IPv6 routing exercise</td></tr>
    </tbody>
  </table>
</section>
`;
