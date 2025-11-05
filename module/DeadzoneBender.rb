#!ruby
require "./utils/select_ports.rb"
require "time"

def pitch_bend_value(lsb, msb)
    value = msb * 2 ** 7 + lsb
end

def pitch_bend_to_midi(value)
    return value % 2 ** 7, value / 2 ** 7
end

Center = 2 ** 13
Deadzone_sensitivity = 5
$centered = true
$calibrated = false
$calibration_time_seconds = 5
$mean = 0
$deadzone_high = Center
$deadzone_low = Center
$values = []

def rescale_pitchbend_with_deadzone(value)
    if value > $deadzone_low and value < $deadzone_high
        lsb, msb = 0, 64 if not $centered
        $centered = true
        return lsb, msb
    end
    $centered = false
    mean = $values[$mean]
    upper = value < mean ? $deadzone_low : $values[-1]
    lower = value < mean ? $values[0] : $deadzone_high
    frac = (value.to_f - lower) / (upper - lower)
    output = (value < mean ? 0 : Center - 1) + Center * frac
    # puts "low=#{lower} mean=#{mean} high=#{upper} in=#{value} out=#{output} center=#{Center}"
    return pitch_bend_to_midi(output.to_i)
end

def calibrate(value)
    $values.append(value)
    $values.sort!
    $mean = $values.index(value)
    uniq = $values.uniq
    mean = uniq.index(value)
    $deadzone_high = uniq[[mean + Deadzone_sensitivity, uniq.size - 1].min]
    $deadzone_low = uniq[[mean - Deadzone_sensitivity, 0].max]
    # puts "low=#{$deadzone_low} mean=#{$mean} high=#{$deadzone_high} all=#{$values.to_s}"
end

begin
    start = Time.now.to_f
    $midin, $midout = selectPorts
    puts "Calibrating for at least #{$calibration_time_seconds} seconds"
    $midin.receive_channel_message { |command, pitch, velocity|
        timestamp = Time.now.to_f
        # puts "#{timestamp} : #{command} #{pitch} #{velocity}"
        begin
            if command & ~0xF == 0xE0
                if not $calibrated
                    calibrate(pitch_bend_value(pitch, velocity))
                    # puts "Calibrate: msb=#{velocity} lsb=#{pitch}"
                else
                    lsb, msb = rescale_pitchbend_with_deadzone(pitch_bend_value(pitch, velocity))
                    puts "msb=#{msb} lsb=#{lsb}"
                    $midout.send_channel_message(command, lsb, msb) if lsb
                end
            else
                $calibrated = true if timestamp > start + $calibration_time_seconds
                $midout.send_channel_message(command, pitch, velocity)
            end
        rescue Interrupt => e
            puts e
            throw e
        rescue => e
            puts e
        end
    }
    sleep
rescue Interrupt => e
    puts e
    gets
rescue => e
    puts e
    gets
ensure
    $midin.close_port
    $midout.close_port
    puts "Ports Closed"
end