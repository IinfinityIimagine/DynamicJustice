require "./utils/tuning_registry.rb"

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