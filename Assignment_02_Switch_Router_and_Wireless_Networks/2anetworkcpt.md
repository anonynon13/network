# **Experiment 2: Setting Up Small Wired and Wireless Computer Networks Using Cisco Packet Tracer**

## **PART 1: Build the network**

**Step 1: Open Packet Tracer**

Open Cisco Packet Tracer → File → New.

**Step 2: Add two PCs**

Bottom-left → End Devices → PC → Click twice on the workspace.

**Step 3: Add two laptops**

End Devices → Laptop → Click twice on the workspace.

**Step 4: Add a switch**

Network Devices → Switches → 2960 → Click on workspace.

**Step 5: Add an Access Point**

Network Devices → Wireless Devices → Access Point-PT → Click on workspace.

**Step 6: Connect PC0 to Switch0**

Connections (lightning icon) → Copper Straight-Through → Click PC0 → FastEthernet0 → Click Switch0 → FastEthernet0/1.

**Step 7: Connect PC1 to Switch0**

Copper Straight-Through → PC1 → FastEthernet0 → Switch0 → FastEthernet0/2.

**Step 8: Connect Access Point to Switch**

Copper Straight-Through → AccessPoint0 → Port 0 → Switch0 → FastEthernet0/3.

Wait until the connection indicators turn green.

## **PART 2: Configure the wireless network**

**Step 9: Configure Access Point**

Click AccessPoint0 → Config → Under INTERFACE, click Port 1 (NOT Settings).

Configure the following:

SSID: `CN-LAB`

Authentication: `WPA2-PSK` (if available).

Pass Phrase: `cnlab12345`

Close the window.

Note: Port 0 is the Ethernet connection to the switch. Port 1 is the wireless interface.

**Step 10: Install wireless network adapter in Laptop0**

Click Laptop0 → Physical tab.

1. Turn OFF the laptop using its power button.
2. Locate the existing network module installed in the laptop.
3. Remove the existing module by dragging it out of the laptop slot and back into the module list.
4. Do not remove the battery.
5. Find the following wireless module in the module list:

Module: `WPC300N`

6. Drag WPC300N into the empty module slot.
7. Turn ON the laptop using the power button.

Note: The existing wired module may be named PT-LAPTOP-NM-1CFE.

**Step 11: Connect Laptop0 to Wi-Fi**

Click Laptop0 → Desktop → PC Wireless → Connect.

Select the wireless network:

SSID: `CN-LAB`

Click Connect.

A security window will appear.

Enter:

Security: `WPA2-Personal`

Pre-shared Key: `cnlab12345`

Click Connect at the bottom of the window.

Wait for the wireless connection to establish.

**Step 12: Install wireless network adapter in Laptop1**

Click Laptop1 → Physical tab.

1. Turn OFF the laptop using its power button.
2. Locate the existing network module.
3. Remove the existing module by dragging it out of the laptop slot and back into the module list.
4. Do not remove the battery.
5. Find the wireless module:

Module: `WPC300N`

6. Drag WPC300N into the empty module slot.
7. Turn ON the laptop.

**Step 13: Connect Laptop1 to Wi-Fi**

Click Laptop1 → Desktop → PC Wireless → Connect.

Select the wireless network:

SSID: `CN-LAB`

Click Connect.

In the security window, enter:

Security: `WPA2-Personal`

Pre-shared Key: `cnlab12345`

Click Connect.

Wait for the wireless connection to establish.

## **PART 3: Assign IP addresses**

**Step 14: Assign IP to PC0**

Click PC0 → Desktop → IP Configuration → Select Static.

IP Address: `192.168.1.1`

Subnet Mask: `255.255.255.0`

**Step 15: Assign IP to PC1**

Click PC1 → Desktop → IP Configuration → Select Static.

IP Address: `192.168.1.2`

Subnet Mask: `255.255.255.0`

**Step 16: Assign IP to Laptop0**

Click Laptop0 → Desktop → IP Configuration → Select Static.

IP Address: `192.168.1.3`

Subnet Mask: `255.255.255.0`

**Step 17: Assign IP to Laptop1**

Click Laptop1 → Desktop → IP Configuration → Select Static.

IP Address: `192.168.1.4`

Subnet Mask: `255.255.255.0`

Leave Default Gateway and DNS Server empty on all four devices.

## **PART 4: Test connectivity using PING**

**Step 18: Open Command Prompt**

Click PC0 → Desktop → Command Prompt.

**Step 19: Ping PC1**

Command: `ping 192.168.1.2`

Expected result: Reply from 192.168.1.2.

**Step 20: Ping Laptop0**

Command: `ping 192.168.1.3`

Expected result: Reply from 192.168.1.3.

**Step 21: Ping Laptop1**

Command: `ping 192.168.1.4`

Expected result: Reply from 192.168.1.4.

If the first ping fails, execute the command again.

## **PART 5: Execute networking commands**

Execute the following commands in PC0 → Desktop → Command Prompt.

**Step 22: PING**

Purpose: Checks connectivity between two devices.

Command: `ping 192.168.1.2`

**Step 23: IPCONFIG**

Purpose: Displays the IP address and network configuration.

Command: `ipconfig`

For detailed information:

Command: `ipconfig /all`

**Step 24: ARP**

Purpose: Displays IP-to-MAC address mappings.

First execute:

Command: `ping 192.168.1.2`

Then execute:

Command: `arp -a`

**Step 25: NETSTAT**

Purpose: Displays active network connections and statistics.

Command: `netstat`

For numerical addresses and ports:

Command: `netstat -an`

**Step 26: NBTSTAT**

Purpose: Displays NetBIOS information.

Command: `nbtstat -n`

Note: May not be supported in Packet Tracer. Use Windows CMD if unavailable.

**Step 27: NSLOOKUP**

Purpose: Finds the IP address associated with a domain name using DNS.

Command: `nslookup google.com`

Note: Requires DNS configuration. It may not work in the current simulated network.

**Step 28: ROUTE**

Purpose: Displays the computer's routing table.

Command: `route print`

**Step 29: TRACERT**

Purpose: Traces the path taken by packets to reach a destination.

Command: `tracert 192.168.1.2`

**Step 30: PATHPING**

Purpose: Combines ping and route tracing to analyse packet loss and network delays.

Command: `pathping 192.168.1.2`

Note: Generally unsupported in Packet Tracer. Use Windows CMD.

**Step 31: NMAP**

Purpose: Scans a network to identify active devices and open ports.

Command: `nmap 192.168.1.0/24`

Note: Requires Nmap installation on an actual computer. It is not built into Packet Tracer.

## **PART 6: Demonstrate HUB instead of SWITCH**

**Step 32: Add Hub**

Network Devices → Hubs → Hub-PT → Click workspace.

**Step 33: Connect devices to Hub**

Connections → Copper Straight-Through.

- PC0 → Hub0 → Port 1.
- PC1 → Hub0 → Port 2.
- AccessPoint0 → Hub0 → Port 3.

Keep the existing IP addresses.

**Step 34: Test connectivity**

Open PC0 → Desktop → Command Prompt.

Command: `ping 192.168.1.2`

Expected result: Reply from 192.168.1.2.

## **PART 7: Save the experiment**

**Step 35: Save Packet Tracer file**

Click File → Save As.

Filename: `CN_Experiment_2.pkt`

**Important notes:**

- LAN card installation and physical cable crimping are hardware activities; Packet Tracer simulates their connectivity.
- `ifconfig` is the Linux equivalent of Windows `ipconfig`.
- `traceroute` is the Linux equivalent of Windows `tracert`.
- Nmap, Pathping and NBTSTAT may need to be demonstrated outside Packet Tracer.
- Hub and switch are alternatives. You do not need both in the same network demonstration.