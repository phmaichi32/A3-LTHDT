#include "GiaoDichFactory.h"

using namespace std;

unique_ptr<GiaoDich> GiaoDichFactory::taoNap(Vi* vi, long long soTien) {
    return make_unique<Nap>(vi, soTien);
}

unique_ptr<GiaoDich> GiaoDichFactory::taoNapTuThe(Vi* vi, long long soTien, const string& maThe) {
    return make_unique<NapTuThe>(vi, soTien, maThe);
}

unique_ptr<GiaoDich> GiaoDichFactory::taoRut(Vi* vi, long long soTien) {
    return make_unique<Rut>(vi, soTien);
}

unique_ptr<GiaoDich> GiaoDichFactory::taoChuyen(Vi* viNguon, Vi* viDich, long long soTien, bool giaLapLoi) {
    return make_unique<Chuyen>(viNguon, viDich, soTien, giaLapLoi);
}
