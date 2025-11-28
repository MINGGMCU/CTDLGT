#ifndef PHIEUMUON_H
#define PHIEUMUON_H

#include <string>
#include <vector>

#include "sinhvien.h"
#include "nhanvien.h"
#include "sach.h"

// Hang doi cho sinh vien doi sach
struct WaitReq {
    std::string sMaSV;
    std::string sMaSach;
};

struct NodeQ {
    WaitReq info;
    NodeQ*  next;
    NodeQ(const WaitReq& x);
};

struct Queue {
    NodeQ* front;
    NodeQ* back;
    Queue();
};

bool Q_empty(Queue& q);
void Q_push(Queue& q, const WaitReq& r);
bool Q_pop(Queue& q, WaitReq& out);

// Phieu muon + danh sach lien ket kep
struct PhieuMuon {
    std::string sSoPhieu;
    std::string sNgayMuon;
    std::string sNgayHenTra;
    std::string sMaSV;
    std::string sMaNV;
    std::string dsSach[10];
    int         iSoSachMuon;

    double      fTongTienXuLy;
    PhieuMuon();
};

struct NodePM {
    PhieuMuon info;
    NodePM*   prev;
    NodePM*   next;
    NodePM(const PhieuMuon& x);
};

struct ListPM {
    NodePM* head;
    NodePM* tail;
    ListPM();
};

// Stack undo de luu phieu bi xoa
struct StackUndo {
    std::vector<PhieuMuon> st;
};

void UNDO_push(StackUndo& S, const PhieuMuon& pm);
bool UNDO_pop(StackUndo& S, PhieuMuon& out);

// Cac ham xu ly danh sach phieu muon
void    PM_pushBack(ListPM& L, const PhieuMuon& pm);
NodePM* PM_findById(ListPM& L, const std::string& id);
bool    PM_removeById(ListPM& L, const std::string& id, PhieuMuon& removed);

void PM_sortBySoPhieu(ListPM& L);
void PM_sortByNgayMuon(ListPM& L);

void PM_printOne(const PhieuMuon& pm);
void PM_printAll(ListPM& L);

// Nghiep vu muon/tra phieu
void lap_phieu(ListPM& LPM, ListSV& LSV, ListNV& LNV, NodeBook* root, Queue& waitQ);
bool xoa_phieu(ListPM& LPM, NodeBook* root, StackUndo& undo);
bool undo_xoa(ListPM& LPM, NodeBook* root, Queue& waitQ, StackUndo& undo);
void sua_phieu(ListPM& LPM, NodeBook* root, Queue& waitQ);
void tim_kiem_phieu(ListPM& LPM);
void tra_sach(NodeBook* root, Queue& waitQ);

void PM_listXuLyInRange(ListPM& L);
void PM_swapFirstLast(ListPM& L);

#endif // PHIEUMUON_H
