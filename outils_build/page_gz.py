# Script PlatformIO (extra_scripts = pre:) : compresse l'appli web en gzip avant chaque compilation.
# src/page_web.h (lisible, à modifier) -> src/page_web_gz.h (généré, envoyé compressé au navigateur).
# La page passe de ~46 Ko à ~16 Ko de flash : place gagnée sur le XIAO ESP32-C3, dont la flash est pleine.
import gzip
import os
import re

Import("env")  # noqa: F821  (fourni par PlatformIO)

src = os.path.join(env.subst("$PROJECT_DIR"), "src")  # noqa: F821
page = open(os.path.join(src, "page_web.h"), encoding="utf-8").read()
page = re.search(r'R"=====\((.*)\)====="', page, re.S).group(1)
# Version compilée : -DEDITION=n, sinon celle de config.h. Le bloc entre marqueurs « pro » n'existe que dans la version PRO.
drapeaux = env.subst("$BUILD_FLAGS") + " " + os.environ.get("PLATFORMIO_BUILD_FLAGS", "")  # noqa: F821
edition = int((re.findall(r"EDITION=(\d)", drapeaux) or re.findall(r"#define EDITION\s+(\d)", open(os.path.join(src, "config.h"), encoding="utf-8").read()))[-1])
if edition < 2:
    page = re.sub(r"<!--pro-->.*?<!--/pro-->\n?|/\*pro\*/.*?/\*/pro\*/\n?", "", page, flags=re.S)
page = re.sub(r"<!--/?pro-->|/\*/?pro\*/", "", page)
html = page.encode("utf-8")
for motif in (b">3DPrint My Idea</a>", b'href="https://makerworld.com/en/@3DPrintMyIDea"'):
    if motif not in html:   # même verrou que le static_assert de web.h (Required Notice, voir LICENSE)
        raise SystemExit("page_web.h : keep the 3DPrint My Idea credit as is / garder la mention 3DPrint My Idea")
gz = gzip.compress(html, 9, mtime=0)
lignes = ",\n".join(",".join(str(o) for o in gz[i:i + 40]) for i in range(0, len(gz), 40))
sortie = os.path.join(src, "page_web_gz.h")
texte = ("// Généré par outils_build/page_gz.py depuis page_web.h : ne pas modifier.\n#pragma once\n"
         f"static const uint8_t PAGE_WEB_GZ[{len(gz)}] PROGMEM = {{\n{lignes}}};\n")
if not os.path.exists(sortie) or open(sortie, encoding="utf-8").read() != texte:
    open(sortie, "w", encoding="utf-8", newline="\n").write(texte)
print(f"page web : {len(html)} -> {len(gz)} octets (gzip)")


if re.search(r"^\s*#define BANC", open(os.path.join(src, "main.cpp"), encoding="utf-8").read(), re.M):
    print("*** BANC ACTIF dans main.cpp : version d'essai, ne pas livrer ***")


# Taille réelle de l'image : le pourcentage de PlatformIO oublie jusqu'à 75 Ko, et une image trop grande ne démarre pas.
PLACE = 0x1E0000                                    # app0 / app1 de min_spiffs.csv
def verifier_taille(source, target, env):
    n = os.path.getsize(str(target[0]))
    print(f"image réelle : {n} octets, marge {(PLACE - n) // 1024} Ko")
    if n > PLACE:
        os.remove(str(target[0]))
        raise SystemExit(f"IMAGE TROP GRANDE de {(n - PLACE) // 1024 + 1} Ko : elle ne démarrerait pas")


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", verifier_taille)  # noqa: F821

# web.h (__wrap_esp_wifi_init) borne la mémoire prise par le WiFi ; ici plutôt que dans platformio.ini, dont chaque changement fait tout recompiler
env.Append(LINKFLAGS=["-Wl,--wrap=esp_wifi_init"])
