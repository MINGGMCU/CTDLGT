#include <iostream>
#include <iomanip> 

#include "utils.h"
#include "sinhvien.h"
#include "nhanvien.h"
#include "sach.h"
#include "phieumuon.h"
#include "fileio.h"
#include "stats.h"

using namespace std;

int main() {
    

    // Cac cau truc du lieu chinh
    ListSV   dssv;      // danh sach sinh vien (DSLK don)
    ListNV   dsnv;      // danh sach nhan vien (DSLK don)
    NodeBook* root = nullptr; // cay sach (BST)
    Queue    waitQ;     // hang doi cho sach
    ListPM   dspm;      // danh sach phieu muon (DSLK kep)
    StackUndo undo;     // stack undo phieu muon

    // Doc du lieu ban dau tu file
    load_sinhvien_from_file("sinhvien.txt", dssv);
    load_nhanvien_from_file("nhanvien.txt", dsnv);
    load_sach_from_file("sach.txt", root);
    load_phieumuon_from_file("phieumuon.txt", dspm);

    while (true) {
        cout << "\n================= MENU CHINH =================\n"
                "1. Quan ly SINH VIEN (them/tim/sap xep/hien thi)\n"
                "2. Quan ly NHAN VIEN (them/tim/sap xep/hien thi)\n"
                "3. Quan ly SACH (them/tim/hien thi LNR)\n"
                "4. Lap PHIEU MUON\n"
                "5. Xoa phieu & UNDO (khoi phuc phieu vua xoa)\n"
                "6. Sua phieu (ngay hen tra / danh sach sach)\n"
                "7. Tim kiem phieu (SoPhieu / MaSV)\n"
                "8. Sap xep danh sach phieu (SoPhieu / NgayMuon)\n"
                "9. Tra sach + cap phat cho hang doi\n"
                "10. Thong ke / Bao cao (tong hop)\n"
                "11. Liet ke phieu co tong tien xu ly trong khoang [x, y]\n"
                "12. Hoan doi thong tin phieu dau va phieu cuoi\n"
                "0. Thoat\n"
                "==============================================\n";

        int ch = read_choice("Chon: ");
        if (ch < 0 || ch == 0) break;

        switch (ch) {
        case 1: {
            // MENU CON SINH VIEN
            cout << "\n-- SINH VIEN --\n";
            cout << "1) Them  2) Tim theo MaSV  3) Sap xep theo Ten  "
                    "4) Sap xep theo MaSV  5) Hien thi\n";
            int c = read_choice("Chon: ");

            if (c == 1) {
                int n = read_choice("Nhap so sinh vien muon them: ");
                if (n <= 0) {
                    cout << "[!] So luong phai > 0.\n";
                } else {
                    for (int i = 0; i < n; ++i) {
                        cout << "\n-- Sinh vien thu " << (i + 1) << " --\n";
                        SinhVien sv;
                        cout << "MaSV: ";
                        getline(cin, sv.sMaSV);
                        if (SV_findById(dssv, sv.sMaSV)) {
                            cout << "[!] Trung MaSV, bo qua sinh vien nay.\n";
                            continue;
                        }
                        cout << "HoTen: ";
                        getline(cin, sv.sHoTen);
                        cout << "NgaySinh: ";
                        getline(cin, sv.sNgaySinh);
                        cout << "Lop: ";
                        getline(cin, sv.sLop);
                        cout << "Email: ";
                        getline(cin, sv.sEmail);
                        cout << "SDT: ";
                        getline(cin, sv.sSoDienThoai);
                        SV_pushBack(dssv, sv);
                        cout << "=> Da them.\n";
                    }
                }
            } else if (c == 2) {
                string id;
                cout << "Nhap MaSV: ";
                getline(cin, id);
                NodeSV* p = SV_findById(dssv, id);
                if (!p) cout << "Khong tim thay.\n";
                else
                    cout << "=> " << p->info.sMaSV << " - "
                         << p->info.sHoTen << " - "
                         << p->info.sLop << "\n";
            } else if (c == 3) {
                SV_sortByName(dssv);
                cout << "=> Da sap xep theo Ten. Danh sach sau sap xep:\n";
                SV_print(dssv);
            } else if (c == 4) {
                SV_sortById(dssv);
                cout << "=> Da sap xep theo MaSV. Danh sach sau sap xep:\n";
                SV_print(dssv);
            } else if (c == 5) {
                SV_print(dssv);
            } else {
                cout << "[!] Khong hop le.\n";
            }

            press_enter();
        } break;

        case 2: {
            // MENU CON NHAN VIEN
            cout << "\n-- NHAN VIEN --\n";
            cout << "1) Them  2) Tim theo MaNV  3) Sap xep theo Ten  4) Hien thi\n";
            int c = read_choice("Chon: ");

            if (c == 1) {
                int n = read_choice("Nhap so nhan vien muon them: ");
                if (n <= 0) {
                    cout << "[!] So luong phai > 0.\n";
                } else {
                    for (int i = 0; i < n; ++i) {
                        cout << "\n-- Nhan vien thu " << (i + 1) << " --\n";
                        NhanVien nv;
                        cout << "MaNV: ";
                        getline(cin, nv.sMaNV);
                        if (NV_findById(dsnv, nv.sMaNV)) {
                            cout << "[!] Trung MaNV, bo qua nhan vien nay.\n";
                            continue;
                        }
                        cout << "HoTen: ";
                        getline(cin, nv.sHoTen);
                        cout << "ChucVu: ";
                        getline(cin, nv.sChucVu);
                        cout << "Email: ";
                        getline(cin, nv.sEmail);
                        cout << "SDT: ";
                        getline(cin, nv.sSoDienThoai);
                        NV_pushBack(dsnv, nv);
                        cout << "=> Da them.\n";
                    }
                }
            } else if (c == 2) {
                string id;
                cout << "Nhap MaNV: ";
                getline(cin, id);
                NodeNV* p = NV_findById(dsnv, id);
                if (!p) cout << "Khong tim thay.\n";
                else
                    cout << "=> " << p->info.sMaNV << " - "
                         << p->info.sHoTen << " - "
                         << p->info.sChucVu << "\n";
            } else if (c == 3) {
                NV_sortByName(dsnv);
                cout << "=> Da sap xep theo Ten. Danh sach sau sap xep:\n";
                NV_print(dsnv);
            } else if (c == 4) {
                NV_print(dsnv);
            } else {
                cout << "[!] Khong hop le.\n";
            }

            press_enter();
        } break;

        case 3: {
            // MENU CON SACH
            cout << "\n-- SACH --\n";
            cout << "1) Them  2) Tim theo MaSach  3) Hien thi (LNR)\n";
            int c = read_choice("Chon: ");

            if (c == 1) {
                int n = read_choice("Nhap so sach muon them: ");
                if (n <= 0) {
                    cout << "[!] So luong phai > 0.\n";
                } else {
                    for (int i = 0; i < n; ++i) {
                        cout << "\n-- Sach thu " << (i + 1) << " --\n";
                        Sach s;
                        cout << "MaSach: ";
                        getline(cin, s.sMaSach);
                        NodeBook* existed = BOOK_find(root, s.sMaSach);
                        if (existed) {
                            cout << "[!] Trung MaSach, bo qua quyen sach nay.\n";
                            continue;
                        }
                        cout << "TenSach: ";
                        getline(cin, s.sTenSach);
                        cout << "TacGia: ";
                        getline(cin, s.sTacGia);
                        cout << "NhaXB: ";
                        getline(cin, s.sNhaXB);
                        s.iNamXB   = read_choice("NamXB: ");
                        s.fGiaBia  = read_choice("GiaBia: ");
                        s.tong     = read_choice("So ban (tong): ");
                        if (s.tong < 1) s.tong = 1;
                        s.dangMuon = 0;
                        root = BOOK_insert(root, s);
                        cout << "=> Da them/ghi nhan ton kho.\n";
                    }
                }
            } else if (c == 2) {
                string id;
                cout << "MaSach: ";
                getline(cin, id);
                NodeBook* n = BOOK_find(root, id);
                if (!n) cout << "Khong tim thay.\n";
                else {
                    const Sach& b = n->info;
                    cout << "=> " << b.sMaSach << " - " << b.sTenSach
                         << " | Avail " << (b.tong - b.dangMuon)
                         << "/" << b.tong << "\n";
                }
            } else if (c == 3) {
                cout << left << setw(8)  << "Ma"
                     << setw(28) << "TenSach"
                     << setw(16) << "TacGia"
                     << setw(10) << "NamXB"
                     << setw(8)  << "Gia"
                     << "  Tinh trang\n";
                cout << string(80, '-') << "\n";
                BOOK_inorder(root);
            } else {
                cout << "[!] Khong hop le.\n";
            }

            press_enter();
        } break;

        case 4:
            // Lap phieu muon
            lap_phieu(dspm, dssv, dsnv, root, waitQ);
            save_phieumuon_to_file("phieumuon.txt", dspm);
            press_enter();
            break;

        case 5: {
    // Xoa + UNDO
    cout << "1) Xoa phieu\n"
         << "2) UNDO xoa (khoi phuc)\n";
    int c = read_choice("Chon: ");

    if (c == 1) {
        if (xoa_phieu(dspm, root, undo)) {
            cout << "\n== DANH SACH PHIEU SAU KHI XOA ==\n";
            PM_printAll(dspm);
        }
    } else if (c == 2) {
        if (undo_xoa(dspm, root, waitQ, undo)) {
            cout << "\n== DANH SACH PHIEU SAU KHI UNDO ==\n";
            PM_printAll(dspm);
        }
    } else {
        cout << "[!] Khong hop le.\n";
    }

    press_enter();
} break;


        case 6:
            sua_phieu(dspm, root, waitQ);
            save_phieumuon_to_file("phieumuon.txt", dspm);
            press_enter();
            break;

        case 7:
            tim_kiem_phieu(dspm);
            press_enter();
            break;

        case 8: {
            cout << "1) Theo SoPhieu  2) Theo NgayMuon\n";
            int c = read_choice("Chon: ");
            if (c == 1) {
                PM_sortBySoPhieu(dspm);
                cout << "=> Da sap xep.\n";
            } else if (c == 2) {
                PM_sortByNgayMuon(dspm);
                cout << "=> Da sap xep.\n";
            } else {
                cout << "[!] Khong hop le.\n";
            }
            PM_printAll(dspm);
            press_enter();
        } break;

        case 9:
            tra_sach(root, waitQ);
            press_enter();
            break;

        case 10:
            thong_ke_he_thong(dspm, root);
            press_enter();
            break;
        case 11:
            PM_listXuLyInRange(dspm);
            press_enter();
            break;
        case 12:
            PM_swapFirstLast(dspm);
            save_phieumuon_to_file("phieumuon.txt", dspm);
            press_enter();
            break;


        default:
            cout << "[!] Khong hop le.\n";
            press_enter();
            break;
        }
    }

    cout << "Tam biet!\n";
    return 0;
}
