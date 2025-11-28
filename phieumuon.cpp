#include "phieumuon.h"
#include "utils.h"   // read_choice, normdate
#include "fileio.h"

#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>

using namespace std;

/* ========== Queue ========== */

NodeQ::NodeQ(const WaitReq& x) {
    info = x;
    next = nullptr;
}

Queue::Queue() {
    front = back = nullptr;
}

bool Q_empty(Queue& q) {
    return q.front == nullptr;
}

void Q_push(Queue& q, const WaitReq& r) {
    NodeQ* p = new NodeQ(r);
    if (!q.front) {
        q.front = q.back = p;
    } else {
        q.back->next = p;
        q.back = p;
    }
}

bool Q_pop(Queue& q, WaitReq& out) {
    if (Q_empty(q)) return false;
    NodeQ* p = q.front;
    out = p->info;
    q.front = p->next;
    if (!q.front) q.back = nullptr;
    delete p;
    return true;
}

/* ========== Phieu muon + danh sach kep ========== */

PhieuMuon::PhieuMuon() {
    iSoSachMuon = 0;
    fTongTienXuLy  = 0.0; 

}

NodePM::NodePM(const PhieuMuon& x) {
    info = x;
    prev = next = nullptr;
}

ListPM::ListPM() {
    head = tail = nullptr;
}

void PM_pushBack(ListPM& L, const PhieuMuon& pm) {
    NodePM* p = new NodePM(pm);
    if (!L.head) {
        L.head = L.tail = p;
    } else {
        p->prev = L.tail;
        L.tail->next = p;
        L.tail = p;
    }
}

NodePM* PM_findById(ListPM& L, const string& id) {
    for (NodePM* p = L.head; p; p = p->next) {
        if (p->info.sSoPhieu == id) return p;
    }
    return nullptr;
}

bool PM_removeById(ListPM& L, const string& id, PhieuMuon& removed) {
    NodePM* p = PM_findById(L, id);
    if (!p) return false;
    removed = p->info;
    if (p->prev) p->prev->next = p->next;
    else         L.head = p->next;
    if (p->next) p->next->prev = p->prev;
    else         L.tail = p->prev;
    delete p;
    return true;
}

/* ========== Stack Undo ========== */

void UNDO_push(StackUndo& S, const PhieuMuon& pm) {
    S.st.push_back(pm);
}

bool UNDO_pop(StackUndo& S, PhieuMuon& out) {
    if (S.st.empty()) return false;
    out = S.st.back();
    S.st.pop_back();
    return true;
}

/* ========== Sap xep phieu ========== */

static bool cmpPMBySo(NodePM* A, NodePM* B) {
    return A->info.sSoPhieu < B->info.sSoPhieu;
}

static bool cmpPMByNgay(NodePM* A, NodePM* B) {
    return normdate(A->info.sNgayMuon) < normdate(B->info.sNgayMuon);
}

void PM_sortBySoPhieu(ListPM& L) {
    vector<NodePM*> a;
    for (NodePM* p = L.head; p; p = p->next) a.push_back(p);
    sort(a.begin(), a.end(), cmpPMBySo);
    L.head = L.tail = nullptr;
    for (size_t i = 0; i < a.size(); ++i) {
        a[i]->prev = a[i]->next = nullptr;
        if (!L.head) {
            L.head = L.tail = a[i];
        } else {
            L.tail->next = a[i];
            a[i]->prev = L.tail;
            L.tail = a[i];
        }
    }
}

void PM_sortByNgayMuon(ListPM& L) {
    vector<NodePM*> a;
    for (NodePM* p = L.head; p; p = p->next) a.push_back(p);
    sort(a.begin(), a.end(), cmpPMByNgay);
    L.head = L.tail = nullptr;
    for (size_t i = 0; i < a.size(); ++i) {
        a[i]->prev = a[i]->next = nullptr;
        if (!L.head) {
            L.head = L.tail = a[i];
        } else {
            L.tail->next = a[i];
            a[i]->prev = L.tail;
            L.tail = a[i];
        }
    }
}

/* ========== In phieu ========== */

void PM_printOne(const PhieuMuon& pm) {
    cout << "So phieu: " << pm.sSoPhieu
         << " | Ngay muon: " << pm.sNgayMuon
         << " | Hen tra: " << pm.sNgayHenTra << "\n";
    cout << "  MaSV: " << pm.sMaSV
         << " | MaNV lap: " << pm.sMaNV << "\n";
    cout << "  Sach muon (" << pm.iSoSachMuon << "): ";
    for (int i = 0; i < pm.iSoSachMuon; i++) {
        if (i) cout << ", ";
        cout << pm.dsSach[i];
    }
    cout << "\n";
    cout << "  Tong so tien xu ly: " << pm.fTongTienXuLy << " VND\n";
}

void PM_printAll(ListPM& L) {
    cout << "== DANH SACH PHIEU MUON ==\n";
    int cnt = 0;
    for (NodePM* p = L.head; p; p = p->next) {
        PM_printOne(p->info);
        cnt++;
    }
    if (!cnt) cout << "(trong)\n";
}

/* ========== Nghiep vu muon / tra ========== */

// Lap phieu muon
void lap_phieu(ListPM& LPM, ListSV& LSV, ListNV& LNV, NodeBook* root, Queue& waitQ) {
    PhieuMuon pm;

    cout << "Nhap SoPhieu (vd PM001): ";
    getline(cin, pm.sSoPhieu);
    if (pm.sSoPhieu.empty()) {
        cout << "=> Huy lap phieu.\n";
        return;
    }
    if (PM_findById(LPM, pm.sSoPhieu)) {
        cout << "[!] So phieu da ton tai.\n";
        return;
    }

    cout << "Ngay muon (dd/mm/yyyy): ";
    getline(cin, pm.sNgayMuon);
    cout << "Ngay hen tra (dd/mm/yyyy): ";
    getline(cin, pm.sNgayHenTra);

    cout << "MaSV: ";
    getline(cin, pm.sMaSV);
    if (!SV_findById(LSV, pm.sMaSV)) {
        cout << "[!] MaSV khong ton tai.\n";
        return;
    }

    cout << "MaNV lap phieu: ";
    getline(cin, pm.sMaNV);
    if (!NV_findById(LNV, pm.sMaNV)) {
        cout << "[!] MaNV khong ton tai.\n";
        return;
    }

    cout << "So sach muon (toi da 10): ";
    int k = 0;
    cin >> k;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (k < 1) {
        cout << "[!] So sach khong hop le.\n";
        return;
    }
    if (k > 10) k = 10;

    int accepted = 0;
    for (int i = 0; i < k; i++) {
        string ms;
        cout << "  MaSach[" << i + 1 << "]: ";
        getline(cin, ms);
        if (ms.empty()) {
            i--;
            continue;
        }
        NodeBook* nb = BOOK_find(root, ms);
        if (!nb) {
            cout << "   -> Khong co sach ma " << ms << ". Bo qua.\n";
            continue;
        }
        if (book_available(root, ms)) {
            if (book_borrow(root, ms)) {
                pm.dsSach[accepted++] = ms;
                cout << "   -> Da ghi muon.\n";
            }
        } else {
            WaitReq req;
            req.sMaSV = pm.sMaSV;
            req.sMaSach = ms;
            Q_push(waitQ, req);
            cout << "   -> Het sach. Da dua SV " << pm.sMaSV
                 << " vao Queue cho ma sach " << ms << ".\n";
        }
    }
    pm.iSoSachMuon = accepted;
    if (accepted <= 0) {
        cout << "[!] Khong co sach nao duoc muon, khong lap phieu.\n";
        return;
    }

    // ===== NHAP TONG SO TIEN XU LY =====
    cout << "Nhap tong so tien xu ly cho phieu nay: ";
    cin >> pm.fTongTienXuLy;
    if (!cin) {                         // nếu nhập sai kiểu (chữ, ký tự lạ)
        cin.clear();
        pm.fTongTienXuLy = 0;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    // ===================================

    PM_pushBack(LPM, pm);
    cout << "=> Lap phieu thanh cong. (" << accepted << " sach duoc muon)\n";
}

// Xoa phieu + day vao stack undo
bool xoa_phieu(ListPM& LPM, NodeBook* root, StackUndo& undo) {
    string id;
    cout << "Nhap SoPhieu can xoa: ";
    getline(cin, id);

    PhieuMuon removed;
    if (!PM_removeById(LPM, id, removed)) {
        cout << "[!] Khong tim thay so phieu.\n";
        return false;
    }

    // Tra sach ve thu vien
    for (int i = 0; i < removed.iSoSachMuon; i++) {
        book_return(root, removed.dsSach[i]);
    }

    UNDO_push(undo, removed);
    cout << "=> Da xoa phieu va day vao Stack Undo.\n";
    return true;
}

// Undo phieu vua xoa
bool undo_xoa(ListPM& LPM, NodeBook* root, Queue& waitQ, StackUndo& undo) {
    PhieuMuon pm;
    if (!UNDO_pop(undo, pm)) {
        cout << "[!] Stack rong.\n";
        return false;
    }

    int ok = 0;
    for (int i = 0; i < pm.iSoSachMuon; i++) {
        string ms = pm.dsSach[i];
        if (book_available(root, ms)) {
            if (book_borrow(root, ms)) ok++;
        } else {
            WaitReq req;
            req.sMaSV = pm.sMaSV;
            req.sMaSach = ms;
            Q_push(waitQ, req);
        }
    }
    PM_pushBack(LPM, pm);
    cout << "=> Khoi phuc phieu: " << pm.sSoPhieu
         << ". Sach muon lai duoc: " << ok << "/" << pm.iSoSachMuon << "\n";
    return true;
}


// Sua phieu muon
void sua_phieu(ListPM& LPM, NodeBook* root, Queue& waitQ) {
    // Nhap so phieu can sua
    string id;
    cout << "Nhap So Phieu can sua: ";
    getline(cin, id);

    // Tim phieu trong danh sach
    NodePM* p = PM_findById(LPM, id);
    if (!p) {
        cout << "[!] Khong tim thay so phieu.\n";
        return;
    }

    // Hien thi phieu truoc khi sua
    cout << "\n== PHIEU TRUOC KHI SUA ==\n";
    PM_printOne(p->info);

    cout << "\nBan muon sua gi?\n"
         << "1) Sua ngay hen tra\n"
         << "2) Sua danh sach sach muon\n";
    int c = read_choice("Chon: ");

    if (c == 1) {
        // ----- SUA NGAY HEN TRA -----
        cout << "Ngay hen tra moi (dd/mm/yyyy): ";
        getline(cin, p->info.sNgayHenTra);

        cout << "=> Da cap nhat ngay hen tra.\n";
        cout << "\n== PHIEU SAU KHI SUA ==\n";
        PM_printOne(p->info);
    }
    else if (c == 2) {
        // ----- SUA DANH SACH SACH -----

        // 1) Tra lai cac sach cu ve thu vien
        for (int i = 0; i < p->info.iSoSachMuon; ++i) {
            book_return(root, p->info.dsSach[i]);
        }

        // 2) Nhap lai so sach muon
        cout << "So sach muon moi (toi da 10): ";
        int k = 0;
        cin >> k;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (k < 0)  k = 0;
        if (k > 10) k = 10;

        int acc = 0; // so sach thuc su muon duoc

        for (int i = 0; i < k; ++i) {
            string ms;
            cout << "  MaSach[" << (i + 1) << "]: ";
            getline(cin, ms);

            if (ms.empty()) {
                cout << "   -> Bo qua (MaSach rong).\n";
                continue;
            }

            NodeBook* nb = BOOK_find(root, ms);
            if (!nb) {
                cout << "   -> Khong ton tai sach ma " << ms << ".\n";
                continue;
            }

            if (book_available(root, ms)) {
                if (book_borrow(root, ms)) {
                    p->info.dsSach[acc++] = ms;
                    cout << "   -> Da ghi muon sach " << ms << ".\n";
                }
            } else {
                // Het sach: dua sinh vien vao hang doi cho sach nay
                WaitReq req;
                req.sMaSV   = p->info.sMaSV;
                req.sMaSach = ms;
                Q_push(waitQ, req);
                cout << "   -> Het sach. Da dua SV " << p->info.sMaSV
                     << " vao Queue cho ma sach " << ms << ".\n";
            }
        }

        // Cap nhat lai so sach muon
        p->info.iSoSachMuon = acc;

        cout << "=> Da cap nhat danh sach sach muon.\n";
        cout << "\n== PHIEU SAU KHI SUA ==\n";
        PM_printOne(p->info);
    }
    else {
        cout << "[!] Lua chon khong hop le.\n";
    }
}


// Tim kiem phieu
void tim_kiem_phieu(ListPM& LPM) {
    cout << "1) Theo SoPhieu\n"
         << "2) Theo MaSV\n";
    int c = read_choice("Chon: ");

    if (c == 1) {
        string id;
        cout << "Nhap SoPhieu: ";
        getline(cin, id);
        NodePM* p = PM_findById(LPM, id);
        if (!p) cout << "Khong tim thay.\n";
        else PM_printOne(p->info);
    } else if (c == 2) {
        string msv;
        cout << "Nhap MaSV: ";
        getline(cin, msv);
        int cnt = 0;
        for (NodePM* p = LPM.head; p; p = p->next) {
            if (p->info.sMaSV == msv) {
                PM_printOne(p->info);
                cnt++;
            }
        }
        if (!cnt) cout << "Khong tim thay.\n";
    } else {
        cout << "[!] Khong hop le.\n";
    }
}

void tra_sach(NodeBook* root, Queue& waitQ) {
    string ms;
    cout << "Nhap Ma Sach tra: ";
    getline(cin, ms);

    NodeBook* nb = BOOK_find(root, ms);
    if (!nb) {
        cout << "[!] Khong ton tai sach.\n";
        return;
    }
    if (nb->info.dangMuon <= 0) {
        cout << "[!] Sach nay khong co ai dang muon.\n";
        return;
    }

    nb->info.dangMuon--;
    cout << "=> Da tra sach " << ms
         << ". Avail: " << (nb->info.tong - nb->info.dangMuon)
         << "/" << nb->info.tong << "\n";

    int served = 0;
    while (!Q_empty(waitQ)) {
        NodeQ* f = waitQ.front;
        if (!f) break;
        if (f->info.sMaSach != ms) break;
        if (nb->info.tong - nb->info.dangMuon <= 0) break;

        WaitReq r;
        Q_pop(waitQ, r);
        nb->info.dangMuon++;
        served++;
        cout << "   -> Da cap phat lai sach " << ms
             << " cho SV " << r.sMaSV << " (Queue).\n";
    }
    if (!served) {
        cout << "   (Khong co SV dang cho sach nay hoac khong du kha dung.)\n";
    }
}
void PM_listXuLyInRange(ListPM& L) {
    using std::numeric_limits;

    double x, y;
    cout << "Nhap khoang tien xu ly [x, y]:\n";
    cout << "  x = ";
    cin >> x;
    cout << "  y = ";
    cin >> y;

    if (!cin) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[!] Gia tri nhap khong hop le.\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (x > y) std::swap(x, y);  

    bool found = false;
    cout << "\n== CAC PHIEU CO TONG TIEN XU LY TRONG [" << x << ", " << y << "] ==\n";
    for (NodePM* p = L.head; p != nullptr; p = p->next) {
        double t = p->info.fTongTienXuLy;
        if (t >= x && t <= y) {
            PM_printOne(p->info);
            found = true;
        }
    }
    if (!found) {
        cout << "Khong co phieu nao nam trong khoang nay.\n";
    }
}

// Hoan doi thong tin phieu dau va phieu cuoi
void PM_swapFirstLast(ListPM& L) {
    if (!L.head || !L.head->next) {
        cout << "[!] Danh sach phieu muon khong du 2 phan tu de hoan doi.\n";
        return;
    }

    std::swap(L.head->info, L.tail->info);

    cout << "=> Da hoan doi thong tin phieu dau va phieu cuoi danh sach.\n";
}
