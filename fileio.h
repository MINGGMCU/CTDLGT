#ifndef FILEIO_H
#define FILEIO_H

#include <string>
#include "sinhvien.h"
#include "nhanvien.h"
#include "sach.h"
#include "phieumuon.h"

// Cac ham doc du lieu tu file text vao cac cau truc du lieu

bool load_sinhvien_from_file(const std::string& filename, ListSV& L);
bool load_nhanvien_from_file(const std::string& filename, ListNV& L);
bool load_sach_from_file(const std::string& filename, NodeBook*& root);
bool load_phieumuon_from_file(const std::string& filename, ListPM& LPM);

bool save_phieumuon_to_file(const std::string& filename, ListPM& LPM);

#endif // FILEIO_H
