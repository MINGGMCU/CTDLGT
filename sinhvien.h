#ifndef SINHVIEN_H
#define SINHVIEN_H

#include <string>

// Cac kieu du lieu va ham xu ly SINH VIEN
// Su dung danh sach lien ket don

struct SinhVien {
    std::string sMaSV;
    std::string sHoTen;
    std::string sNgaySinh;
    std::string sLop;
    std::string sEmail;
    std::string sSoDienThoai;
};

struct NodeSV {
    SinhVien info;
    NodeSV* next;
    NodeSV(const SinhVien& x);
};

struct ListSV {
    NodeSV* head;
    NodeSV* tail;
    ListSV();
};

// Chen sinh vien o cuoi danh sach
void SV_pushBack(ListSV& L, const SinhVien& sv);

// Tim sinh vien theo MaSV
NodeSV* SV_findById(ListSV& L, const std::string& id);

// Sap xep danh sach sinh vien theo MaSV
void SV_sortById(ListSV& L);

// Sap xep danh sach sinh vien theo Ten (lay tu phan ten cuoi)
void SV_sortByName(ListSV& L);

// In danh sach sinh vien
void SV_print(ListSV& L);

#endif // SINHVIEN_H
