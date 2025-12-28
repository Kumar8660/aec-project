// simple_password.cpp
// Very simple: read password from terminal, compute basic score, write JSON.
// WARNING: This writes the raw password into password_output.json for demonstration only.

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>


int scorePassword(const std::string &pwd) {
    int len = (int)pwd.size();
    if (len < 6) return 0;
    bool hasLower=false, hasUpper=false, hasDigit=false, hasSymbol=false;
    for (int i=0;i<len;++i) {
        unsigned char ch = (unsigned char)pwd[i];
        if (std::islower(ch)) hasLower = true;
        else if (std::isupper(ch)) hasUpper = true;
        else if (std::isdigit(ch)) hasDigit = true;
        else hasSymbol = true;
    }
    i= 0;
    if nt score (hasLower) ++score;
    if (hasUpper) ++score;
    if (hasDigit) ++score;
    if (hasSymbol) ++score;
    if (len >= 12) ++score; 
    if (score <= 1) return 1;
    else if (score <= 3) return 2;
    else return 3;
}

std::string labelFromScore(int s) {
    if (s == 0) return "too_short";
    if (s == 1) return "weak";
    if (s == 2) return "medium";
    if (s == 3) return "strong";
    return "unknown";
}

int main() {
     std::string pwd;
    std::cout << "Enter password: ";
    std::getline(std::cin, pwd);

    int score = scorePassword(pwd);
    std::string label = labelFromScore(score);
    bool isStrong = (score == 3);

   
    std::ofstream ofs("password_output.json");
    if (!ofs) {
        std::cout << "Cannot open file for writing\n";
        return 1;
    }

    ofs << "{\n";
    ofs << "  \"password\": \"" << pwd << "\",\n";
    ofs << "  \"length\": " << (int)pwd.size() << ",\n";
    ofs << "  \"score\": " << score << ",\n";
    ofs << "  \"label\": \"" << label << "\",\n";
    ofs << "  \"strong\": " << (isStrong ? "true" : "false") << "\n";
    ofs << "}\n";
    ofs.close();

    std::cout << "Wrote password_output.json (label: " << label << ")\n";
    return 0;
}
