# ESPHome - Realdash CAN 
- working with Framework IDF and Arduino
- incomming Data is "FLOAT",    not "UINT8 UINT16, UINT32"
- was send with FRAME 66 Format
- YAML Example is for WIFI Connection to REALDASH (TCP)
- Cable Connection with uart: also possible
- sensor for incomming data (only frame44), 2x float per frame  (realdash -> esphome)

![alt text](CANBUS.jpg "Image Hover Text")
- XML File for Realdash
```xml
<?xml version="1.0" encoding="utf-8"?>
<!-- RealDash CAN XML description file, version 2 Requires RealDash version 1.5.8 or newer -->
<RealDashCAN version="2">
 
  <frames>
  
    <frame id="0x1">
      <value name="FLOAT1 from id" offset="0" length="4" float="true"></value>
      <value name="FLOAT2 from id2" offset="4" length="4" float="true"></value>
      <value name="FLOAT3 from id3" offset="8" length="4" float="true"></value>
      <value name="FLOAT4 from id4" offset="12" length="4" float="true"></value>
      <value name="FLOAT5 from id5" offset="16" length="4" float="true"></value>
      <value name="FLOAT6 from id6" offset="20" length="4" float="true"></value>
      <value name="FLOAT7 from id7" offset="24" length="4" float="true"></value>
      <value name="FLOAT8 from id8" offset="28" length="4" float="true"></value>
      <value name="FLOAT9 from id9" offset="32" length="4" float="true"></value>
      <value name="FLOAT10 from id10" offset="36" length="4" float="true"></value>
      <value name="FLOAT11 from id11" offset="40" length="4" float="true"></value>
      <value name="FLOAT12 from id12" offset="44" length="4" float="true"></value>
      <value name="FLOAT13 from id13" offset="48" length="4" float="true"></value>
      <value name="FLOAT14 from id14" offset="52" length="4" float="true"></value>
      <value name="FLOAT15 from id15" offset="56" length="4" float="true"></value>
      <value name="FLOAT16 from id16" offset="60" length="4" float="true"></value>
      <value name="FLOAT17 from id17" offset="64" length="4" float="true"></value>

    </frame>
    
    <frame id="0x2">
      <value name="FLOAT1 from id" offset="0" length="4" float="true"></value>
    </frame>

   
  </frames>
</RealDashCAN>

```

- Yaml Config for esphome

```yaml
external_components:
  - source: github://creepystefan/realdashesphome
  - source: github://nebulous/esphome-uart-link
    refresh: 0s
  
uart_tcp_server:
  id: tcp_serial
  port: 35000
  

realdash:
  uart_id: tcp_serial
  sensors:
    - canid: 500        # same HEX 0x000001f4
      id1: sens1         # Sensor ID
      id2: sens2        # Sensor ID
      .......
      id:17: sens2     # MAX id in same Frame
    - canid: 0xa1234567 # same DEC 2703443303
      id: sens2         # Sensor ID, if not use id2 = id2 frame = 00 00 00 00
     
  numbers::
    - canid: 1          # same HEX 0x00000001
      id1: eingabe1      # Number ID
      id2: eingabe2     # Number ID
    - canid: 0x00000002 # same DEC 2
      id1: sens2         # Numberr ID, if not use id2 = id2 frame = 00 00 00 00
  
  


number:
  - platform: template
    name: eingabe1
    id: eingabe1
    step: 1
    min_value: 0
    max_value: 65535
    optimistic: true
  - platform: template
    name: eingabe2
    id: eingabe2
    step: 0.1
    min_value: 0
    max_value: 4294967295
    optimistic: true
    
sensor:
  - platform: template
    name: sens1
    id: sens1
    update_interval: 1s
    lambda: |-
       return id(eingabe1).state;

  - platform: template
    name: sens2
    id: sens2
    update_interval: 1s
    lambda: |-
       return id(eingabe2).state;

#   for incomming Sensor, float value
#   frame44 only

  - platform: realdash
    realdash_id: my_realdash
    name: "Float Wert 1"
    canid: 0x1234    # canid for incomming datas
    position: id1        # float 4 first bytes in frame

  - platform: realdash
    realdash_id: my_realdash
    name: "Float Wert 2"
    canid: 0x1234    # canid for incomming datas
    position: id2        # float 4 second bytes in frame


```

# useful link
- [esphome-uart-link- UART TCP Bridge](https://github.com/nebulous/esphome-uart-link)
- [RealDash CAN Protokoll](https://github.com/janimm/RealDash-extras/blob/master/RealDash-CAN/realdash-can-protocol.md)
