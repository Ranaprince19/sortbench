#!/usr/bin/env tclsh
# Reads the benchmark CSV and prints one table per input pattern.
# The fastest algorithm for each size is marked with *.
# Usage: tclsh scripts/report.tcl results/results.csv

proc readResults {path} {
    set fh [open $path r]
    set lines [split [string trim [read $fh]] "\n"]
    close $fh

    set data [dict create]
    foreach line [lrange $lines 1 end] {          ;# skip the header row
        lassign [split [string trim $line] ","] algo pattern size ms
        dict set data $pattern $size $algo $ms    ;# nested dict
    }
    return $data
}

proc fastest {times} {
    set best ""
    dict for {algo ms} $times {
        if {$best eq "" || $ms < [dict get $times $best]} {
            set best $algo
        }
    }
    return $best
}

proc printTable {pattern bySize algos} {
    puts "\nInput: $pattern (median time in ms, * = fastest)"
    set header [format "%10s" size]
    foreach algo $algos {
        append header [format "%13s" $algo]
    }
    puts $header
    puts [string repeat "-" [string length $header]]

    foreach size [lsort -integer [dict keys $bySize]] {
        set times [dict get $bySize $size]
        set best [fastest $times]
        set row [format "%10d" $size]
        foreach algo $algos {
            if {[dict exists $times $algo]} {
                set mark [expr {$algo eq $best ? "*" : " "}]
                append row [format "%12.3f%s" [dict get $times $algo] $mark]
            } else {
                append row [format "%12s " "-"]
            }
        }
        puts $row
    }
}

if {[llength $argv] != 1} {
    puts stderr "usage: tclsh report.tcl <results.csv>"
    exit 2
}
if {[catch {readResults [lindex $argv 0]} data]} {
    puts stderr "error: $data"
    exit 1
}
dict for {pattern bySize} $data {
    printTable $pattern $bySize {insertion merge quick heap std}
}
