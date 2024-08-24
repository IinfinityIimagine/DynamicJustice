#!ruby
require "./utils/select_ports.rb"
require "time"

# just intonations
$limit7 = [1, 16.0/15, 9.0/8, 6.0/5, 5.0/4, 4.0/3, 7.0/5, 3.0/2, 8.0/5, 5.0/3, 7.0/4, 15.0/8]
$limit5 = [1, 16.0/15, 9.0/8, 6.0/5, 5.0/4, 4.0/3, 64.0/45, 3.0/2, 8.0/5, 5.0/3, 9.0/5, 15.0/8]

# brute force discreet logarithm
def dlog(gen, n, target)
    idx = 0
    val = 0
    while val != target
        idx += 1
        val += gen
        val %= n
    end
    return idx
end

$circle_of_fifths = (0...12).map { |x|  dlog(7, 12, x)  }

def meantone_gen(cof, gen)
    ratio = gen**cof
    raise "invalid tuning ratio" if ratio <= 0
    ratio /= 2 while ratio >= 2
    ratio *= 2 while ratio < 1
    return ratio
end

$generator12 = 2**(7.0/12)
$generator5 = 3.0/2
# $generator4 = 3.0/2 * (81.0/80) ** (-1.0/4)
$generator4 = 5.0**(1.0/4)
# $generator3 = 3.0/2 * (81.0/80) ** (-1.0/3)
$generator3 = (10.0/3)**(1.0/3)
# $generator2 = 3.0/2 * (81.0/80) ** (-1.0/2)
$generator2 = (20.0/9)**(1.0/2)

$meantone12 = $circle_of_fifths.map { |x| meantone_gen(x, $generator12)  }
$meantone5 = $circle_of_fifths.map { |x| meantone_gen(x, $generator5)  }
$meantone4 = $circle_of_fifths.map { |x| meantone_gen(x, $generator4)  }
$meantone3 = $circle_of_fifths.map { |x| meantone_gen(x, $generator3)  }

$equal = $meantone12
$pythagorean = $meantone5
$quarter_meantone = $meantone4
$third_meantone = $meantone3

$tuningRegistry = {
    "equal" => $equal,
    "eq" => $equal,
    "12tet" => $equal,
    "12" => $equal,
    "meantone12" => $equal,
    "12meantone" => $equal,

    "5limit" => $limit5,
    "limit5" => $limit5,
    "just5" => $limit5,
    "5just" => $limit5,

    "7limit" => $limit7,
    "limit7" => $limit7,
    "just7" => $limit7,
    "7just" => $limit7,

    "pythagorean" => $pythagorean,
    "meantone5" => $pythagorean,
    "quintalmeantone" => $pythagorean,
    "fifthmeantone" => $pythagorean,

    "meantone4" => $meantone4,
    "quartermeantone" => $meantone4,
    "quartalmeantone" => $meantone4,
    "fourthmeantone" => $meantone4,

    "meantone3" => $meantone3,
    "thirdmeantone" => $meantone3,

    "meantone2" => $meantone2,
    "secondmeantone" => $meantone2,
}

$cannonicalTunings = [
    "12-TET",
    "5-limit",
    "7-limit",
    "pythagorean",
    "quarter meantone",
    "third meantone",
    "second meantone",
]

def getTuning(name)
    return name ? $tuningRegistry[name.delete('^A-Za-z0-9').downcase] : nil
end

def selectTuning(args)
    tuning = getTuning args[0]
    monophonic = getTuning args[1]
    while not tuning
        puts "Select Tuning:"
        $cannonicalTunings.each_with_index { |name, i|
            puts "#{i} : #{name}"
        }
        if (canon = STDIN.gets) =~ /^\d+$/ and $cannonicalTunings[canon.to_i]
            puts "Tuning harmony according to #{$cannonicalTunings[canon.to_i]}"
            tuning = getTuning $cannonicalTunings[canon.to_i]
            break
        end
        puts "Invalid Input. Please try again..."
    end
    while not monophonic
        puts "Select Default Tuning for Monophonic Playing:"
        $cannonicalTunings.each_with_index { |name, i|
            puts "#{i} : #{name}"
        }
        if (canon = STDIN.gets) =~ /^\d+$/ and $cannonicalTunings[canon.to_i]
            puts "Tuning monophonic playing according to #{$cannonicalTunings[canon.to_i]}"
            monophonic = getTuning $cannonicalTunings[canon.to_i]
            break
        end
        puts "Invalid Input. Please try again..."
    end
    return tuning, monophonic
end

def complexity(frac, limit)
    raise "ratio out of range" if frac >=2 or frac < 1
    den = 1
    num = frac
    while den < limit and num != num.to_i
        den += 1
        num = frac * den
    end
    raise "failed to decompose fraction" if frac != num/den and den < limit
    return num.to_i * (1 + 1.0/limit) + den - 2
end

def slot(pitch, ref = 69) return (pitch - ref).round % 12 end

def octave(pitch, channel = slot(pitch)) return (pitch - 69).round - channel end

def valid(note) return note[3] > 0 end

def basis(pitch)
    consonances = $active.map { |note|
        # puts "Entry: #{note[0]}, #{note[1]}, #{note[2]}, #{note[3]}"
        (valid note) ? $consonance[slot(pitch, note[1])] : $maxcons
    }
    ratio = consonances.index(consonances.min)
    ret = $active[ratio]
    return ret if valid ret
    return [440, 69, 69, 0] if $monophonic != $equal
    channel = slot pitch
    return [440.0 * $monophonic[channel], pitch, pitch, 0]
end

def pitch_bend(semitones, range)
    semitones += 12 while semitones < -6
    semitones -= 12 while semitones > 6
    throw "Error: Outisde Adjustment Range" if semitones.abs > 0.5
    adjust = (0x2000 * (1 + semitones / range)).to_i
    throw "Error adjust=#{adjust}" if adjust < 0x0 or adjust > 0x3FFF
    return adjust >> 7, adjust & 0x7F
end

def tune(pitch)
    freq, ref, _, num = basis pitch
    puts "Basis: #{freq}, #{ref}, #{_}, #{num}"
    freq *= $tuning[slot(pitch, ref)]
    freq /= 2 while freq >= 880
    freq *= 2 while freq < 440
    ref_key = 69 + (Math.log(freq/440.0, 2) * 12).round
    ref = 440.0 * 2 ** ((slot(pitch).round % 12).to_f / 12)
    adjust = Math.log(freq/ref, 2) * 12
    puts "#{freq}, #{ref}, #{ref_key}, #{_}, #{num}, #{adjust}"
    msb, lsb = pitch_bend(adjust, 2)
    ref_key -= 12 if adjust > 11
    puts "Just:#{freq}, 12TET:#{ref}, msb:#{msb}, lsb:#{lsb}"
    return freq, msb, lsb, ref_key, num
end

$lock = Mutex.new

def updateTuning!(command, pitch) $lock.synchronize {
    freq, msb, lsb, ref, num = tune pitch
    channel = slot pitch
    $active[channel] = [freq, 69 + channel, ref, $active[channel][3] + 1]
    $midout.send_channel_message(0xE0 | channel, lsb, msb)
    return command & ~0xF | channel, ref + octave(pitch, channel)
} end

def find!(pitch) $lock.synchronize {
    timestamp = Time.now.to_f
    puts "#{timestamp} : FINDING #{pitch}"
    channel = slot pitch
    note = $active[channel]
    throw "Error: Not found" if not valid note
    pitch = note[2] + octave(pitch, channel)
    $active[channel][3] -= 1
    puts "FOUND: c:#{channel} p:#{pitch}"
    return channel, pitch
} end

def process!(command, pitch, velocity)
    begin
    case command & ~0xF
        when 0x80 then
            channel, pitch = find!(pitch)
            $midout.send_channel_message(0x80 | channel, pitch, velocity)
        when 0x90 then
            command, pitch = updateTuning!(command, pitch)
            $midout.send_channel_message(command, pitch, velocity)
        when 0xe0 then
        else    (0...16).each { |channel|  $midout.send_channel_message(command & ~0xF | channel, pitch, velocity) }
    end
    rescue => e
        puts e
    ensure
        # $active.each { |note| puts note.to_s }
    end
end

begin
    $tuning, $monophonic = selectTuning ARGV
    $active = $monophonic.each_with_index.map { |ratio, i|  [440 * ratio, 69 + i, 69 + i, 0]  }
    $consonance = $tuning.map { |f| complexity(f, 10**5) }
    $maxcons = $consonance.max + 1
    $midin, $midout = selectPorts
    $midin.receive_channel_message { |command, pitch, velocity|
        timestamp = Time.now.to_f
        # puts "#{timestamp} : #{command} #{pitch} #{velocity}"
        # process!(command - 0x10, pitch, velocity) if command & ~0xF == 0x90 and velocity == 0
        command -= 0x10 if command & ~0xF == 0x90 and velocity == 0
        process!(command, pitch, velocity)
    }
    sleep
rescue Interrupt => e
    puts e
    STDIN.gets
rescue => e
    puts e
    STDIN.gets
ensure
    $active.each { |note|
        channel, pitch = find!(note[1])
        $midout.send_channel_message(0x80 | channel, pitch, 128)
    }
    $midin.close_port
    $midout.close_port
    puts "Ports Closed"
end
