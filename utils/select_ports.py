import rtmidi

def select_ports():
    while True:
        midin = rtmidi.MidiIn()
        print("Select Input Device")
        for i, name in enumerate(midin.get_ports()):
            print(f"{i} : {name}")
        port = input()
        if port.isdigit() and int(port) < len(midin.get_ports()):
            midin.open_port(int(port))
            break
        print("Refreshing...")

    # Select Output Device
    while True:
        midout = rtmidi.MidiOut()
        print("Select Output Device")
        for i, name in enumerate(midout.get_ports()):
            print(f"{i} : {name}")
        port = input()
        if port.isdigit() and int(port) < len(midout.get_ports()):
            midout.open_port(int(port))
            break
        print("Refreshing...")
    return midin, midout

if __name__ == "__main__":
    select_ports()