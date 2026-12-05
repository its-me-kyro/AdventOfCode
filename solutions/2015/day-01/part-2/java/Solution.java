// 2015 Day 1 Part 2: Not Quite Lisp
// Original story: https://adventofcode.com/2015/day/1
// Problem: Find the first basement entry.
// Approach: Scan prefix sums; return the first 1-based index with value -1.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        String data = Files.readString(Path.of("input.txt")).trim();
        int floor = 0;
        for (int i = 0; i < data.length(); i++) {
            char c = data.charAt(i);
            if (c == '(') floor++;
            else if (c == ')') floor--;
            if (floor == -1) { System.out.println(i + 1); return; }
        }
    }
}
