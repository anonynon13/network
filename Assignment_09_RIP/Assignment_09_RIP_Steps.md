# **ASSIGNMENT 9 — DYNAMIC ROUTING USING RIP v2**

**Software:** Cisco Packet Tracer

## **PART A: BUILD THE NETWORK TOPOLOGY**

### **Step 1: Open Cisco Packet Tracer**

1. Open Cisco Packet Tracer.
2. Click **File → New** to open a blank workspace.

### **Step 2: Add 3 Routers**

1. From the bottom-left panel, click **Network Devices → Routers**.
2. Select **2911 Router**.
3. Drag and drop 3 routers onto the workspace.
4. Arrange them horizontally.
5. Rename them Router0, Router1 and Router2:
   - Click the router.
   - Go to **Config → Global → Display Name**.
   - Enter the respective router name.

### **Step 3: Add 2 PCs**

1. Click **End Devices** in the bottom-left panel.
2. Select **PC**.
3. Drag and drop 2 PCs onto the workspace.
4. Place PC0 on the left side of Router0 and PC1 on the right side of Router2.

### **Step 4: Connect PC0 to Router0**

1. Click **Connections (lightning icon)**.
2. Select **Copper Cross-Over**.
3. Click PC0 → select **FastEthernet0**.
4. Click Router0 → select **GigabitEthernet0/0**.

### **Step 5: Connect Router0 to Router1**

1. Select **Copper Cross-Over**.
2. Click Router0 → select **GigabitEthernet0/1**.
3. Click Router1 → select **GigabitEthernet0/0**.

### **Step 6: Connect Router1 to Router2**

1. Select **Copper Cross-Over**.
2. Click Router1 → select **GigabitEthernet0/1**.
3. Click Router2 → select **GigabitEthernet0/0**.

### **Step 7: Connect Router2 to PC1**

1. Select **Copper Cross-Over**.
2. Click Router2 → select **GigabitEthernet0/1**.
3. Click PC1 → select **FastEthernet0**.

Your network topology is now ready.

## **PART B: IP ADDRESS CONFIGURATION**

**Important:** First configure the IP addresses and subnet masks of both PCs. Then configure the router interfaces separately through the CLI.

### **Step 8: Assign IP Address to PC0**

1. Click **PC0**.
2. Go to **Desktop → IP Configuration**.
3. Select **Static**.
4. Enter the following details:

IP Address:\
`192.168.1.2`

Subnet Mask:\
`255.255.255.0`

Default Gateway:\
`192.168.1.1`

### **Step 9: Assign IP Address to PC1**

1. Click **PC1**.
2. Go to **Desktop → IP Configuration**.
3. Select **Static**.
4. Enter the following details:

IP Address:\
`192.168.3.2`

Subnet Mask:\
`255.255.255.0`

Default Gateway:\
`192.168.3.1`

## **PART C: ROUTER INTERFACE IP CONFIGURATION AND RIP v2**

We will configure the router interfaces first and then enable RIP version 2 for dynamic routing.

### **Step 10: Configure Router0 Interfaces**

1. Click **Router0**.
2. Open the **CLI** tab.
3. Press Enter.
4. Type the following commands one by one:

```
enable
configure terminal
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.12.1 255.255.255.252
no shutdown
exit
```

5\. Both interfaces of Router0 are now configured and enabled.

### **Step 11: Configure Router1 Interfaces**

1. Click **Router1**.
2. Open the **CLI** tab.
3. Press Enter.
4. Type the following commands one by one:

```
enable
configure terminal
interface gigabitEthernet 0/0
ip address 10.0.12.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.23.1 255.255.255.252
no shutdown
exit
```

5\. Both interfaces of Router1 are now configured and enabled.

### **Step 12: Configure Router2 Interfaces**

1. Click **Router2**.
2. Open the **CLI** tab.
3. Press Enter.
4. Type the following commands one by one:

```
enable
configure terminal
interface gigabitEthernet 0/0
ip address 10.0.23.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.3.1 255.255.255.0
no shutdown
exit
```

5\. Both interfaces of Router2 are now configured and enabled.

### **Step 13: Check Router Connections**

1. Wait for the connection indicators to turn green.
2. Check that all connected interfaces are active.
3. If any connection remains red, check the cable and interface configuration.

## **PART D: CONFIGURE DYNAMIC ROUTING USING RIP v2**

### **Step 14: Configure RIP v2 on Router0**

1. Click **Router0**.
2. Open the **CLI** tab.
3. Enter the following commands:

```
enable
configure terminal
router rip
version 2
no auto-summary
network 192.168.1.0
network 10.0.0.0
end
copy running-config startup-config
```

4. Press Enter if prompted to confirm the destination filename.
5. RIP version 2 is now configured on Router0.

### **Step 15: Configure RIP v2 on Router1**

1. Click **Router1**.
2. Open the **CLI** tab.
3. Enter the following commands:

```
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
end
copy running-config startup-config
```

4. Press Enter if prompted to confirm the destination filename.
5. RIP version 2 is now configured on Router1.

### **Step 16: Configure RIP v2 on Router2**

1. Click **Router2**.
2. Open the **CLI** tab.
3. Enter the following commands:

```
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
network 192.168.3.0
end
copy running-config startup-config
```

4. Press Enter if prompted to confirm the destination filename.
5. RIP version 2 is now configured on Router2.

**Important commands:**

- `router rip` starts the RIP routing process.
- `version 2` enables RIP version 2.
- `no auto-summary` disables automatic network summarization.
- `network` specifies the networks participating in RIP.
- `copy running-config startup-config` saves the router configuration.

## **PART E: VERIFY RIP CONFIGURATION**

### **Step 17: Verify Routing Table**

1. Click **Router0 → CLI**.
2. Enter:

```
show ip route
```

3. Check the routing table.
4. Look for routes marked with **R**.
5. These indicate routes learned through RIP.
6. You should find the remote network `192.168.3.0/24`.

### **Step 18: Verify RIP Protocol Information**

1. Click **Router0 → CLI**.
2. Enter:

```
show ip protocols
```

3\. Check the output for:

- Routing Protocol: RIP
- Sending and receiving version: 2
- Advertised networks
- Routing information sources

### **Step 19: Verify Routing on Other Routers**

1\. Click **Router1 → CLI** and enter:

```
show ip route
```

2. Check for RIP routes marked with **R**.
3. Click **Router2 → CLI** and enter:

```
show ip route
```

4\. Check whether the remote network `192.168.1.0/24` appears as an RIP route.

## **PART F: TEST CONNECTIVITY**

### **Step 20: Ping PC1 from PC0**

1. Click **PC0**.
2. Go to **Desktop → Command Prompt**.
3. Enter the following command:

```
ping 192.168.3.2
```

4. Press Enter.
5. Check whether you receive successful replies from PC1.

### **Step 21: Save the Packet Tracer Project**

1. Click **File → Save As**.
2. Select the folder where you want to save your assignment.
3. Enter the following filename:

`Assignment_09_RIP.pkt`

4\. Click **Save**.

## **RESULT**

Dynamic routing using RIP version 2 was successfully configured in Cisco Packet Tracer using three routers. RIP routes were exchanged between routers, routing tables were updated dynamically, and connectivity between PC0 and PC1 was verified using the ping command.