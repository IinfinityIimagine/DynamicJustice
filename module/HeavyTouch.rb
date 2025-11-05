#!ruby
require "./utils/select_ports.rb"
require "time"

# $heaviness = 0
def scaled_velocity(v)
    return (((v.to_f / 127) ** $heaviness) * 127).round
end

begin
    start = Time.now.to_f
    $midin, $midout = selectPorts
    print "Input heaviness: "
    $heaviness = gets.chomp.to_f.clamp(0.00001, 10.0)
    puts "using Heaviness: #{$heaviness}"
    $midin.receive_channel_message { |command, pitch, velocity|
        timestamp = Time.now.to_f
        begin
            if command & ~0x1F == 0x80 # note on and off
                v_new = scaled_velocity(velocity)
                puts "%-3d @ %-3d (<--%-3d)" % [pitch, v_new, velocity]
                $midout.send_channel_message(command, pitch, v_new)
            else
                $midout.send_channel_message(command, pitch, velocity)
            end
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