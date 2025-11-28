#ifndef NHANVIEN_H
#define NHANVIEN_H

#include <string>

// Cac kieu du lieu va ham xu ly NHAN VIEN
// Su dung danh sach lien ket don

struct NhanVien {
    std::string sMaNV;
    std::string sHoTen;
    std::string sChucVu;
    std::string sEmail;
    std::string sSoDienThoai;
};

struct NodeNV {
    NhanVien info;
    NodeNV* next;
    NodeNV(const NhanVien& x);
};

struct ListNV {
    NodeNV* head;
    NodeNV* tail;
    ListNV();
};

void    NV_pushBack(ListNV& L, const NhanVien& nv);
NodeNV* NV_findById(ListNV& L, const std::string& id);
void    NV_sortByName(ListNV& L);
void    NV_print(ListNV& L);

#endif // NHANVIEN_H
