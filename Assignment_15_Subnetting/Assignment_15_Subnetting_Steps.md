# **ASSIGNMENT 15 — SUBNETTING AND IP ADDRESSING (PACKET TRACER)**

**Software:** Cisco Packet Tracer

## **PART A: BUILD THE NETWORK TOPOLOGY**

### **Step 1: Open Cisco Packet Tracer**

1. Open Cisco Packet Tracer.
2. Click **File → New** to open a blank workspace.

### **Step 2: Add 1 Router**

1. From the bottom-left panel, click **Network Devices → Routers**.
2. Select **2911 Router**.
3. Drag and drop one router onto the workspace.
4. Keep its name as **Router0**.

### **Step 3: Add 2 PCs**

1. Click **End Devices** in the bottom-left panel.
2. Select **PC**.
3. Drag and drop 2 PCs onto the workspace.
4. Place PC0 on the left side of Router0 and PC1 on the right side.

### **Step 4: Connect PC0 to Router0**

1. Click **Connections (lightning icon)**.
2. Select **Automatically Choose Connection Type** (lightning bolt).
3. Click PC0 → select **FastEthernet0**.
4. Click Router0 → select **GigabitEthernet0/0**.

### **Step 5: Connect PC1 to Router0**

1. Select **Automatically Choose Connection Type** again.
2. Click PC1 → select **FastEthernet0**.
3. Click Router0 → select **GigabitEthernet0/1**.

Your topology is now ready.

**Note:** No switch is required for this topology. Both PCs connect directly to different router interfaces.

## **PART B: UNDERSTAND THE SUBNETTING**

### **Step 6: Identify the Original Network**

The original network is:

`192.168.1.0/24`

We need to divide this network into two `/26` subnets.

A `/26` subnet uses the following subnet mask:

`255.255.255.192`

Each `/26` subnet contains:

- Total IP addresses: 64
- Usable IP addresses: 62
- Network ID: First address
- Broadcast address: Last address

### **Step 7: Identify Subnet 1**

The first subnet has the following details:

Network ID:\
`192.168.1.0`

Usable IP Range:\
`192.168.1.1 – 192.168.1.62`

Broadcast Address:\
`192.168.1.63`

Subnet Mask:\
`255.255.255.192`

### **Step 8: Identify Subnet 2**

The second subnet has the following details:

Network ID:\
`192.168.1.64`

Usable IP Range:\
`192.168.1.65 – 192.168.1.126`

Broadcast Address:\
`192.168.1.127`

Subnet Mask:\
`255.255.255.192`

## **PART C: PC IP ADDRESS CONFIGURATION**

### **Step 9: Assign IP Address to PC0**

1. Click **PC0**.
2. Go to **Desktop → IP Configuration**.
3. Select **Static**.
4. Enter the following details:

IP Address:\
`192.168.1.2`

Subnet Mask:\
`255.255.255.192`

Default Gateway:\
`192.168.1.1`

### **Step 10: Assign IP Address to PC1**

1. Click **PC1**.
2. Go to **Desktop → IP Configuration**.
3. Select **Static**.
4. Enter the following details:

IP Address:\
`192.168.1.66`

Subnet Mask:\
`255.255.255.192`

Default Gateway:\
`192.168.1.65`

## **PART D: ROUTER0 INTERFACE CONFIGURATION**

### **Step 11: Configure Router0 GigabitEthernet0/0**

1. Click **Router0**.
2. Open the **CLI** tab.
3. Press Enter.
4. Enter the following commands one by one:

```
enable
configure terminal
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.192
no shutdown
exit
```

5\. The GigabitEthernet0/0 interface is now configured and enabled.

### **Step 12: Configure Router0 GigabitEthernet0/1**

1. Continue in the Router0 CLI.
2. Enter the following commands:

```
interface gigabitEthernet 0/1
ip address 192.168.1.65 255.255.255.192
no shutdown
exit
```

3\. The GigabitEthernet0/1 interface is now configured and enabled.

### **Step 13: Save Router Configuration**

1\. Enter the following commands:

```
end
copy running-config startup-config
```

2. Press Enter if prompted to confirm the destination filename.
3. The router configuration is now saved.

## **PART E: VERIFY IP ADDRESS CONFIGURATION**

### **Step 14: Verify Router Interfaces**

1. Click **Router0 → CLI**.
2. Enter:

```
show ip interface brief
```

3. Check the output.
4. Verify that:
   - GigabitEthernet0/0 has IP address `192.168.1.1`.
   - GigabitEthernet0/1 has IP address `192.168.1.65`.
   - Both interfaces show **up/up**.

### **Step 15: Verify Routing Table**

1\. In Router0 CLI, enter:

```
show ip route
```

2. Check the routing table.
3. Both subnet networks should appear as directly connected networks:
   - `192.168.1.0/26`
   - `192.168.1.64/26`

## **PART F: TEST CONNECTIVITY**

### **Step 16: Ping PC1 from PC0**

1. Click **PC0**.
2. Go to **Desktop → Command Prompt**.
3. Enter the following command:

```
ping 192.168.1.66
```

4. Press Enter.
5. Check whether you receive successful replies from `192.168.1.66`.

**Note:** The first ping may time out while ARP resolves the destination MAC address. Run the ping command again to confirm connectivity.

## **PART G: SAVE THE PACKET TRACER PROJECT**

### **Step 17: Save the Router Configuration**

Ensure you have already executed:

```
copy running-config startup-config
```

Press Enter if prompted.

### **Step 18: Save the Packet Tracer File**

1. Press **Ctrl + S**.
2. If prompted, choose the folder where you want to save the assignment.
3. Enter the following filename:

`Assignment_15.pkt`

4\. Click **Save**.

**Note:** PC IP settings are saved automatically with the Packet Tracer project. No separate CLI save command is required for PCs.

## **RESULT**

Subnetting of the network `192.168.1.0/24` into two `/26` subnets was successfully performed in Cisco Packet Tracer. IP addresses and subnet masks were assigned to both PCs and router interfaces. Connectivity between PCs belonging to different subnets was verified successfully using the ping command.