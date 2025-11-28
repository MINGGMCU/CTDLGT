#include "utils.h"

#include <iostream>
#include <limits>
#include <cctype>
#include <cstdlib>   // strtol

// Su dung namespace std trong file .cpp (khong dung trong .h)
using namespace std;

// Tach ho ten -> lay phan ten cuoi
// Vi du: "Nguyen Van A" -> "A"
string lastNameKey(const string& s) {
    size_t pos = s.find_last_of(' ');
    if (pos == string::npos) return s;
    return s.substr(pos + 1);
}

// Chuan hoa ngay dd/mm/yyyy -> yyyy-mm-dd de de so sanh
// Vi du: "01/10/2025" -> "2025-10-01"
string normdate(const string& d) {
    if (d.size() < 8) return d; // neu khong dung dinh dang thi tra ve nguyen ban
    string dd = d.substr(0, 2);
    string mm = d.substr(3, 2);
    string yy = d.substr(6);
    return yy + "-" + mm + "-" + dd;
}

// Doc lua chon so tu ban phim, xu ly truong hop nguoi dung nhap chu
int read_choice(const char* prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) return -1; // EOF hoac loi luong vao

        // Cat khoang trang dau/cuoi
        size_t i = 0;
        while (i < s.size() && isspace(static_cast<unsigned char>(s[i]))) ++i;
        size_t j = s.size();
        while (j > i && isspace(static_cast<unsigned char>(s[j - 1]))) --j;
        string t = s.substr(i, j - i);

        if (t.empty()) {
            cout << "[!] Vui long nhap so.\n";
            continue;
        }

        char* endptr = nullptr;
        long v = strtol(t.c_str(), &endptr, 10);
        // endptr tro vao cuoi chuoi -> chuyen doi thanh cong
        if (endptr != t.c_str() && *endptr == '\0') {
            return static_cast<int>(v);
        }

        cout << "[!] Chi nhap so (0..9). Thu lai.\n";
    }
}

// Tam dung man hinh, cho nguoi dung nhan Enter de tiep tuc
void press_enter() {
    cin.clear();
    cout << "\nNhan Enter de tiep tuc...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
