// digits = "34"
// letter = "defghi"
// "de", "df", "dg", "dh", "di"
// "ef", "eg", "eh", "ei"
// "fg", "fh", "fi"
// "gh", "gi"
// "hi"

/*
New approach, with the help of AI, the main idea
keeps, but the way we were thinking the combinations
was incorrect.

Because, with 34 there are 2 positions and each
position can take one letter. So, for example
"de" does not count, because the letter comes from
the same digit.

So, this makes me think, each digit needs to take
each letter it represents, fro example
3 should take d, e and f and, 4 should take g, h and i
with that two digits, we have the next combiantions:

dg
dh
di
eg
eh
ei
fg
fh
fi

With this combinations, the problem gives us a hint, a for
loop that runs for each letter that a digit could take,
each level represents a digit and a for loop runs on every
letter that digit could take, our stop condition is when
each digit has take at least one letter, the recursion three
would look like this

d - dg, dh, di
e - eg, eh, ei
f - fg, fh, fi

So, I think is important to mantain a map from digits
to letters that it represents.

Pseudocode:

We go for each digit, then for each word
that digit could take we add it to our
current combination, then we pass
to the next level (a new digit) and the same
ocurrs for each letter, that digit represents
add to our current combination.

If we have reached a combiantion of size
equals size of our digits array, that means
a valid combination, we add it to our global
combinations array and return.

There is a backtrack approach, because for example
from this branch d - dg, dh, di, we go with digit d
then we pass to the next level, (digit 4) 4 could take
g, h and i, when we create dg and return we need to
pop out that g from our current combination, because
the next letter 4 could take is h, to create dh.

And the same ocurrs one level up, when we have created
all posible combinations with d, 3 needs to take the
next letter value, "e", so we pop out d, the for loop
goes to the next letter, add it to our current
combination and the same ocurrs, pass the next digit
runs the for loop and so on.

We return a list of all posible combinations with
that digits.

*/

class Solution {
   public:
    void helper(int i, string& digits, vector<string>& combinations, string& curr,
                unordered_map<char, string>& dL) {
        if ((int)curr.size() == (int)digits.size()) {
            combinations.push_back(curr);
            return;
        }

        for (int j = 0; j < dL[digits[i]].size(); j++) {
            curr.push_back(dL[digits[i]][j]);
            helper(i + 1, digits, combinations, curr, dL);
            curr.pop_back();
        }
    }
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        unordered_map<char, string> dL = {{'2', "abc"}, {'3', "def"},  {'4', "ghi"}, {'5', "jkl"},
                                          {'6', "mno"}, {'7', "pqrs"}, {'8', "tuv"}, {'9', "wxyz"}};

        vector<string> combinations;
        string curr;

        helper(0, digits, combinations, curr, dL);

        return combinations;
    }
};
