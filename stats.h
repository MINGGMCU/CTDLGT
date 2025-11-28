#ifndef STATS_H
#define STATS_H

#include <string>
#include "sach.h"
#include "phieumuon.h"

// Cac ham thong ke lien quan den phieu muon va sach

// Dem so phieu muon trong danh sach
int PM_count(ListPM& L);

// Tong so luot sach duoc muon (tong iSoSachMuon cua tat ca phieu)
int PM_totalBooksBorrowed(ListPM& L);

// Tim phieu muon co so sach muon nhieu nhat
NodePM* PM_findMaxBooks(ListPM& L);

// Dem so phieu muon theo MaSV (thong ke theo dieu kien)
int PM_countByStudent(ListPM& L, const std::string& maSV);

// Hien thi menu thong ke tong hop (goi cac ham tren + thong ke sach)
void thong_ke_he_thong(ListPM& LPM, NodeBook* root);

#endif // STATS_H
