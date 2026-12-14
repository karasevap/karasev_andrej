# вариант 5: серый фон как у ggplot, квадраты, одна серия пунктиром
import csv
import os
from matplotlib.patches import FancyArrowPatch, FancyBboxPatch

import matplotlib.pyplot as plt

PAPKA = os.path.dirname(os.path.abspath(__file__))

TEAL = "#0f766e"


def prochitat(imya):
  put = os.path.join(PAPKA, imya)
  with open(put, newline="", encoding="utf-8") as f:
    stroki = list(csv.DictReader(f))
  dannye = {}
  for klyuch in stroki[0]:
    try:
      dannye[klyuch] = [float(row[klyuch]) for row in stroki]
    except ValueError:
      dannye[klyuch] = [row[klyuch] for row in stroki]
  return dannye


def krivye(ax, ryady, vid):
  for dannye, podpis, cvet in ryady:
    if vid == "vh":
      ax.plot(dannye["velocity_kmh"], dannye["altitude_m"], "o-", color=cvet, label=podpis)
    elif vid == "alpha":
      ax.plot(dannye["time_s"], dannye["alpha_deg"], "o-", color=cvet, label=podpis)
    elif vid == "altitude":
      ax.plot([z / 1000.0 for z in dannye["distance_m"]], dannye["altitude_m"], "o-", color=cvet, label=podpis)
    else:
      ax.plot([z / 1000.0 for z in dannye["distance_m"]], dannye["fuel_kg"], "o-", color=cvet, label=podpis)
  if vid == "vh":
    ax.set_xlabel("скорость, км/ч")
    ax.set_ylabel("высота, м")
    ax.set_title("Траектория: скорость и высота")
  elif vid == "alpha":
    ax.set_xlabel("время, с")
    ax.set_ylabel("угол атаки, градусы")
    ax.set_title("Угол атаки по времени")
  elif vid == "altitude":
    ax.set_xlabel("дальность, км")
    ax.set_ylabel("высота, м")
    ax.set_title("Высота по дальности")
  else:
    ax.set_xlabel("дальность, км")
    ax.set_ylabel("топливо, кг")
    ax.set_title("Топливо по дальности")
  ax.grid(True)
  ax.legend()


def odin_risunok(ryady, vid, fail):
  fig, ax = plt.subplots(figsize=(7, 5))
  krivye(ax, ryady, vid)
  fig.tight_layout()
  vyhod = os.path.join(PAPKA, fail)
  fig.savefig(vyhod, dpi=150, bbox_inches="tight")
  plt.close(fig)
  print("рисунок:", vyhod)


def shema():
  nadpisi = [
    "Исходные данные варианта 5",
    "Сетка по V и H",
    "Элементарный участок:\nразгон, подъём или подъём-разгон",
    "Балансировка угла атаки,\nвремя и расход топлива участка",
    "Уравнение Беллмана\nот конечной точки к начальной",
    "Восстановление траектории",
    "Таблица и графики\nдля обоих критериев",
  ]
  fig, ax = plt.subplots(figsize=(8, 11))
  ax.set_xlim(0, 10)
  ax.set_ylim(0, len(nadpisi) + 1)
  ax.axis("off")
  ax.set_facecolor("#f4f1ea")
  ax.set_title("Порядок расчёта, вариант 5", fontsize=14, color="#134e4a")
  for i, tekst in enumerate(nadpisi):
    y = len(nadpisi) - i
    ramka = FancyBboxPatch(
      (1.2, y - 0.38), 7.6, 0.76,
      boxstyle="round,pad=0.02,rounding_size=0.08",
      linewidth=1.3, edgecolor=TEAL, facecolor="#dff3ef",
    )
    ax.add_patch(ramka)
    ax.text(5, y, tekst, ha="center", va="center", fontsize=11, color="#134e4a")
    if i + 1 < len(nadpisi):
      ax.add_patch(FancyArrowPatch(
        (5, y - 0.38), (5, y - 0.62),
        arrowstyle="-|>", mutation_scale=14, color=TEAL, linewidth=1.3,
      ))
  fig.tight_layout()
  vyhod = os.path.join(PAPKA, "variant5_flowchart.png")
  fig.savefig(vyhod, dpi=150)
  plt.close(fig)
  print("схема:", vyhod)


def tablitsa_html(dannye):
  rezhimy = dannye["mode"]
  ryady = []
  shapka = ("режим", "H, м", "V, км/ч", "t, с",
            "топливо, кг", "α, град", "Θ, град", "дальность, м")
  ryady.append("<tr>" + "".join("<th>%s</th>" % h for h in shapka) + "</tr>")
  imena = {
    "start": "старт",
    "accel": "разгон",
    "climb": "подъём",
    "climb-accel": "подъём-разгон",
  }
  for i in range(len(rezhimy)):
    yacheiki = [
      imena.get(rezhimy[i], rezhimy[i]),
      "%.2f" % dannye["altitude_m"][i],
      "%.2f" % dannye["velocity_kmh"][i],
      "%.2f" % dannye["time_s"][i],
      "%.2f" % dannye["fuel_kg"][i],
      "%.2f" % dannye["alpha_deg"][i],
      "%.2f" % dannye["theta_deg"][i],
      "%.2f" % dannye["distance_m"][i],
    ]
    ryady.append("<tr>" + "".join("<td>%s</td>" % c for c in yacheiki) + "</tr>")
  return "<table>\n" + "\n".join(ryady) + "\n</table>"


def otchet(toplivo, vremya):
  src = os.path.join(PAPKA, "variant5_report_src.html")
  if not os.path.isfile(src):
    return
  syroe = open(src, "rb").read()
  try:
    tekst = syroe.decode("utf-8-sig")
  except UnicodeDecodeError:
    tekst = syroe.decode("cp1251")
  listing = open(os.path.join(PAPKA, "variant5.cpp"), "r", encoding="utf-8", errors="replace").read()
  listing = listing.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")
  tekst = tekst.replace("__TABLE_FUEL__", tablitsa_html(toplivo))
  tekst = tekst.replace("__TABLE_TIME__", tablitsa_html(vremya))
  tekst = tekst.replace("__LISTING__", listing)
  vyhod = os.path.join(PAPKA, "variant5_report.html")
  open(vyhod, "w", encoding="utf-8").write(tekst)
  print("отчёт:", vyhod)


def sobrat():
  plt.style.use("default")
  plt.rcParams["font.size"] = 11

  toplivo = prochitat("variant5_min_fuel.csv")
  vremya = prochitat("variant5_min_time.csv")
  ryady = (
    (toplivo, "минимум топлива", "#14532d"),
    (vremya, "минимум времени", "#e85a9b"),
  )
  # на общем листе порядок другой: угол атаки | скорость-высота / топливо | высота
  na_liste = ("alpha", "vh", "fuel", "altitude")
  vidy = (
    ("vh", "variant5_vh.png"),
    ("alpha", "variant5_alpha.png"),
    ("altitude", "variant5_altitude.png"),
    ("fuel", "variant5_fuel.png"),
  )

  fig, osi = plt.subplots(2, 2, figsize=(11, 8))
  for ax, vid in zip(osi.flat, na_liste):
    krivye(ax, ryady, vid)
  fig.suptitle("МС-21, вариант 5")
  fig.tight_layout()
  vyhod = os.path.join(PAPKA, "variant5_plots.png")
  fig.savefig(vyhod, dpi=150)
  plt.close(fig)
  print("сводка:", vyhod)

  for vid, fail in vidy:
    odin_risunok(ryady, vid, fail)

  shema()
  otchet(toplivo, vremya)


if __name__ == "__main__":
  sobrat()
