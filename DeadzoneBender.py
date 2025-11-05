import time
import rtmidi
from utils.select_ports import select_ports

def pitch_bend_value(lsb, msb):
    value = msb * 2 ** 7 + lsb
    return value

def pitch_bend_to_midi(value):
    return value % 2 ** 7, value // 2 ** 7

Center = 2 ** 13
Deadzone_sensitivity = 5
centered = True
calibrated = False
calibration_time_seconds = 5
mean_index = 0
deadzone_high = Center
deadzone_low = Center
values = []

def rescale_pitchbend_with_deadzone(value):
    global centered, mean_index, deadzone_low, deadzone_high
    if deadzone_low < value < deadzone_high:
        if not centered:
            lsb, msb = 0, 64
        centered = True
        return lsb, msb
    centered = False
    mean_value = values[mean_index]
    upper = deadzone_low if value < mean_value else values[-1]
    lower = values[0] if value < mean_value else deadzone_high
    frac = (value - lower) / (upper - lower)
    output = (0 if value < mean_value else Center - 1) + Center * frac
    return pitch_bend_to_midi(int(output))

def calibrate(value):
    global mean_index, deadzone_high, deadzone_low
    values.append(value)
    values.sort()
    mean_index = values.index(value)
    unique_values = list(set(values))
    unique_values.sort()
    mean = unique_values.index(value)
    deadzone_high = unique_values[min(mean + Deadzone_sensitivity, len(unique_values) - 1)]
    deadzone_low = unique_values[max(mean - Deadzone_sensitivity, 0)]

if __name__ == "__main__":
    start_time = time.time()
    midin, midout = select_ports()
    print(f"Calibrating for at least {calibration_time_seconds} seconds")
    
    def receive_message(event, data=None):
        global calibrated
        message, deltatime = event
        timestamp = time.time()
        if message[0] & 0xF0 == 0xE0:
            pitch = pitch_bend_value(message[1], message[2])
            if not calibrated:
                calibrate(pitch)
            else:
                lsb, msb = rescale_pitchbend_with_deadzone(pitch)
                if lsb is not None and msb is not None:
                    print(f"msb={msb} lsb={lsb}")
                    midout.send_message([0xE0, lsb, msb])
        else:
            if timestamp > start_time + calibration_time_seconds:
                calibrated = True
            midout.send_message(message)

    midin.set_callback(receive_message)

    try:
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        print("Interrupted by user")
    finally:
        midin.close_port()
        midout.close_port()
        print("Ports Closed")
