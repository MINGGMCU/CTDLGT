#include "nhanvien.h"
#include "utils.h"

#include <vector>
#include <algorithm>
#include <iomanip>      
#include <iostream>     

using namespace std;


NodeNV::NodeNV(const NhanVien& x) {
    info = x;
    next = nullptr;
}

ListNV::ListNV() {
    head = tail = nullptr;
}

void NV_pushBack(ListNV& L, const NhanVien& nv) {
    NodeNV* p = new NodeNV(nv);
    if (!L.head) {
        L.head = L.tail = p;
    } else {
        L.tail->next = p;
        L.tail = p;
    }
}

NodeNV* NV_findById(ListNV& L, const string& id) {
    for (NodeNV* p = L.head; p; p = p->next) {
        if (p->info.sMaNV == id) return p;
    }
    return nullptr;
}

static bool cmpNVByName(NodeNV* A, NodeNV* B) {
    string ka = lastNameKey(A->info.sHoTen);
    string kb = lastNameKey(B->info.sHoTen);
    if (ka != kb) return ka < kb;
    return A->info.sHoTen < B->info.sHoTen;
}

void NV_sortByName(ListNV& L) {
    vector<NodeNV*> a;
    for (NodeNV* p = L.head; p; p = p->next) a.push_back(p);
    sort(a.begin(), a.end(), cmpNVByName);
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

void NV_print(ListNV& L) {
    cout << left << setw(10) << "MaNV"
         << setw(24) << "HoTen"
         << setw(12) << "ChucVu"
         << setw(24) << "Email"
         << "SDT\n";
    cout << string(80, '-') << "\n";
    for (NodeNV* p = L.head; p; p = p->next) {
        cout << setw(10) << p->info.sMaNV
             << setw(24) << p->info.sHoTen
             << setw(12) << p->info.sChucVu
             << setw(24) << p->info.sEmail
             << p->info.sSoDienThoai << "\n";
    }
}
