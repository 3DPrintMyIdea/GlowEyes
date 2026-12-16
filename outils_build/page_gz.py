# Script PlatformIO (extra_scripts = pre:) : compresse l'appli web en gzip avant chaque compilation.
# src/page_web.h (lisible, à modifier) -> src/page_web_gz.h (généré, envoyé compressé au navigateur).
# La page passe de ~46 Ko à ~16 Ko de flash : place gagnée sur le XIAO ESP32-C3, dont la flash est pleine.
import gzip
import os
import re

Import("env")  # noqa: F821  (fourni par PlatformIO)

src = os.path.join(env.subst("$PROJECT_DIR"), "src")  # noqa: F821
page = open(os.path.join(src, "page_web.h"), encoding="utf-8").read()
html = re.search(r'R"=====\((.*)\)====="', page, re.S).group(1).encode("utf-8")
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
