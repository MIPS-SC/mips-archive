// DOMjudge output validator for "Ger station".
// Accept iff there is one nonnegative decimal number and
// |team_output - jury_answer| <= 0.00001 (absolute error only).
// Decimal arithmetic is exact; no floating-point rounding at the boundary.
// Interface: run input_file answer_file feedback_dir [optional_flags...]
// Team output is read from stdin. Exit: 42=AC, 43=WA, 1=judge error.
// https://www.domjudge.org/docs/manual/9.0/config-advanced.html

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>

namespace {
constexpr int ACCEPTED = 42;
constexpr int WRONG_ANSWER = 43;
constexpr int JUDGE_ERROR = 1;
constexpr std::size_t MAX_TOKEN_LENGTH = 4096;
constexpr int MAX_EXPONENT = 10000;

struct Decimal {
    std::string digits; // nonnegative integer, with no leading zeros
    int exponent = 0;  // number = digits * 10^exponent
};

bool digit(char c) { return c >= '0' && c <= '9'; }

// A plain decimal or scientific notation. Negative zero is treated as zero.
bool parse_decimal(const std::string &s, Decimal &result) {
    std::size_t i = 0;
    bool negative = false;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) {
        negative = s[i] == '-';
        ++i;
    }
    std::string digits;
    int fractional_digits = 0;
    while (i < s.size() && digit(s[i])) digits += s[i++];
    if (i < s.size() && s[i] == '.') {
        ++i;
        while (i < s.size() && digit(s[i])) {
            digits += s[i++];
            ++fractional_digits;
        }
    }
    if (digits.empty()) return false;

    int exponent = 0;
    if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
        ++i;
        bool minus = false;
        if (i < s.size() && (s[i] == '+' || s[i] == '-')) {
            minus = s[i] == '-';
            ++i;
        }
        std::size_t first_exponent_digit = i;
        while (i < s.size() && digit(s[i])) {
            int next = s[i++] - '0';
            if (exponent > (MAX_EXPONENT - next) / 10) return false;
            exponent = exponent * 10 + next;
        }
        if (i == first_exponent_digit) return false;
        if (minus) exponent = -exponent;
    }
    if (i != s.size()) return false;

    std::size_t first = digits.find_first_not_of('0');
    if (first == std::string::npos) {
        result = {"0", 0};
        return true;
    }
    if (negative) return false;
    digits.erase(0, first);
    exponent -= fractional_digits;
    while (digits.back() == '0') {
        digits.pop_back();
        ++exponent;
    }
    result = {std::move(digits), exponent};
    return true;
}

bool read_number(std::istream &input, Decimal &result) {
    input >> std::ws;
    std::string token;
    while (input.peek() != std::char_traits<char>::eof()) {
        unsigned char c = static_cast<unsigned char>(input.peek());
        if (std::isspace(c)) break;
        if (token.size() == MAX_TOKEN_LENGTH) return false;
        token += static_cast<char>(input.get());
    }
    if (token.empty() || !parse_decimal(token, result)) return false;
    input >> std::ws;
    return input.peek() == std::char_traits<char>::eof() && !input.bad();
}

// Compare two nonnegative decimal integers without leading zeros.
int compare_integer(const std::string &a, const std::string &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}

// Requires a >= b. Both strings contain nonnegative decimal integers.
std::string subtract_integer(std::string a, const std::string &b) {
    int borrow = 0;
    int j = static_cast<int>(b.size()) - 1;
    for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i, --j) {
        int value = a[i] - '0' - borrow - (j >= 0 ? b[j] - '0' : 0);
        borrow = value < 0;
        if (borrow) value += 10;
        a[i] = static_cast<char>('0' + value);
    }
    std::size_t first = a.find_first_not_of('0');
    return first == std::string::npos ? "0" : a.substr(first);
}

bool within_tolerance(const Decimal &a, const Decimal &b) {
    // Scale both numbers and exactly 10^-5 to integers.
    const int common_exponent = std::min({a.exponent, b.exponent, -5});
    auto scaled = [&](const Decimal &value) {
        if (value.digits == "0") return std::string("0");
        return value.digits + std::string(value.exponent - common_exponent, '0');
    };
    std::string x = scaled(a), y = scaled(b);
    if (compare_integer(x, y) < 0) std::swap(x, y);
    const std::string difference = subtract_integer(x, y);
    const std::string tolerance = "1" + std::string(-5 - common_exponent, '0');
    return compare_integer(difference, tolerance) <= 0;
}

int verdict(const std::string &directory, int code, const std::string &message) {
    const char *name = code == JUDGE_ERROR ? "judgeerror.txt" : "judgemessage.txt";
    std::ofstream feedback(directory + "/" + name);
    if (!feedback) {
        std::cerr << "Cannot create validator feedback file.\n";
        return JUDGE_ERROR;
    }
    feedback << message << '\n';
    feedback.close();
    if (!feedback) {
        std::cerr << "Cannot write validator feedback file.\n";
        return JUDGE_ERROR;
    }
    std::cerr << message << '\n';
    return code;
}
} // namespace

int main(int argc, char **argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    if (argc < 4) {
        std::cerr << "Usage: run input_file answer_file feedback_dir [flags...]\n";
        return JUDGE_ERROR;
    }
    const std::string feedback_dir = argv[3];
    std::ifstream jury_file(argv[2]);
    Decimal expected, actual;
    if (!jury_file || !read_number(jury_file, expected)) {
        return verdict(feedback_dir, JUDGE_ERROR,
                       "Jury answer must contain exactly one nonnegative decimal number.");
    }
    if (!read_number(std::cin, actual)) {
        return verdict(feedback_dir, WRONG_ANSWER,
                       "Expected exactly one nonnegative decimal number; extra data is not allowed.");
    }
    if (!within_tolerance(actual, expected)) {
        return verdict(feedback_dir, WRONG_ANSWER,
                       "Absolute error exceeds 0.00001.");
    }
    return verdict(feedback_dir, ACCEPTED,
                   "Accepted: absolute error is at most 0.00001.");
}
