#include "sinhvien.h"
#include "utils.h"

#include <vector>
#include <algorithm>
#include <iomanip>      
#include <iostream> 

using namespace std;

// Khoi tao NodeSV
NodeSV::NodeSV(const SinhVien& x) {
    info = x;
    next = nullptr;
}

// Khoi tao danh sach sinh vien rong
ListSV::ListSV() {
    head = tail = nullptr;
}

// Chen sinh vien vao cuoi danh sach
void SV_pushBack(ListSV& L, const SinhVien& sv) {
    NodeSV* p = new NodeSV(sv);
    if (!L.head) {
        L.head = L.tail = p;
    } else {
        L.tail->next = p;
        L.tail = p;
    }
}

// Tim sinh vien theo MaSV
NodeSV* SV_findById(ListSV& L, const string& id) {
    for (NodeSV* p = L.head; p; p = p->next) {
        if (p->info.sMaSV == id) return p;
    }
    return nullptr;
}

// Dua danh sach lien ket -> vector con tro de sap xep
static void SV_toVector(ListSV& L, vector<NodeSV*>& a) {
    a.clear();
    for (NodeSV* p = L.head; p; p = p->next) {
        a.push_back(p);
    }
}

static bool cmpSVById(NodeSV* A, NodeSV* B) {
    return A->info.sMaSV < B->info.sMaSV;
}

static bool cmpSVByName(NodeSV* A, NodeSV* B) {
    string ka = lastNameKey(A->info.sHoTen);
    string kb = lastNameKey(B->info.sHoTen);
    if (ka != kb) return ka < kb;
    return A->info.sHoTen < B->info.sHoTen;
}

// Sap xep sinh vien theo MaSV
void SV_sortById(ListSV& L) {
    vector<NodeSV*> a;
    SV_toVector(L, a);
    sort(a.begin(), a.end(), cmpSVById);
    L.head = L.tail = nullptr;
    for (size_t i = 0; i < a.size(); ++i) {
        a[i]->next = nullptr;
        if (!L.head) {
            L.head = L.tail = a[i];
        } else {
            L.tail->next = a[i];
            L.tail = a[i];
        }
    }
}

// Sap xep sinh vien theo Ten
void SV_sortByName(ListSV& L) {
    vector<NodeSV*> a;
    SV_toVector(L, a);
    sort(a.begin(), a.end(), cmpSVByName);
    L.head = L.tail = nullptr;
    for (size_t i = 0; i < a.size(); ++i) {
        a[i]->next = nullptr;
        if (!L.head) {
            L.head = L.tail = a[i];
        } else {
            L.tail->next = a[i];
            L.tail = a[i];
        }
    }
}

// In danh sach sinh vien
void SV_print(ListSV& L) {
    cout << left << setw(12) << "MaSV"
         << setw(24) << "HoTen"
         << setw(12) << "NgaySinh"
         << setw(10) << "Lop"
         << setw(24) << "Email"
         << "SDT\n";
    cout << string(90, '-') << "\n";
    for (NodeSV* p = L.head; p; p = p->next) {
        cout << setw(12) << p->info.sMaSV
             << setw(24) << p->info.sHoTen
             << setw(12) << p->info.sNgaySinh
             << setw(10) << p->info.sLop
             << setw(24) << p->info.sEmail
             << p->info.sSoDienThoai << "\n";
    }
}
