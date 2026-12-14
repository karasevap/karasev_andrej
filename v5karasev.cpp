#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <iostream>

// Вариант 5, МС-21: 300 м и 300 км/ч -> 6000 м и 500 км/ч.
// Сетка 4 на 12, считаю и топливо, и время. Тяга — весь номинал.
// Cp = 0.526: графика ПД-14 в пачке нет, расход берётся пропорционально Cp.

const double G = 9.81;
const double pi = 3.141592653589793;
const double massa0 = 70000.0;
const double ploshad = 113.0;
const double cx0 = 0.0275;
const double kMax = 18.1;
const double aPolyar = 1.0 / (4.0 * kMax * kMax * cx0);
const double cy0 = 0.10;
const double cyNaGrad = 0.105;
const double cyPredel = 1.60;
const double alfaMin = -4.0 * pi / 180.0;
const double alfaMax = 14.0 * pi / 180.0;
const double dolyaTyagi = 1.00;
const double cp = 0.526;
const double phiP = 0.0;
const double hNach = 300.0;
const double hKon = 6000.0;
const double vNachKmh = 300.0;
const double vKonKmh = 500.0;
const int shagovV = 4;
const int shagovH = 12;
const double besk = 1.0e300;

// ГОСТ 4401-81, между узлами таблицы тяну прямую
class TablicaSA {
public:
  TablicaSA() {
    vysoty = {0, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000};
    plotnosti = {1.22500, 1.16727, 1.11166, 1.00655, 0.909254, 0.819347, 0.736429,
                 0.660111, 0.590018, 0.526783, 0.467063, 0.413510};
    zvuk = {340.294, 338.37, 336.435, 332.532, 328.584, 324.589, 320.545,
            316.452, 312.306, 308.105, 303.848, 299.532};
  }

  double plotnost(double h) const {
    return lenta(h, vysoty, plotnosti);
  }

  double skorostZvuka(double h) const {
    return lenta(h, vysoty, zvuk);
  }

private:
  double lenta(double h, const std::vector<double>& xs, const std::vector<double>& ys) const {
    if (xs.empty()) {
      return 0;
    }
    if (h <= xs[0]) {
      return ys[0];
    }
    if (h >= xs[xs.size() - 1]) {
      return ys[ys.size() - 1];
    }
    for (int i = 0; i + 1 < (int)xs.size(); i++) {
      if (h >= xs[i] && h <= xs[i + 1]) {
        double t = (h - xs[i]) / (xs[i + 1] - xs[i]);
        return ys[i] + t * (ys[i + 1] - ys[i]);
      }
    }
    return ys[ys.size() - 1];
  }

  std::vector<double> vysoty;
  std::vector<double> plotnosti;
  std::vector<double> zvuk;
};

// два ПД-14, вместо сетки — гладкая формула, потом доля тяги
class DvaPD14 {
public:
  double nominalKgs(double H, double M) const {
    double hkm = H / 1000.0;
    if (hkm < 0.0) {
      hkm = 0.0;
    }
    if (hkm > 10.0) {
      hkm = 10.0;
    }
    double A = 26400.0 - 3169.0 * hkm + 111.6 * hkm * hkm;
    double k = 0.80 * (1.0 - hkm / 10.0);
    return A * (1.0 - k * M);
  }

  double tyagaKgs(double H, double M) const {
    return dolyaTyagi * nominalKgs(H, M);
  }
};

// крейсерская поляра, Cy от альфы — прямая, потолок Cymax
class PolyaraKreiser {
public:
  explicit PolyaraKreiser(double s) : plosh(s) {}

  double podyomnaya(double alpha) const {
    return cy0 + cyNaGrad * (alpha * 180.0 / pi);
  }

  double lobovaya(double cy) const {
    return cx0 + aPolyar * cy * cy;
  }

  double plosh;
};

struct Balans {
  bool ok;
  double alpha;
  double fx;
  double fy;
  double cy;
  double cx;
  double tyaga;
  double mera;
};

struct Rebro {
  bool ok;
  double vremya;
  double toplivo;
  double put;
  double alpha;
  double teta;
  double cy;
  double cx;
  double tyaga;
};

struct TochkaPoleta {
  std::string rezhim;
  double vremya;
  double vysota;
  double skorost;
  double put;
  double toplivo;
  double alfa;
  double teta;
  double tyaga;
};

class Zhurnal {
public:
  void dobavit(const std::string& rezhim, double vremya, double vysota, double skorost,
               double put, double toplivo, double alfa, double teta, double tyaga) {
    TochkaPoleta t;
    t.rezhim = rezhim;
    t.vremya = vremya;
    t.vysota = vysota;
    t.skorost = skorost;
    t.put = put;
    t.toplivo = toplivo;
    t.alfa = alfa;
    t.teta = teta;
    t.tyaga = tyaga;
    tochki.push_back(t);
  }

  bool netZapisey() const {
    return tochki.empty();
  }

  double itogVremya() const {
    if (tochki.empty()) {
      return 0;
    }
    return tochki[tochki.size() - 1].vremya;
  }

  double itogToplivo() const {
    if (tochki.empty()) {
      return 0;
    }
    return tochki[tochki.size() - 1].toplivo;
  }

  double itogPut() const {
    if (tochki.empty()) {
      return 0;
    }
    return tochki[tochki.size() - 1].put;
  }

  bool vCsv(const std::string& imya) const {
    std::ofstream fout(imya);
    if (!fout.is_open()) {
      return false;
    }
    fout << std::setprecision(12);
    fout << "time_s,altitude_m,velocity_ms,velocity_kmh,distance_m,fuel_kg,alpha_deg,theta_deg,thrust_kgf,mode" << std::endl;
    for (int i = 0; i < (int)tochki.size(); i++) {
      fout << tochki[i].vremya << ","
           << tochki[i].vysota << ","
           << tochki[i].skorost << ","
           << tochki[i].skorost * 3.6 << ","
           << tochki[i].put << ","
           << tochki[i].toplivo << ","
           << tochki[i].alfa * 180.0 / pi << ","
           << tochki[i].teta * 180.0 / pi << ","
           << tochki[i].tyaga << ","
           << tochki[i].rezhim << std::endl;
    }
    return fout.good();
  }

  void vKonsol() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << std::left << std::setw(14) << "режим"
              << std::right << std::setw(12) << "H, м"
              << std::setw(12) << "V, км/ч"
              << std::setw(12) << "t, с"
              << std::setw(12) << "топл., кг"
              << std::setw(12) << "альфа"
              << std::setw(12) << "тета"
              << std::setw(12) << "тяга, кгс" << std::endl;
    for (int i = 0; i < (int)tochki.size(); i++) {
      std::cout << std::left << std::setw(14) << poRusski(tochki[i].rezhim)
                << std::right << std::setw(12) << tochki[i].vysota
                << std::setw(12) << tochki[i].skorost * 3.6
                << std::setw(12) << tochki[i].vremya
                << std::setw(12) << tochki[i].toplivo
                << std::setw(12) << tochki[i].alfa * 180.0 / pi
                << std::setw(12) << tochki[i].teta * 180.0 / pi
                << std::setw(12) << tochki[i].tyaga << std::endl;
    }
  }

private:
  static std::string poRusski(const std::string& kod) {
    if (kod == "start") {
      return "старт";
    }
    if (kod == "accel") {
      return "разгон";
    }
    if (kod == "climb") {
      return "набор";
    }
    if (kod == "climb-accel") {
      return "набор-разгон";
    }
    return kod;
  }

  std::vector<TochkaPoleta> tochki;
};

class Mc21 {
public:
  Mc21() : polyara(ploshad), massa(massa0) {}

  DvaPD14 dvig;
  PolyaraKreiser polyara;
  double massa;
};

// одна проба угла. вид: 0 горизонт, 1 набор, 2 набор с разгоном
Balans probaUgla(const Mc21& la, int vid, double alpha, double T, double N,
                 double plotn, double skor, double naklon, double tyaga) {
  Balans b;
  b.ok = false;
  b.mera = besk;
  b.alpha = alpha;
  b.fx = 0;
  b.fy = 0;
  b.cy = 0;
  b.cx = 0;
  b.tyaga = tyaga;

  double cy = la.polyara.podyomnaya(alpha);
  if (cy > cyPredel || cy < -cyPredel) {
    return b;
  }
  double cx = la.polyara.lobovaya(cy);
  double pod = 0.5 * plotn * skor * skor * la.polyara.plosh * cy;
  double lob = 0.5 * plotn * skor * skor * la.polyara.plosh * cx;
  double fx = T * std::cos(alpha + phiP) - lob;
  double fy = T * std::sin(alpha + phiP) + pod;
  double mera = 0;
  bool goden = false;
  if (vid == 0) {
    if (fx > 0.0) {
      mera = std::fabs(fy - N);
      goden = true;
    }
  } else if (vid == 1) {
    if (fx > 0.0 && fy > 0.0 && fx <= N) {
      mera = std::fabs(fx * fx + fy * fy - N * N) / (N * N);
      goden = true;
    }
  } else {
    double znamen = la.massa * (skor / naklon + G);
    double sn = fx / znamen;
    double cs = fy / N;
    if (sn > 0.0 && cs > 0.0 && sn < 1.0) {
      mera = std::fabs(sn * sn + cs * cs - 1.0);
      goden = true;
    }
  }
  if (!goden) {
    return b;
  }
  b.ok = true;
  b.mera = mera;
  b.alpha = alpha;
  b.fx = fx;
  b.fy = fy;
  b.cy = cy;
  b.cx = cx;
  b.tyaga = tyaga;
  return b;
}

Balans podborAlfy(const Mc21& la, const TablicaSA& vozduh, int vid,
                  double plotn, double skor, double vysota, double naklon) {
  Balans luch;
  luch.ok = false;
  luch.mera = besk;
  luch.alpha = 0;
  luch.fx = 0;
  luch.fy = 0;
  luch.cy = 0;
  luch.cx = 0;
  luch.tyaga = 0;

  double mah = skor / vozduh.skorostZvuka(vysota);
  double pkgf = la.dvig.tyagaKgs(vysota, mah);
  double T = pkgf * G;
  double N = la.massa * G;
  int nTochk = 401;

  for (int i = 0; i < nTochk; i++) {
    double alpha = alfaMin + (alfaMax - alfaMin) * i / (nTochk - 1);
    Balans tek = probaUgla(la, vid, alpha, T, N, plotn, skor, naklon, pkgf);
    if (tek.ok && tek.mera < luch.mera) {
      luch = tek;
    }
  }
  if (!luch.ok) {
    return luch;
  }

  double shag = (alfaMax - alfaMin) / (nTochk - 1);
  for (int prohod = 0; prohod < 12; prohod++) {
    shag = shag * 0.5;
    double zerna[3];
    zerna[0] = luch.alpha - shag;
    zerna[1] = luch.alpha;
    zerna[2] = luch.alpha + shag;
    Balans lokal;
    lokal.ok = false;
    lokal.mera = besk;
    for (int k = 0; k < 3; k++) {
      double alpha = zerna[k];
      if (alpha < alfaMin || alpha > alfaMax) {
        continue;
      }
      Balans tek = probaUgla(la, vid, alpha, T, N, plotn, skor, naklon, pkgf);
      if (tek.ok && tek.mera < lokal.mera) {
        lokal = tek;
      }
    }
    if (!lokal.ok) {
      break;
    }
    luch = lokal;
  }

  if (vid == 0 && luch.mera > 5000.0) {
    luch.ok = false;
  }
  if (vid == 1 && luch.mera > 0.01) {
    luch.ok = false;
  }
  if (vid == 2 && luch.mera > 0.01) {
    luch.ok = false;
  }
  return luch;
}

// время, топливо и путь одного ребра; масса взлётная, по пути не трогаю
Rebro cenaRebra(const Mc21& la, const TablicaSA& vozduh, int vid,
                double v1, double h1, double v2, double h2) {
  Rebro reb;
  reb.ok = false;
  double skor = 0;
  double vys = 0;
  double naklon = 1.0;
  if (vid == 0) {
    skor = 0.5 * (v1 + v2);
    vys = h1;
  } else if (vid == 1) {
    skor = v1;
    vys = 0.5 * (h1 + h2);
  } else {
    skor = 0.5 * (v1 + v2);
    vys = 0.5 * (h1 + h2);
    naklon = (h2 - h1) / (v2 - v1);
  }

  double plotn = vozduh.plotnost(vys);
  if (plotn <= 0.0 || skor <= 0.0 || vozduh.skorostZvuka(vys) <= 0.0) {
    return reb;
  }

  Balans bal = podborAlfy(la, vozduh, vid, plotn, skor, vys, naklon);
  if (!bal.ok) {
    return reb;
  }

  double m = la.massa;
  double N = m * G;
  if (vid == 0) {
    double uskor = bal.fx / m;
    if (uskor <= 1.0e-6) {
      return reb;
    }
    reb.vremya = (v2 - v1) / uskor;
    reb.put = (v2 * v2 - v1 * v1) / (2.0 * uskor);
    reb.teta = 0.0;
  } else if (vid == 1) {
    double sn = bal.fx / N;
    double cs = bal.fy / N;
    if (sn <= 1.0e-4 || sn >= 1.0) {
      return reb;
    }
    reb.teta = std::asin(sn);
    reb.vremya = (h2 - h1) / (skor * sn);
    reb.put = (h2 - h1) * cs / sn;
  } else {
    double znamen = m * (skor / naklon + G);
    double sn = bal.fx / znamen;
    double cs = bal.fy / N;
    if (sn <= 1.0e-4 || sn >= 1.0) {
      return reb;
    }
    reb.teta = std::asin(sn);
    reb.vremya = (naklon / sn) * std::log(v2 / v1);
    reb.put = (h2 - h1) * cs / sn;
  }

  if (reb.vremya <= 0.0 || reb.put < 0.0) {
    return reb;
  }

  reb.ok = true;
  reb.toplivo = cp * bal.tyaga * reb.vremya / 3600.0;
  reb.alpha = bal.alpha;
  reb.cy = bal.cy;
  reb.cx = bal.cx;
  reb.tyaga = bal.tyaga;
  return reb;
}

bool narisovat() {
  int kod = std::system("python plot_variant5.py");
  return kod == 0;
}

// обход сетки с конца: на узле оставляю продолжение с меньшей ценой
bool poiskNaSetke(const Mc21& la, const TablicaSA& vozduh, bool schitatToplivo,
                  double v0, double vk, Zhurnal& zhurnal, int& godnyh) {
  double dV = (vk - v0) / shagovV;
  double dH = (hKon - hNach) / shagovH;
  std::vector<std::vector<double>> cena(shagovV + 1, std::vector<double>(shagovH + 1, besk));
  std::vector<std::vector<int>> hod(shagovV + 1, std::vector<int>(shagovH + 1, -1));
  cena[shagovV][shagovH] = 0.0;
  godnyh = 0;

  for (int iv = shagovV; iv >= 0; iv--) {
    for (int jh = shagovH; jh >= 0; jh--) {
      if (iv == shagovV && jh == shagovH) {
        continue;
      }
      double vUz = v0 + iv * dV;
      double hUz = hNach + jh * dH;
      int vidy[3];
      int i2s[3];
      int j2s[3];
      int nVar = 0;
      if (iv + 1 <= shagovV) {
        vidy[nVar] = 0;
        i2s[nVar] = iv + 1;
        j2s[nVar] = jh;
        nVar++;
      }
      if (jh + 1 <= shagovH) {
        vidy[nVar] = 1;
        i2s[nVar] = iv;
        j2s[nVar] = jh + 1;
        nVar++;
      }
      if (iv + 1 <= shagovV && jh + 1 <= shagovH) {
        vidy[nVar] = 2;
        i2s[nVar] = iv + 1;
        j2s[nVar] = jh + 1;
        nVar++;
      }
      for (int q = 0; q < nVar; q++) {
        double vNov = v0 + i2s[q] * dV;
        double hNov = hNach + j2s[q] * dH;
        Rebro reb = cenaRebra(la, vozduh, vidy[q], vUz, hUz, vNov, hNov);
        if (!reb.ok) {
          continue;
        }
        godnyh++;
        double plata = reb.vremya;
        if (schitatToplivo) {
          plata = reb.toplivo;
        }
        if (cena[i2s[q]][j2s[q]] >= besk / 2.0) {
          continue;
        }
        double dalshe = plata + cena[i2s[q]][j2s[q]];
        if (dalshe < cena[iv][jh]) {
          cena[iv][jh] = dalshe;
          hod[iv][jh] = vidy[q];
        }
      }
    }
  }

  if (cena[0][0] >= besk / 2.0) {
    return false;
  }

  zhurnal.dobavit("start", 0.0, hNach, v0, 0.0, 0.0, 0.0, 0.0, 0.0);
  int iv = 0;
  int jh = 0;
  double t = 0.0;
  double toplivo = 0.0;
  double put = 0.0;
  int storozh = 0;
  while (!(iv == shagovV && jh == shagovH)) {
    storozh++;
    if (storozh > shagovV + shagovH + 2 || hod[iv][jh] < 0) {
      return false;
    }
    int vid = hod[iv][jh];
    int i2 = iv;
    int j2 = jh;
    std::string rezhim = "accel";
    if (vid == 0) {
      i2 = iv + 1;
      rezhim = "accel";
    } else if (vid == 1) {
      j2 = jh + 1;
      rezhim = "climb";
    } else {
      i2 = iv + 1;
      j2 = jh + 1;
      rezhim = "climb-accel";
    }
    double vUz = v0 + iv * dV;
    double hUz = hNach + jh * dH;
    double vNov = v0 + i2 * dV;
    double hNov = hNach + j2 * dH;
    Rebro reb = cenaRebra(la, vozduh, vid, vUz, hUz, vNov, hNov);
    if (!reb.ok) {
      return false;
    }
    t = t + reb.vremya;
    toplivo = toplivo + reb.toplivo;
    put = put + reb.put;
    zhurnal.dobavit(rezhim, t, hNov, vNov, put, toplivo, reb.alpha, reb.teta, reb.tyaga);
    iv = i2;
    jh = j2;
  }

  double proverka = zhurnal.itogVremya();
  if (schitatToplivo) {
    proverka = zhurnal.itogToplivo();
  }
  if (std::fabs(proverka - cena[0][0]) > 1.0e-4) {
    return false;
  }
  return true;
}

int main() {
  double m = massa0;
  double s = ploshad;
  if (m <= 0 || s <= 0) {
    std::cout << "масса и площадь крыла должны быть больше нуля\n";
    return 1;
  }
  if (hNach <= 0 || hKon <= 0) {
    std::cout << "высота должна быть больше нуля\n";
    return 1;
  }
  if (vNachKmh <= 0 || vKonKmh <= 0) {
    std::cout << "скорость должна быть больше нуля\n";
    return 1;
  }
  if (hKon <= hNach || vKonKmh <= vNachKmh) {
    std::cout << "конечные высота и скорость должны быть больше начальных\n";
    return 1;
  }
  if (shagovV <= 0 || shagovH <= 0) {
    std::cout << "число шагов должно быть больше нуля\n";
    return 1;
  }
  if (cp < 0) {
    std::cout << "удельный расход не может быть отрицательным\n";
    return 1;
  }
  if (dolyaTyagi <= 0) {
    std::cout << "доля тяги должна быть больше нуля\n";
    return 1;
  }

  TablicaSA vozduh;
  if (vozduh.plotnost(hNach) <= 0 || vozduh.plotnost(hKon) <= 0 ||
      vozduh.skorostZvuka(hNach) <= 0 || vozduh.skorostZvuka(hKon) <= 0) {
    std::cout << "плотность и скорость звука получились неположительными\n";
    return 1;
  }

  Mc21 la;
  double v0 = vNachKmh / 3.6;
  double vk = vKonKmh / 3.6;
  Zhurnal poToplivu;
  Zhurnal poVremeni;
  int godnyhTopl = 0;
  int godnyhVr = 0;

  if (!poiskNaSetke(la, vozduh, true, v0, vk, poToplivu, godnyhTopl)) {
    std::cout << "траектории нет\n";
    return 1;
  }
  if (!poiskNaSetke(la, vozduh, false, v0, vk, poVremeni, godnyhVr)) {
    std::cout << "траектории нет\n";
    return 1;
  }

  std::cout << std::fixed << std::setprecision(2);
  std::cout << "вариант: 5\n";
  std::cout << "самолёт: МС-21\n";
  std::cout << "масса, кг: " << m << "\n";
  std::cout << "площадь крыла, м2: " << s << "\n";
  std::cout << "двигателей: 2\n";
  std::cout << "ограничение тяги, % номинала: " << dolyaTyagi * 100.0 << "\n";
  std::cout << "Cp, кг/(кгс*ч): " << std::setprecision(3) << cp << std::setprecision(2) << "\n";
  std::cout << "заметка: графика Cp для ПД-14 нет, топливо считается пропорционально Cp\n";
  std::cout << "начальная высота, м: " << hNach << "\n";
  std::cout << "начальная скорость, км/ч: " << vNachKmh << "\n";
  std::cout << "конечная высота, м: " << hKon << "\n";
  std::cout << "конечная скорость, км/ч: " << vKonKmh << "\n";
  std::cout << "шагов по скорости: " << shagovV << "\n";
  std::cout << "шагов по высоте: " << shagovH << "\n";
  std::cout << "плотность на старте, кг/м3: " << std::setprecision(6) << vozduh.plotnost(hNach)
            << std::setprecision(2) << "\n";
  std::cout << "\n";

  std::cout << "критерий: минимум топлива\n";
  poToplivu.vKonsol();
  std::cout << "время, с: " << poToplivu.itogVremya() << "\n";
  std::cout << "топливо, кг: " << poToplivu.itogToplivo() << "\n";
  std::cout << "дальность, м: " << poToplivu.itogPut() << "\n";
  std::cout << "допустимых рёбер: " << godnyhTopl << "\n";
  std::cout << "\n";

  std::cout << "критерий: минимум времени\n";
  poVremeni.vKonsol();
  std::cout << "время, с: " << poVremeni.itogVremya() << "\n";
  std::cout << "топливо, кг: " << poVremeni.itogToplivo() << "\n";
  std::cout << "дальность, м: " << poVremeni.itogPut() << "\n";
  std::cout << "допустимых рёбер: " << godnyhVr << "\n";

  if (!poToplivu.vCsv("variant5_min_fuel.csv")) {
    std::cout << "не пишется variant5_min_fuel.csv\n";
    return 1;
  }
  if (!poVremeni.vCsv("variant5_min_time.csv")) {
    std::cout << "не пишется variant5_min_time.csv\n";
    return 1;
  }
  if (!narisovat()) {
    std::cout << "скрипт графиков завершился с ошибкой\n";
    return 1;
  }
  return 0;
}
