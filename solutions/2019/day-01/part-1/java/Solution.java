// 2019 Day 1 Part 1: The Tyranny of the Rocket Equation
// Original story: https://adventofcode.com/2019/day/1
// Problem: Sum fuel per module mass.
// Approach: Compute floor(m/3)-2 for each mass.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        long sum = 0;
        for (String line : Files.readString(Path.of("input.txt")).split("\\R")) {
            if (line.isBlank()) continue;
            sum += Long.parseLong(line.trim()) / 3 - 2;
        }
        System.out.println(sum);
    }
}
