#ifndef UTILS_H
#define UTILS_H

#include <string>

// Cac ham tien ich dung chung trong toan project

// Tach ho ten -> lay phan ten (de sap xep theo ten)
std::string lastNameKey(const std::string& s);

// Chuyen ngay dd/mm/yyyy -> yyyy-mm-dd de so sanh dang chuoi
std::string normdate(const std::string& d);

// Doc lua chon so tu ban phim (0,1,2,...) tranh loi nhap chu
// prompt: chuoi thong bao truoc khi nhap (VD: "Chon: ")
int read_choice(const char* prompt = "Chon: ");

// Tam dung man hinh, cho nguoi dung bam Enter de tiep tuc
void press_enter();

#endif // UTILS_H
