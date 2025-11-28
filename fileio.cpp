#include "fileio.h"

#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

// Doc danh sach sinh vien tu file
// Dinh dang file (VD: sinhvien.txt)
// MaSV;HoTen;NgaySinh;Lop;Email;SDT
bool load_sinhvien_from_file(const string& filename, ListSV& L) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "[!] Khong mo duoc file " << filename << "\n";
        return false;
    }

    string line;
    // Bo qua dong header neu co dau ';'
    if (getline(fin, line)) {
        if (line.find(';') == string::npos) {
            fin.clear();
            fin.seekg(0);
        }
    }

    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        SinhVien sv;

        getline(ss, sv.sMaSV, ';');
        getline(ss, sv.sHoTen, ';');
        getline(ss, sv.sNgaySinh, ';');
        getline(ss, sv.sLop, ';');
        getline(ss, sv.sEmail, ';');
        getline(ss, sv.sSoDienThoai, ';');

        if (sv.sMaSV.empty()) continue;
        if (SV_findById(L, sv.sMaSV)) continue; // tranh trung
        SV_pushBack(L, sv);
    }

    cout << "=> Da doc danh sach sinh vien tu " << filename << "\n";
    return true;
}

// Doc danh sach nhan vien
// MaNV;HoTen;ChucVu;Email;SDT
bool load_nhanvien_from_file(const string& filename, ListNV& L) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "[!] Khong mo duoc file " << filename << "\n";
        return false;
    }

    string line;
    if (getline(fin, line)) {
        if (line.find(';') == string::npos) {
            fin.clear();
            fin.seekg(0);
        }
    }

    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        NhanVien nv;

        getline(ss, nv.sMaNV, ';');
        getline(ss, nv.sHoTen, ';');
        getline(ss, nv.sChucVu, ';');
        getline(ss, nv.sEmail, ';');
        getline(ss, nv.sSoDienThoai, ';');

        if (nv.sMaNV.empty()) continue;
        if (NV_findById(L, nv.sMaNV)) continue;
        NV_pushBack(L, nv);
    }

    cout << "=> Da doc danh sach nhan vien tu " << filename << "\n";
    return true;
}

// Doc danh muc sach
// MaSach;TenSach;TacGia;NhaXB;NamXB;GiaBia;Tong;DangMuon
bool load_sach_from_file(const string& filename, NodeBook*& root) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "[!] Khong mo duoc file " << filename << "\n";
        return false;
    }

    string line;
    if (getline(fin, line)) {
        if (line.find(';') == string::npos) {
            fin.clear();
            fin.seekg(0);
        }
    }

    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Sach b;
        string namxb, giabia, tong, dangmuon;

        getline(ss, b.sMaSach, ';');
        getline(ss, b.sTenSach, ';');
        getline(ss, b.sTacGia, ';');
        getline(ss, b.sNhaXB, ';');
        getline(ss, namxb, ';');
        getline(ss, giabia, ';');
        getline(ss, tong, ';');
        getline(ss, dangmuon, ';');

        if (b.sMaSach.empty()) continue;

        // Chuyen string sang so (stoi, stod)
        b.iNamXB   = namxb.empty()    ? 0 : stoi(namxb);
        b.fGiaBia  = giabia.empty()   ? 0 : stod(giabia);
        b.tong     = tong.empty()     ? 1 : stoi(tong);
        b.dangMuon = dangmuon.empty() ? 0 : stoi(dangmuon);

        if (b.tong < 1) b.tong = 1;
        if (b.dangMuon < 0) b.dangMuon = 0;
        if (b.dangMuon > b.tong) b.dangMuon = b.tong;

        root = BOOK_insert(root, b);
    }

    cout << "=> Da doc danh muc sach tu " << filename << "\n";
    return true;
}

// Doc danh sach phieu muon
// SoPhieu;NgayMuon;NgayHenTra;MaSV;MaNV;SoSach;TongTienUngTruoc;MaSach1;MaSach2;...
bool load_phieumuon_from_file(const string& filename, ListPM& LPM) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "[!] Khong mo duoc file " << filename << "\n";
        return false;
    }

    string line;

    auto is_number = [](const string& s) -> bool {
        if (s.empty()) return false;
        bool has_digit = false;
        for (char c : s) {
            if (c == '.' || c == ',') continue;
            if (c < '0' || c > '9') return false;
            has_digit = true;
        }
        return has_digit;
    };

    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);

                PhieuMuon pm;
        string soSachStr;
        string tienStr;   
        string token;

        getline(ss, pm.sSoPhieu, ';');
        getline(ss, pm.sNgayMuon, ';');
        getline(ss, pm.sNgayHenTra, ';');
        getline(ss, pm.sMaSV, ';');
        getline(ss, pm.sMaNV, ';');
        getline(ss, soSachStr, ';');   // SoSach
        getline(ss, tienStr, ';');     // TongTienXuLy


        if (pm.sSoPhieu.empty()) continue;

        int k = soSachStr.empty() ? 0 : stoi(soSachStr);
        if (k < 0)  k = 0;
        if (k > 10) k = 10;

       


        int cnt = 0;
        // Lay cac ma sach con lai
        while (getline(ss, token, ';')) {
            if (!token.empty()) {
                pm.dsSach[cnt++] = token;
                if (cnt >= k) break;
            }
        }

        // Neu con thieu ma sach thi doc tiep
        for (int i = cnt; i < k; ++i) {
            if (!getline(ss, pm.dsSach[cnt], ';')) break;
            if (pm.dsSach[cnt].empty()) continue;
            cnt++;
        }

        pm.iSoSachMuon = cnt;
        PM_pushBack(LPM, pm);
    }

    cout << "=> Da doc danh sach phieu muon tu " << filename << "\n";
    return true;
}

// Ghi danh sach phieu muon ra file
// Dinh dang: SoPhieu;NgayMuon;NgayHenTra;MaSV;MaNV;SoSach;TongTienXuly;MaSach1;MaSach2;...
bool save_phieumuon_to_file(const string& filename, ListPM& LPM) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "[!] Khong ghi duoc file " << filename << "\n";
        return false;
    }

    for (NodePM* p = LPM.head; p; p = p->next) {
        const PhieuMuon& pm = p->info;
        fout << pm.sSoPhieu    << ';'
             << pm.sNgayMuon   << ';'
             << pm.sNgayHenTra << ';'
             << pm.sMaSV       << ';'
             << pm.sMaNV       << ';'
             << pm.iSoSachMuon  << ';'
             << pm.fTongTienXuLy;    

        for (int i = 0; i < pm.iSoSachMuon; ++i) {
            fout << ';' << pm.dsSach[i];
        }
        fout << '\n';
    }

    cout << "=> Da ghi danh sach phieu muon ra " << filename << "\n";
    return true;
}

