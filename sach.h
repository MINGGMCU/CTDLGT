#ifndef SACH_H
#define SACH_H

#include <string>

// Cac kieu du lieu va ham xu ly SACH
// Su dung cay nhi phan tim kiem (BST)

struct Sach {
    std::string sMaSach;
    std::string sTenSach;
    std::string sTacGia;
    std::string sNhaXB;
    int         iNamXB;
    double      fGiaBia;
    int         tong;      // tong so ban
    int         dangMuon;  // so ban dang duoc muon

    Sach();
};

struct NodeBook {
    Sach      info;
    NodeBook* left;
    NodeBook* right;
    NodeBook(const Sach& x);
};

// Chen sach vao cay theo MaSach
NodeBook* BOOK_insert(NodeBook* root, const Sach& s);

// Tim sach theo MaSach
NodeBook* BOOK_find(NodeBook* root, const std::string& id);

// Duyet LNR va in danh sach sach
void BOOK_inorder(NodeBook* root);

// Kiem tra sach con kha dung de muon
bool book_available(NodeBook* root, const std::string& ma);

// Ghi muon 1 quyen sach (tang dangMuon neu con kha dung)
bool book_borrow(NodeBook* root, const std::string& ma);

// Tra 1 quyen sach (giam dangMuon neu > 0)
void book_return(NodeBook* root, const std::string& ma);

#endif // SACH_H
