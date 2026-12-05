// 2019 Day 1 Part 2: The Tyranny of the Rocket Equation
// Original story: https://adventofcode.com/2019/day/1
// Problem: Include fuel's own fuel.
// Approach: Repeat formula until nonpositive and accumulate positive values.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import java.nio.file.*;
public class Solution {
    static long total(long mass) {
        long got = 0;
        while (true) {
            mass = mass / 3 - 2;
            if (mass <= 0) return got;
            got += mass;
        }
    }
    public static void main(String[] args) throws Exception {
        long sum = 0;
        for (String line : Files.readString(Path.of("input.txt")).split("\\R")) {
            if (line.isBlank()) continue;
            sum += total(Long.parseLong(line.trim()));
        }
        System.out.println(sum);
    }
}
