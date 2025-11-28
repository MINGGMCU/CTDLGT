#include "sach.h"

#include <iostream>
#include <iomanip>

using namespace std;

Sach::Sach() {
    iNamXB   = 0;
    fGiaBia  = 0;
    tong     = 1;
    dangMuon = 0;
}

NodeBook::NodeBook(const Sach& x) {
    info  = x;
    left  = nullptr;
    right = nullptr;
}

// Chen sach vao BST theo MaSach
NodeBook* BOOK_insert(NodeBook* root, const Sach& s) {
    if (!root) return new NodeBook(s);
    if (s.sMaSach < root->info.sMaSach)
        root->left = BOOK_insert(root->left, s);
    else if (s.sMaSach > root->info.sMaSach)
        root->right = BOOK_insert(root->right, s);
    else {
        // Neu trung MaSach thi cong so ban
        root->info.tong += s.tong;
    }
    return root;
}

// Tim sach theo MaSach
NodeBook* BOOK_find(NodeBook* root, const string& id) {
    if (!root) return nullptr;
    if (id == root->info.sMaSach) return root;
    if (id < root->info.sMaSach) return BOOK_find(root->left, id);
    return BOOK_find(root->right, id);
}

// Duyet LNR va in danh sach sach
void BOOK_inorder(NodeBook* root) {
    if (!root) return;
    BOOK_inorder(root->left);
    const Sach& b = root->info;
    cout << left << setw(8)  << b.sMaSach
         << setw(28) << b.sTenSach
         << setw(16) << b.sTacGia
         << setw(10) << b.iNamXB
         << setw(8)  << (int)b.fGiaBia
         << "  Avail: " << (b.tong - b.dangMuon) << "/" << b.tong << "\n";
    BOOK_inorder(root->right);
}

// Kiem tra sach con kha dung
bool book_available(NodeBook* root, const string& ma) {
    NodeBook* n = BOOK_find(root, ma);
    if (!n) return false;
    return (n->info.tong - n->info.dangMuon) > 0;
}

// Ghi muon 1 quyen sach
bool book_borrow(NodeBook* root, const string& ma) {
    NodeBook* n = BOOK_find(root, ma);
    if (!n) return false;
    if (n->info.tong - n->info.dangMuon <= 0) return false;
    n->info.dangMuon++;
    return true;
}

// Tra sach
void book_return(NodeBook* root, const string& ma) {
    NodeBook* n = BOOK_find(root, ma);
    if (n && n->info.dangMuon > 0) {
        n->info.dangMuon--;
    }
}
