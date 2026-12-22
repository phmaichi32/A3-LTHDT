#include "Vi.h"

#include "TienIch.h"

using namespace std;

// ===================== Lop co so truu tuong Vi =====================

Vi::Vi(const string& ma, const string& chu)
    : maVi(ma), tenChu(chu), soDu(0), daDungTrongNgay(0) {}

string Vi::moTaQuyenLoi() const {
    return "Su dung giao dich co ban";
}

const string& Vi::getMaVi() const {
    return maVi;
}

const string& Vi::getTenChu() const {
    return tenChu;
}

long long Vi::getSoDu() const {
    return soDu;
}

long long Vi::getDaDungTrongNgay() const {
    return daDungTrongNgay;
}

long long Vi::getHanMucConLai() const {
    long long conLai = hanMucNgay() - daDungTrongNgay;
    return (conLai > 0) ? conLai : 0;
}

void Vi::congTien(long long soTien) {
    if (soTien <= 0) {
        throw LoiNghiepVu("SO_TIEN_KHONG_HOP_LE", "So tien phai lon hon 0.");
    }
    // Kiem tra theo phep tru de tranh tran so long long
    if (soTien > soDuToiDa() - soDu) {
        throw LoiNghiepVu(
            "VUOT_SO_DU_TOI_DA",
            "Vi " + maVi + " (" + loaiVi() + ") vuot so du toi da " + dinhDangTien(soDuToiDa()) + "."
        );
    }
    soDu += soTien;
}

void Vi::truTienCoKiemTra(long long soTien) {
    if (soTien <= 0) {
        throw LoiNghiepVu("SO_TIEN_KHONG_HOP_LE", "So tien phai lon hon 0.");
    }
    if (soTien > soDu) {
        throw LoiNghiepVu(
            "KHONG_DU_SO_DU",
            "So du vi " + maVi + " khong du (hien co " + dinhDangTien(soDu) + ")."
        );
    }
    if (daDungTrongNgay > hanMucNgay() - soTien) {
        throw LoiNghiepVu(
            "VUOT_HAN_MUC_NGAY",
            "Vuot han muc ngay cua vi " + maVi + " (" + loaiVi() +
                ": han muc " + dinhDangTien(hanMucNgay()) +
                ", da dung " + dinhDangTien(daDungTrongNgay) + ")."
        );
    }
    soDu -= soTien;
    daDungTrongNgay += soTien;
}

void Vi::hoanLaiTienDaTru(long long soTien) {
    if (soTien <= 0) {
        throw LoiNghiepVu("SO_TIEN_KHONG_HOP_LE", "So tien hoan lai phai lon hon 0.");
    }
    if (soTien > soDuToiDa() - soDu) {
        throw LoiNghiepVu(
            "VUOT_SO_DU_TOI_DA",
            "Khong the hoan lai vao vi " + maVi + " vi vuot so du toi da."
        );
    }
    soDu += soTien;
    if (daDungTrongNgay >= soTien) {
        daDungTrongNgay -= soTien;
    } else {
        daDungTrongNgay = 0;
    }
}

void Vi::truTienKhongHanMuc(long long soTien) {
    if (soTien <= 0) {
        throw LoiNghiepVu("SO_TIEN_KHONG_HOP_LE", "So tien hoan tac phai lon hon 0.");
    }
    if (soTien > soDu) {
        throw LoiNghiepVu(
            "KHONG_DU_SO_DU_HOAN_TAC",
            "Vi " + maVi + " khong du so du de hoan tac (hien co " + dinhDangTien(soDu) + ")."
        );
    }
    soDu -= soTien;
}

void Vi::sangNgayMoi() {
    daDungTrongNgay = 0;
}

bool Vi::operator==(const Vi& khac) const {
    return maVi == khac.maVi;
}

ostream& operator<<(ostream& out, const Vi& vi) {
    out << "[" << vi.maVi << "] " << vi.tenChu
        << " | " << vi.loaiVi()
        << " | So du: " << dinhDangTien(vi.soDu)
        << " | Con han muc: " << dinhDangTien(vi.getHanMucConLai());
    return out;
}

// ===================== Muc 1: ViCaNhan =====================

ViCaNhan::ViCaNhan(const string& ma, const string& chu)
    : Vi(ma, chu) {}

long long ViCaNhan::hanMucNgay() const {
    return 20000000LL;  // 20 trieu VND/ngay
}

long long ViCaNhan::soDuToiDa() const {
    return 200000000LL;  // 200 trieu VND
}

string ViCaNhan::loaiVi() const {
    return "Vi ca nhan";
}

string ViCaNhan::moTaQuyenLoi() const {
    return "Chuyen/rut co ban, han muc 20.000.000 VND/ngay";
}

// ===================== Muc 2: ViDoanhNghiep =====================

ViDoanhNghiep::ViDoanhNghiep(const string& ma, const string& chu)
    : ViCaNhan(ma, chu) {}

long long ViDoanhNghiep::hanMucNgay() const {
    return 100000000LL;  // 100 trieu VND/ngay
}

long long ViDoanhNghiep::soDuToiDa() const {
    return 1000000000LL;  // 1 ty VND
}

string ViDoanhNghiep::loaiVi() const {
    return "Vi doanh nghiep";
}

string ViDoanhNghiep::moTaQuyenLoi() const {
    return "Mo rong tu vi ca nhan, han muc 100.000.000 VND/ngay";
}

// ===================== Muc 3: ViDoanhNghiepLon =====================

ViDoanhNghiepLon::ViDoanhNghiepLon(const string& ma, const string& chu)
    : ViDoanhNghiep(ma, chu) {}

long long ViDoanhNghiepLon::hanMucNgay() const {
    return 500000000LL;  // 500 trieu VND/ngay
}

long long ViDoanhNghiepLon::soDuToiDa() const {
    return 10000000000LL;  // 10 ty VND
}

string ViDoanhNghiepLon::loaiVi() const {
    return "Vi doanh nghiep lon";
}

string ViDoanhNghiepLon::moTaQuyenLoi() const {
    return "Mo rong tu vi doanh nghiep, han muc 500.000.000 VND/ngay";
}
