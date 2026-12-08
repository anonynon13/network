# **Experiment 3(b): Switch and Router Configuration Using Cisco Packet Tracer and Switch Port Assignment**

## **PART 1: Build the network**

**Step 1: Open Packet Tracer**

Open Cisco Packet Tracer → File → New.

**Step 2: Add two PCs**

Bottom-left → End Devices → PC → Click twice on the workspace.

**Step 3: Add a Switch**

Network Devices → Switches → 2960 → Click on workspace.

**Step 4: Add a Router**

Network Devices → Routers → 1941 → Click on workspace.

**Step 5: Connect PC0 to Switch0**

Connections (lightning icon) → Copper Straight-Through → Click PC0 → FastEthernet0 → Click Switch0 → FastEthernet0/1.

**Step 6: Connect PC1 to Switch0**

Copper Straight-Through → PC1 → FastEthernet0 → Switch0 → FastEthernet0/2.

**Step 7: Connect Switch0 to Router0**

Copper Straight-Through → Switch0 → GigabitEthernet0/1 → Router0 → GigabitEthernet0/0.

Wait until the connection indicators turn green. The router interface may remain red until configured.

## **PART 2: Configure Switch0**

**Step 8: Open Switch CLI**

Click Switch0 → CLI tab.

If prompted with `Continue with configuration dialog?`, enter: `no`

Press Enter.

**Step 9: Enter privileged EXEC mode**

Command: `enable`

**Step 10: Enter global configuration mode**

Command: `configure terminal`

**Step 11: Set switch hostname**

Command: `hostname S1`

The switch name will change to S1.

**Step 12: Configure switch port for PC0**

Enter:

`interface fastethernet 0/1`

`switchport mode access`

`switchport access vlan 1`

`no shutdown`

`exit`

**Step 13: Configure switch port for PC1**

Enter:

`interface fastethernet 0/2`

`switchport mode access`

`switchport access vlan 1`

`no shutdown`

`exit`

**Step 14: Configure switch port connected to Router0**

Since we connected Router0 to GigabitEthernet0/1 on Switch0, enter:

`interface gigabitethernet 0/1`

`switchport mode access`

`switchport access vlan 1`

`no shutdown`

`exit`

Note: If you connected the router to FastEthernet0/24 instead, use `interface fastethernet 0/24` instead of GigabitEthernet0/1. Configure only the port you actually used.

**Step 15: Exit configuration mode**

Command: `end`

**Step 16: Verify switch VLAN and port assignment**

Command: `show vlan brief`

You should see VLAN 1 as active, with the assigned switch ports listed under it.

**Step 17: Check switch port status**

Command: `show interfaces status`

This displays the switch ports, their connection status and VLAN assignments.

**Step 18: Display complete switch configuration**

Command: `show running-config`

This displays the current switch configuration.

To see more of the output:

- Press `Space` to display the next page.
- Press `Enter` to display the next line.
- Press `Q` to quit the paginated output, if supported.
- You can also scroll inside the CLI window to view previously displayed output.

If you want to disable pagination and display the complete configuration at once, enter:

`terminal length 0`

Then execute:

`show running-config`

## **PART 3: Configure Router0**

**Step 19: Open Router CLI**

Click Router0 → CLI tab.

If prompted with `Continue with configuration dialog?`, enter: `no`

Press Enter.

**Step 20: Enter privileged EXEC mode**

Command: `enable`

**Step 21: Enter global configuration mode**

Command: `configure terminal`

**Step 22: Set router hostname**

Command: `hostname R1`

**Step 23: Configure router interface**

Command: `interface gigabitethernet 0/0`

**Step 24: Assign IP address to router interface**

Enter:

`ip address 192.168.10.1 255.255.255.0`

**Step 25: Enable router interface**

Command: `no shutdown`

Command: `exit`

**Step 26: Exit configuration mode**

Command: `end`

**Step 27: Verify router configuration**

Command: `show ip interface brief`

You should see GigabitEthernet0/0 with IP address 192.168.10.1 and status up/up once the connection is established.

**Step 28: Display complete router configuration**

Command: `show running-config`

To view the next page, press `Space`. To view the next line, press `Enter`.

## **PART 4: Assign IP addresses to PCs**

**Step 29: Assign IP to PC0**

Click PC0 → Desktop → IP Configuration → Select Static.

IP Address: `192.168.10.2`

Subnet Mask: `255.255.255.0`

Default Gateway: `192.168.10.1`

**Step 30: Assign IP to PC1**

Click PC1 → Desktop → IP Configuration → Select Static.

IP Address: `192.168.10.3`

Subnet Mask: `255.255.255.0`

Default Gateway: `192.168.10.1`

Leave DNS Server empty on both PCs.

## **PART 5: Test connectivity using PING**

**Step 31: Open PC0 Command Prompt**

Click PC0 → Desktop → Command Prompt.

**Step 32: Ping PC1**

Command: `ping 192.168.10.3`

Expected result: Reply from 192.168.10.3.

**Step 33: Ping Router0**

Command: `ping 192.168.10.1`

Expected result: Reply from 192.168.10.1.

**Step 34: Test connectivity from PC1**

Click PC1 → Desktop → Command Prompt.

Command: `ping 192.168.10.2`

Expected result: Reply from 192.168.10.2.

## **PART 6: Verify switch port assignment and router configuration**

**Step 35: Verify VLAN assignment**

Click Switch0 → CLI.

Enter:

`enable`

`show vlan brief`

Observe the ports assigned to VLAN 1.

**Step 36: Verify switch port status**

Command: `show interfaces status`

Observe the port status, VLAN and connection information.

**Step 37: Verify switch running configuration**

Command: `show running-config`

Use `Space` to view the next page or `Enter` to view the next line.

**Step 38: Verify router interfaces**

Click Router0 → CLI.

Enter:

`enable`

`show ip interface brief`

Observe the interface names, IP addresses and status.

**Step 39: Verify router running configuration**

Command: `show running-config`

This displays the router's current configuration.

## **PART 7: Save the experiment**

**Step 40: Save Packet Tracer file**

Click File → Save As.

Filename: `CN_Experiment_3b.pkt`

**Important notes:**

- A switch connects devices within a LAN and forwards frames using MAC addresses.
- A router connects different networks and forwards packets using IP addresses.
- Switch port assignment specifies which VLAN a switch port belongs to.
- VLAN 1 is the default VLAN.
- `no shutdown` enables an interface.
- The router's IP address (192.168.10.1) acts as the default gateway for both PCs.
- Both PCs are in the same subnet, so they can communicate through the switch without routing.
- The switch-connected router port and PC ports must be configured using their actual interface numbers.

**Experiment 3(b) complete!**