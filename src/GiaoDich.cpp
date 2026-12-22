#include "GiaoDich.h"

#include <cctype>
#include <stdexcept>

#include "TienIch.h"

using namespace std;

// ===================== Lop truu tuong GiaoDich =====================

GiaoDich::GiaoDich(Vi* nguon, Vi* dich, long long tien)
    : maGiaoDich(0),
      viNguon(nguon),
      viDich(dich),
      soTien(tien),
      thoiGian(layThoiGianHienTai()),
      daHoanTac(false) {}

long long GiaoDich::bienDongTongHeThong() const {
    return 0;
}

void GiaoDich::datMaGiaoDich(int ma) {
    maGiaoDich = ma;
}

int GiaoDich::getMaGiaoDich() const {
    return maGiaoDich;
}

long long GiaoDich::getSoTien() const {
    return soTien;
}

const string& GiaoDich::getThoiGian() const {
    return thoiGian;
}

bool GiaoDich::laDaHoanTac() const {
    return daHoanTac;
}

void GiaoDich::danhDauDaHoanTac() {
    daHoanTac = true;
}

bool GiaoDich::coLienQuanDenVi(const string& maVi) const {
    bool oNguon = (viNguon != nullptr && viNguon->getMaVi() == maVi);
    bool oDich = (viDich != nullptr && viDich->getMaVi() == maVi);
    return oNguon || oDich;
}

ostream& operator<<(ostream& out, const GiaoDich& gd) {
    out << "#" << gd.maGiaoDich
        << " [" << gd.thoiGian << "] "
        << gd.tenLoai() << ": " << gd.moTa()
        << " | Trang thai: " << (gd.daHoanTac ? "DA HOAN TAC" : "THANH CONG");
    return out;
}

// ===================== Nap =====================

Nap::Nap(Vi* vi, long long tien)
    : GiaoDich(vi, nullptr, tien) {}

void Nap::thucHien() {
    if (viNguon == nullptr) {
        throw LoiNghiepVu("VI_KHONG_TON_TAI", "Vi nap tien khong ton tai.");
    }
    viNguon->congTien(soTien);
}

void Nap::hoanTac() {
    if (viNguon == nullptr) {
        throw LoiNghiepVu("VI_KHONG_TON_TAI", "Vi nap tien khong ton tai.");
    }
    viNguon->truTienKhongHanMuc(soTien);
}

string Nap::tenLoai() const {
    return "Nap tien";
}

string Nap::moTa() const {
    return "Nap " + dinhDangTien(soTien) + " vao vi " + viNguon->getMaVi();
}

long long Nap::bienDongTongHeThong() const {
    return soTien;
}

// ===================== NapTuThe =====================

NapTuThe::NapTuThe(Vi* vi, long long tien, const string& maThe)
    : Nap(vi, tien), maTheGiaLap(maThe) {}

bool NapTuThe::kiemTraMaTheHopLe() const {
    // Dung dinh dang: TEST-XXXX (tong 9 ky tu, 4 ky tu cuoi la chu so)
    if (maTheGiaLap.size() != 9) {
        return false;
    }
    if (maTheGiaLap.substr(0, 5) != "TEST-") {
        return false;
    }
    for (int i = 5; i < 9; ++i) {
        if (!isdigit(static_cast<unsigned char>(maTheGiaLap[i]))) {
            return false;
        }
    }
    return true;
}

void NapTuThe::thucHien() {
    if (!kiemTraMaTheHopLe()) {
        throw LoiNghiepVu(
            "MA_THE_KHONG_HOP_LE",
            "Chi chap nhan ma the gia lap dang TEST-XXXX (vd: TEST-1234). Khong dung so the that!"
        );
    }
    // Goi lai logic nap tien cua lop cha Nap
    Nap::thucHien();
}

string NapTuThe::tenLoai() const {
    return "Nap tu the gia lap";
}

string NapTuThe::moTa() const {
    return "Nap " + dinhDangTien(soTien) + " tu the " + maTheGiaLap +
           " vao vi " + viNguon->getMaVi();
}

// ===================== Rut =====================

Rut::Rut(Vi* vi, long long tien)
    : GiaoDich(vi, nullptr, tien) {}

void Rut::thucHien() {
    if (viNguon == nullptr) {
        throw LoiNghiepVu("VI_KHONG_TON_TAI", "Vi rut tien khong ton tai.");
    }
    viNguon->truTienCoKiemTra(soTien);
}

void Rut::hoanTac() {
    if (viNguon == nullptr) {
        throw LoiNghiepVu("VI_KHONG_TON_TAI", "Vi rut tien khong ton tai.");
    }
    viNguon->hoanLaiTienDaTru(soTien);
}

string Rut::tenLoai() const {
    return "Rut tien";
}

string Rut::moTa() const {
    return "Rut " + dinhDangTien(soTien) + " tu vi " + viNguon->getMaVi();
}

long long Rut::bienDongTongHeThong() const {
    return -soTien;
}

// ===================== Chuyen =====================

Chuyen::Chuyen(Vi* nguon, Vi* dich, long long tien, bool giaLapLoi)
    : GiaoDich(nguon, dich, tien), giaLapLoiGiuaChung(giaLapLoi) {}

void Chuyen::thucHien() {
    if (viNguon == nullptr || viDich == nullptr) {
        throw LoiNghiepVu("VI_KHONG_TON_TAI", "Vi nguon hoac vi dich khong ton tai.");
    }
    if (*viNguon == *viDich) {
        throw LoiNghiepVu("TRUNG_VI", "Khong the chuyen tien cho chinh minh.");
    }

    // Buoc 1: Tru tien vi nguon (kiem tra so tien > 0, du so du, trong han muc ngay)
    viNguon->truTienCoKiemTra(soTien);

    // Buoc 2: Cong tien vi dich. Neu co loi giua chung -> KHOI PHUC lai vi nguon!
    try {
        if (giaLapLoiGiuaChung) {
            throw runtime_error("Loi ket noi gia lap sau khi da tru tien vi nguon");
        }
        viDich->congTien(soTien);
    } catch (const exception& e) {
        viNguon->hoanLaiTienDaTru(soTien);
        throw LoiNghiepVu(
            "CHUYEN_THAT_BAI",
            string(e.what()) + " -> Da khoi phuc so du va han muc cho vi nguon " + viNguon->getMaVi() + "."
        );
    }
}

void Chuyen::hoanTac() {
    if (viNguon == nullptr || viDich == nullptr) {
        throw LoiNghiepVu("VI_KHONG_TON_TAI", "Vi nguon hoac vi dich khong ton tai.");
    }

    // Buoc 1: Thu hoi tien tu vi dich truoc
    viDich->truTienKhongHanMuc(soTien);

    // Buoc 2: Tra lai tien (va han muc) cho vi nguon. Neu loi -> tra lai vi dich!
    try {
        viNguon->hoanLaiTienDaTru(soTien);
    } catch (const exception& e) {
        viDich->congTien(soTien);
        throw LoiNghiepVu(
            "HOAN_TAC_THAT_BAI",
            string(e.what()) + " -> Da khoi phuc so du cho vi dich " + viDich->getMaVi() + "."
        );
    }
}

string Chuyen::tenLoai() const {
    return "Chuyen tien";
}

string Chuyen::moTa() const {
    return "Chuyen " + dinhDangTien(soTien) + " tu vi " + viNguon->getMaVi() +
           " sang vi " + viDich->getMaVi();
}
