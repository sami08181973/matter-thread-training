window.MTT_MODULE_DIAGRAMS = `
<div class="matter-stack-ref">
  <strong>Overall Matter architecture:</strong>
  <a href="../matter-architecture.html">Matter-over-Thread System Architecture</a>
</div>

<section class="diagram-section" id="sys-arch">
  <h2>System Architecture — Thread Network Formation</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart TB
  FORM[thread_network_formation]
  NET[Thread Partition\nMatterIoT-Mesh]
  JOIN[Matter IoT Devices]
  OTBR[Raspberry Pi OTBR]
  UC[Unicast fd00::]
  MC[Multicast ff02::fd]
  FORM --> NET
  JOIN --> NET
  NET --> OTBR
  NET --> UC
  NET --> MC
  </pre></div>
</section>

<section class="diagram-section" id="seq-flow">
  <h2>Sequential Flow — Network Create, Join, Communicate</h2>
  <div class="diagram-wrap"><pre class="mermaid">
sequenceDiagram
  participant Lab as module6_lab_main
  participant F as thread_network_formation
  participant M as matter_thread_network
  participant C as thread_communication_lab
  Lab->>F: create + start
  Lab->>M: connect_devices (4 IoT)
  Lab->>C: unicast ping + multicast
  C-->>Lab: packet counts TX/RX
  </pre></div>
</section>

<section class="diagram-section" id="state-diag">
  <h2>State Diagram — Thread Network Partition</h2>
  <div class="diagram-wrap"><pre class="mermaid">
stateDiagram-v2
  [*] --> NotFormed
  NotFormed --> Formed: create + start
  Formed --> Joining: MLE parent request
  Joining --> Active: devices joined
  Active --> Active: unicast/multicast
  Active --> PartitionMerge: leader sync
  Active --> NotFormed: network reset
  </pre></div>
</section>

<section class="diagram-section" id="behaviour">
  <h2>Behaviour Diagram — Unicast vs Multicast</h2>
  <div class="diagram-wrap"><pre class="mermaid">
flowchart LR
  SRC[Source device] --> Q{Destination?}
  Q -->|Single fd00::N| UNI[thread_network_send\nunicast Matter UDP]
  Q -->|All nodes| MULTI[thread_network_send_multicast\nff02::fd]
  UNI --> ONE[One receiver]
  MULTI --> ALL[All Thread nodes]
  </pre></div>
</section>

<section class="diagram-section" id="api-ref">
  <h2>Function API Reference — Module 6</h2>
  <table class="data-table api-table">
    <thead><tr><th>Function</th><th>Header</th><th>Description</th></tr></thead>
    <tbody>
      <tr><td><code>thread_network_formation_create()</code></td><td>thread_network_formation.h</td><td>Configure PAN, channel, key</td></tr>
      <tr><td><code>thread_network_formation_join_device()</code></td><td>thread_network_formation.h</td><td>Join Matter IoT device to mesh</td></tr>
      <tr><td><code>matter_thread_network_create_iot_mesh()</code></td><td>matter_thread_network.h</td><td>Form MatterIoT-Mesh network</td></tr>
      <tr><td><code>thread_otbr_operations_lab_run()</code></td><td>thread_otbr_operations.h</td><td>OTBR init, attach, route</td></tr>
      <tr><td><code>thread_communication_lab_run()</code></td><td>thread_communication_lab.h</td><td>Unicast/multicast lab</td></tr>
      <tr><td><code>thread_ipv6_build_mesh_local()</code></td><td>thread_ipv6_addressing.h</td><td>Build fd00::/64 address</td></tr>
    </tbody>
  </table>
</section>
`;
