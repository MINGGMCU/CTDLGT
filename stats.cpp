#include "stats.h"

#include <iostream>
#include "utils.h"   // read_choice, press_enter

using namespace std;

/* =========================================================
   CAC HAM THONG KE TREN DANH SACH PHIEU MUON
   ========================================================= */

// Dem so phieu muon trong danh sach
int PM_count(ListPM& L) {
    int cnt = 0;
    for (NodePM* p = L.head; p; p = p->next)
        ++cnt;
    return cnt;
}

// Tong so luot sach duoc muon (tong iSoSachMuon cua tat ca phieu)
int PM_totalBooksBorrowed(ListPM& L) {
    int sum = 0;
    for (NodePM* p = L.head; p; p = p->next)
        sum += p->info.iSoSachMuon;
    return sum;
}

// Tim phieu muon co so sach muon nhieu nhat
NodePM* PM_findMaxBooks(ListPM& L) {
    NodePM* best = nullptr;
    for (NodePM* p = L.head; p; p = p->next) {
        if (!best || p->info.iSoSachMuon > best->info.iSoSachMuon)
            best = p;
    }
    return best;
}

// Dem so phieu muon theo MaSV (thong ke theo dieu kien)
int PM_countByStudent(ListPM& L, const string& maSV) {
    int cnt = 0;
    for (NodePM* p = L.head; p; p = p->next) {
        if (p->info.sMaSV == maSV)
            ++cnt;
    }
    return cnt;
}

/* =========================================================
   CAC HAM HO TRO THONG KE TREN CAY SACH (BST)
   - De y: chi dung ben trong file nay, nen de static
   ========================================================= */

// Tinh tong so ban sach va tong so sach dang duoc muon
static void BOOK_sumCopies(NodeBook* root, int& tongBan, int& dangMuon) {
    if (!root) return;
    BOOK_sumCopies(root->left, tongBan, dangMuon);
    tongBan  += root->info.tong;
    dangMuon += root->info.dangMuon;
    BOOK_sumCopies(root->right, tongBan, dangMuon);
}

// Tim sach co gia cao nhat / thap nhat
static void BOOK_findMaxMinPrice(NodeBook* root,
                                 NodeBook*& maxNode,
                                 NodeBook*& minNode) {
    if (!root) return;

    if (!maxNode || root->info.fGiaBia > maxNode->info.fGiaBia)
        maxNode = root;
    if (!minNode || root->info.fGiaBia < minNode->info.fGiaBia)
        minNode = root;

    BOOK_findMaxMinPrice(root->left, maxNode, minNode);
    BOOK_findMaxMinPrice(root->right, maxNode, minNode);
}

void thong_ke_he_thong(ListPM& LPM, NodeBook* root) {
    cout << "\n========== BAO CAO THONG KE HE THONG ==========\n";

    // 1) Tong so phieu muon
    int cntPhieu = PM_count(LPM);
    cout << "- Tong so phieu muon: " << cntPhieu << "\n";

    // 2) Tong so luot sach duoc muon
    int tongLuotSach = PM_totalBooksBorrowed(LPM);
    cout << "- Tong so luot sach duoc muon: " << tongLuotSach << "\n";

    // 3) Phieu muon nhieu sach nhat
    NodePM* best = PM_findMaxBooks(LPM);
    if (best) {
        cout << "\n-- Phieu muon nhieu sach nhat ("
             << best->info.iSoSachMuon << " sach) --\n";
        PM_printOne(best->info);
    } else {
        cout << "\n-- Chua co phieu muon trong he thong --\n";
    }

    // 4) Thong ke sach: tong so ban / dang muon / con lai
    int tongBan  = 0;
    int dangMuon = 0;
    BOOK_sumCopies(root, tongBan, dangMuon);   // ham static dinh nghia o tren trong stats.cpp
    int conLai = tongBan - dangMuon;
    if (conLai < 0) conLai = 0;

    cout << "\n-- Thong ke sach trong thu vien --\n";
    cout << "  Tong so ban sach      : " << tongBan  << "\n";
    cout << "  Tong so sach dang muon: " << dangMuon << "\n";
    cout << "  Tong so sach con lai  : " << conLai   << "\n";

    // 5) Sach gia cao nhat / thap nhat
    NodeBook* maxNode = nullptr;
    NodeBook* minNode = nullptr;
    BOOK_findMaxMinPrice(root, maxNode, minNode); // ham static dinh nghia o tren

    if (maxNode && minNode) {
        cout << "  Sach co gia cao nhat : "
             << maxNode->info.sMaSach << " - " << maxNode->info.sTenSach
             << " (" << static_cast<int>(maxNode->info.fGiaBia) << ")\n";

        cout << "  Sach co gia thap nhat: "
             << minNode->info.sMaSach << " - " << minNode->info.sTenSach
             << " (" << static_cast<int>(minNode->info.fGiaBia) << ")\n";
    } else {
        cout << "  (Chua co sach trong he thong)\n";
    }

    cout << "==============================================\n";
}


