
# Cassette Composition

![image](tanks.jpeg)
For more information about the composition of the cassette, see [this link](https://www.3m.com/3M/en_US/company-us/all-3m-products/~/3M-Scotch-Brite-Heavy-Duty-Scrub-Sponge-2-Pack/?N=5002385+3294857497&rt=rud).

## tank1 (right side when facing the label):
- 130 ml of detergent (concentration < 5%)
- 4.33 ml used per wash, for a total of 30 washes
- 4.33 ml of detergent per 1000 ml of water = 0.433% concentration, i.e. 1:231 dilution.

## tank2 (left side when facing the label):
- 35 ml of rinse aid (concentration < 5%)
- 1.17 ml used per wash, for a total of 30 washes
- 1.17 ml of rinse aid per 1000 ml of water = 0.117% concentration, i.e. 1:854 dilution.


# Arduino connection
See the Draw.io schematic: [arduino_connection.drawio](arduino_connection.drawio)


# Reverse engineering with Pickit Serial Analyzer

1- Connect the cassette to the Pickit

		- Pickit: VCC is the second pin from the right with the symbol
		- cassette: component on the top PCB, VCC is the first pin on the right

2- Start Pickit Serial Analyzer

- voltage: 3.3V
- frequency : 100kHz

3- To read memory (Basic Operations > Read) :

```
S_ A0 0 RS A1 FF P_
```

You must see 256 bytes of the memory

4- To write value (Basic Operations > Write) :

```
S_ A0 A1 <value>
```

value :
```
0 washes -> 50
30 washes -> 4e
```
