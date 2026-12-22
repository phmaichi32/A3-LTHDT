#ifndef MENU_H
#define MENU_H

#include <string>

#include "HeThongVi.h"

void hienThiMenu(bool dangBatGiaLapLoi);
int chonViTuDanhSach(const HeThongVi& heThong, const std::string& loiMoi);

// Moi chuc nang tren menu la mot ham rieng biet
void xuLyTaoVi(HeThongVi& heThong);
void xuLyNapTien(HeThongVi& heThong);
void xuLyRutTien(HeThongVi& heThong);
void xuLyChuyenTien(HeThongVi& heThong);
void xuLyHoanTac(HeThongVi& heThong);
void xuLyXemLichSu(const HeThongVi& heThong);
void xuLySaoKe(const HeThongVi& heThong);
void xuLyDoiChieu(const HeThongVi& heThong);
void xuLyXemDanhSach(const HeThongVi& heThong);
void xuLySangNgayMoi(HeThongVi& heThong);
void xuLyBatTatGiaLapLoi(HeThongVi& heThong);

// Vong lap chinh cua chuong trinh
void chayChuongTrinh(HeThongVi& heThong);

#endif
