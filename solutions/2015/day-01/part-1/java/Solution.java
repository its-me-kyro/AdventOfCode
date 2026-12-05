// 2015 Day 1 Part 1: Not Quite Lisp
// Original story: https://adventofcode.com/2015/day/1
// Problem: Compute Santa's final floor from parentheses.
// Approach: Sum +1 for opening and -1 for closing.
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
        }
        System.out.println(floor);
    }
}
