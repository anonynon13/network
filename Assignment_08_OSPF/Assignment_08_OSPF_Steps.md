# **ASSIGNMENT 8 — DYNAMIC ROUTING DEPLOYMENT VIA SINGLE-AREA OSPFv2**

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
5. Rename them Router3, Router4 and Router5:
   - Click the router.
   - Go to **Config → Global → Display Name**.
   - Enter the respective router name.

### **Step 3: Add 2 PCs**

1. Click **End Devices** in the bottom-left panel.
2. Select **PC**.
3. Drag and drop 2 PCs onto the workspace.
4. Place PC0 on the left side of Router3 and PC1 on the right side of Router5.

### **Step 4: Connect PC0 to Router3**

1. Click **Connections (lightning icon)**.
2. Select **Copper Cross-Over**.
3. Click PC0 → select **FastEthernet0**.
4. Click Router3 → select **GigabitEthernet0/0**.

### **Step 5: Connect Router3 to Router4**

1. Select **Copper Cross-Over**.
2. Click Router3 → select **GigabitEthernet0/1**.
3. Click Router4 → select **GigabitEthernet0/0**.

### **Step 6: Connect Router4 to Router5**

1. Select **Copper Cross-Over**.
2. Click Router4 → select **GigabitEthernet0/1**.
3. Click Router5 → select **GigabitEthernet0/0**.

### **Step 7: Connect Router5 to PC1**

1. Select **Copper Cross-Over**.
2. Click Router5 → select **GigabitEthernet0/1**.
3. Click PC1 → select **FastEthernet0**.

Your topology is now ready.

## **PART B: IP ADDRESS CONFIGURATION**

**Important:** First configure the IP addresses and subnet masks. After that, configure OSPF using the CLI.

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

## **PART C: ROUTER INTERFACE IP CONFIGURATION**

### **Step 10: Configure Router3 Interfaces**

1. Click **Router3**.
2. Open the **CLI** tab.
3. Press Enter.
4. Type the following commands one by one to configure the interfaces.

```
enable
configure terminal
hostname Router3
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.12.1 255.255.255.252
no shutdown
exit
```

5\. Router3's interfaces are now configured and enabled.

### **Step 11: Configure Router4 Interfaces**

1. Click **Router4**.
2. Open the **CLI** tab.
3. Press Enter.
4. Type the following commands one by one.

```
enable
configure terminal
hostname Router4
interface gigabitEthernet 0/0
ip address 10.0.12.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.23.1 255.255.255.252
no shutdown
exit
```

5\. Router4's interfaces are now configured and enabled.

### **Step 12: Configure Router5 Interfaces**

1. Click **Router5**.
2. Open the **CLI** tab.
3. Press Enter.
4. Type the following commands one by one.

```
enable
configure terminal
hostname Router5
interface gigabitEthernet 0/0
ip address 10.0.23.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.3.1 255.255.255.0
no shutdown
exit
```

5\. Router5's interfaces are now configured and enabled.

### **Step 13: Check Router Connections**

1. Wait for the connection indicators to turn green.
2. Check that all the connected interfaces are active.
3. If any connection remains red, check the cable and interface configuration.

## **PART D: CONFIGURE SINGLE-AREA OSPFv2**

We will configure OSPF on all three routers using Process ID 1 and Area 0.

### **Step 14: Configure OSPF on Router3**

1. Click **Router3**.
2. Open the **CLI** tab.
3. Enter the following commands:

```
enable
configure terminal
router ospf 1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.12.0 0.0.0.3 area 0
end
```

4. OSPF is now enabled on Router3.
5. Both connected networks are advertised through OSPF Area 0.

### **Step 15: Configure OSPF on Router4**

1. Click **Router4**.
2. Open the **CLI** tab.
3. Enter the following commands:

```
enable
configure terminal
router ospf 1
network 10.0.12.0 0.0.0.3 area 0
network 10.0.23.0 0.0.0.3 area 0
end
```

4. OSPF is now enabled on Router4.
5. Both router-to-router networks are advertised through OSPF Area 0.

### **Step 16: Configure OSPF on Router5**

1. Click **Router5**.
2. Open the **CLI** tab.
3. Enter the following commands:

```
enable
configure terminal
router ospf 1
network 10.0.23.0 0.0.0.3 area 0
network 192.168.3.0 0.0.0.255 area 0
end
```

4. OSPF is now enabled on Router5.
5. Both connected networks are advertised through OSPF Area 0.

## **PART E: VERIFY OSPF CONFIGURATION**

### **Step 17: Verify OSPF Neighbors**

1. Click **Router3 → CLI**.
2. Enter:

```
show ip ospf neighbor
```

3. Check whether Router4 appears as an OSPF neighbor.
4. Similarly, click **Router4 → CLI** and enter:

```
show ip ospf neighbor
```

5. Check whether Router3 and Router5 appear as neighbors.
6. Click **Router5 → CLI** and enter:

```
show ip ospf neighbor
```

7\. Check whether Router4 appears as an OSPF neighbor.

### **Step 18: Verify Routing Table**

1. Click **Router3 → CLI**.
2. Enter:

```
show ip route
```

3. Check the routing table.
4. Look for routes marked with **O**, which indicates routes learned through OSPF.
5. You should find the remote network `192.168.3.0/24`.

### **Step 19: Verify OSPF Protocol Information**

1. Click **Router3 → CLI**.
2. Enter:

```
show ip protocols
```

3\. Check the output for:

- Routing Protocol: OSPF
- Process ID: 1
- Area: 0
- Advertised networks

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
2. Choose the folder where you want to save the assignment.
3. Enter the following filename:

`Assignment_08_OSPF.pkt`

4\. Click **Save**.

## **RESULT**

Single-Area OSPFv2 was successfully configured in Cisco Packet Tracer using three routers. OSPF neighbor relationships were established, routing tables were updated dynamically, and connectivity between PC0 and PC1 was verified using the ping command.