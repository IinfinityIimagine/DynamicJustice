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