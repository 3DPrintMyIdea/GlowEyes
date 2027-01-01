# Guide de montage GlowEyes

*English version: [GUIDE.md](GUIDE.md)*

*GlowEyes est créé par **[3DPrint My Idea](https://3dprintmyidea.fr)**, atelier d'impression 3D dans les Vosges. Suivez et likez l'atelier sur [MakerWorld](https://makerworld.com/fr/@3DPrintMyIDea) pour voir arriver les prochaines créatures.*

Ce guide explique comment donner des yeux animés à une créature imprimée en 3D : deux écrans ronds, une petite carte ESP32, une batterie externe USB et, en option, un nez lumineux. Tout se règle ensuite depuis le téléphone, sans appli à installer.

<p>
<img src="renne_face.jpg" width="320" alt="Renne avec les yeux GlowEyes">
<img src="renne_profil.jpg" width="320" alt="Gros plan : œil animé et nez lumineux">
</p>

*Le renne de la photo est le modèle « Rentier 75cm NoAMS » d'O.HA 3D (MakerWorld). Avec l'accord de son auteur, ses pièces modifiées sont partagées en profil d'impression sur le modèle d'origine (voir [Et le renne ?](#et-le-renne-)).*

## 1. Le matériel

| Qté | Pièce | Remarques |
|---|---|---|
| 2 | Écran rond **GC9A01** 1,28" 240 x 240 | **Carte ronde Ø38** avec une languette de broches (voir le schéma ci-dessous). 7 broches (GND VCC SCL SDA RES DC CS) ou 8 avec BLK : la BLK permet en plus de régler la luminosité. |
| 1 | Carte **ESP32** | **ESP32-S3 Super Mini** (conseillée, la plus rapide) ou **Seeed XIAO ESP32-C3** (plus lente mais fluide, environ 25 images/s). XIAO ESP32-S3 et ESP32 classique (DevKit) marchent aussi. |
| 1 | **Batterie externe USB** (power bank) + câble USB court | Ou un chargeur USB sur secteur. Un câble à fiche **coudée** facilite le rangement. |
| ≈ 4 m | Fil souple silicone 26 à 28 AWG | Fils soudés : les connecteurs Dupont sont trop gros pour passer dans une tête. |
| | Gaine thermorétractable | Pour isoler chaque soudure. |
| option | LED **WS2812B** sur petite carte (≈ 10 mm) + résistance de **330 Ω** | Le nez lumineux. Ajouter une diode 1N4148 si le nez scintille (voir plus bas). |
| option | 2 paires de prises **MX 1.25** à 8 broches, avec fils pré-sertis | Une prise par œil, pour tout démonter sans fer à souder : voir la [version démontable](#version-démontable-avec-des-prises-mx-125). |

### Où acheter

Les pièces utilisées pour le renne des photos (Amazon France, liens sans affiliation) :

| Pièce | Lien | À vérifier si vous achetez ailleurs |
|---|---|---|
| Écrans (lot de 2) | [AYWHP GC9A01 1,28" lot de 2](https://www.amazon.fr/dp/B0HG15P8BZ) | Puce **GC9A01**, **240 x 240**, carte ronde Ø38. Pas les écrans ronds 0,71" ni les GC9A01 « bare » à nappe. |
| Carte ESP32 | [ESP32-S3 Super Mini (Ulegqin)](https://www.amazon.fr/dp/B0GY7SQGXV) | **ESP32-S3** (pas S2 ni C3) au format Super Mini, avec USB-C. Autre choix : [Seeed XIAO ESP32-C3](https://www.seeedstudio.com/Seeed-XIAO-ESP32C3-p-5431.html). |
| LED du nez | [BTF-LIGHTING WS2812B](https://www.amazon.fr/dp/B088K6C7TJ) | Une plaque de 100 LED **WS2812B** prédécoupée : une seule LED détachée suffit pour le nez (3 plots : 5V, GND, DIN). Une LED seule sur carte ronde Ø10 marche aussi. La plaque suffit pour des années. |
| Aimants (fixation des yeux) | [Aimants néodyme 6 x 3 mm](https://www.amazon.fr/dp/B00Z7ZBTLC) | Ø6 x 3 mm, N52. |
| Prises (option) | [Lot de 460 connecteurs MX 1.25 (Harissess)](https://amzn.eu/d/02daND4d) | Pas de **1,25 mm**, compatible **Molex PicoBlade**, boîtiers **8 broches** mâles et femelles, fils 28 AWG pré-sertis. Les prises JST GH ont le même pas mais **ne s'emboîtent pas** avec celles-ci. |
| Batterie externe | Action Re-Load 5 000 mAh (100 x 65 x 16 mm) | Pour la tête du renne : un modèle fin, **100 x 65 x 16 mm au maximum**. Sortie USB 5 V. |

Fil silicone, gaine thermo et résistance de 330 Ω : n'importe quel modèle fait l'affaire.

### Le bon écran

C'est la **forme de la carte** qui compte : la coupelle de l'œil est un logement rond de Ø39,2 mm. Seule la carte ronde Ø38 avec sa languette de broches y entre. Les cartes carrées à 4 trous, les cartes à oreilles et les écrans nus à nappe ne rentrent pas, même s'ils portent la même puce GC9A01.

Dans une création prévue pour elles, les cartes carrées à 4 trous marchent très bien : il suffit de choisir leur **Modèle d'écran** dans les Réglages de l'appli (1.11 et plus).

<img src="ecran_gc9a01.svg" width="100%" alt="Le bon écran : carte ronde Ø38 avec languette de broches. Ne rentrent pas : carte carrée à 4 trous, carte à oreilles, écran nu à nappe">

## 2. Le câblage

Les deux écrans sont branchés **en parallèle** sur les mêmes broches, sauf **CS** : une broche par œil.

| Écran | XIAO ESP32-C3 | ESP32-S3 Super Mini | XIAO ESP32-S3 | ESP32 DevKit |
|---|---|---|---|---|
| VCC | 3V3 | 3V3 | 3V3 | 3V3 |
| GND | GND | GND | GND | GND |
| SCL | D8 | 12 | D8 | 18 |
| SDA | D10 | 11 | D10 | 23 |
| DC | D3 | 4 | D3 | 16 |
| RST (RES) | D4 | 5 | D4 | 17 |
| BLK (si présente) | D5 | 6 | D5 | 4 |
| CS œil **gauche** | D6 | 10 | D1 | 5 |
| CS œil **droit** | D7 | 9 | D2 | 22 |

| Nez (WS2812B) | XIAO ESP32-C3 | ESP32-S3 Super Mini | XIAO ESP32-S3 | ESP32 DevKit |
|---|---|---|---|---|
| 5V | 5V | 5V | 5V | 5V (VIN) |
| GND | GND | GND | GND | GND |
| DIN, par la résistance de 330 Ω | D0 | 2 | D6 | 13 |

**ESP32-S3 Super Mini**

<img src="cablage_s3_supermini.svg" width="100%" alt="Schéma de câblage ESP32-S3 Super Mini">

**XIAO ESP32-C3**

<img src="cablage_xiao_c3.svg" width="100%" alt="Schéma de câblage XIAO ESP32-C3">

Pour la XIAO ESP32-S3 et l'ESP32 DevKit, suivez les tableaux ci-dessus.

À retenir :
- **VCC des écrans sur 3V3, jamais sur 5V.**
- **Gauche et droit sont ceux de la créature**, vus par elle-même (son œil gauche est à votre droite quand vous la regardez).
- **Soudez les fils directement sur les écrans** : coupez les broches à 3 mm, soudez, puis gainez. Les fils communs des deux yeux se rejoignent près de la carte (épissure + gaine), puis un seul fil par signal va à la carte.
- **Longueur** : jusqu'à 20 cm environ entre la carte et les écrans. Au-delà, l'image peut se brouiller.
- **Nez** : DIN est la pastille du côté de la flèche qui entre. Si le nez scintille ou prend de fausses couleurs, mettez une diode 1N4148 en série sur son fil 5V (anneau côté LED).

### Version démontable, avec des prises MX 1.25

Une petite prise sur chaque câble, près de la carte : chaque œil se débranche sans fer à souder. Pratique pour monter la tête, remplacer un écran ou corriger une inversion gauche / droite en échangeant simplement les deux prises.

<img src="prises_mx125.jpg" width="100%" alt="À gauche, une prise blanche par œil entre la carte et les écrans. À droite, un câble complet, de la carte à l'écran">

<img src="cablage_prises_mx125.svg" width="100%" alt="Schéma de câblage ESP32-S3 Super Mini avec une prise MX 1.25 à 8 broches par œil">

Le schéma est dessiné pour l'ESP32-S3 Super Mini. Pour une autre carte, gardez les mêmes prises et suivez les broches des tableaux ci-dessus.

1. **Prenez 8 fils par œil**, d'une couleur différente chacun, avec un contact mâle à un bout et un contact femelle à l'autre. Ceux du kit font 16 cm : coupez-les pour garder **5 cm côté carte** (contact femelle) et **11 cm côté écran** (contact mâle). Avec d'autres fils, ne dépassez pas 20 cm au total.
2. **Côté carte, soudez les moitiés femelles.** Les deux yeux partagent les mêmes broches, sauf CS : il y a donc 2 fils sur la plupart des broches. Torsadez-les ensemble avant de souder.
3. **Côté écran, soudez les moitiés mâles**, en suivant le nom écrit sur l'écran et non sa position : l'ordre des broches change selon le vendeur. Isolez chaque soudure.
4. **Passez les fils dans la tête avant de mettre la prise.** La prise à 8 broches fait 12 mm de large : elle ne passe pas dans un canal de Ø12. Les contacts seuls passent, clipsez-les ensuite dans leur boîtier.
5. **Gardez le même ordre dans les quatre boîtiers** : GND, VCC, SCL, SDA, RES, DC, CS, BLK. Une fois la prise fermée, chaque couleur doit retrouver la même en face. Avec un écran à 7 broches, la 8e voie reste vide.
6. **Repérez l'œil gauche et l'œil droit** avec une bague de gaine : les deux prises sont identiques.
7. **Contrôlez au multimètre avant de brancher l'USB** : aucun contact entre 3V3 et GND, ni entre 5V et GND, ni entre 5V et 3V3.

Débranchez toujours l'alimentation avant de brancher ou de débrancher un œil.

## 3. Installer le programme sur la carte

**Le plus simple : la [page d'installation en un clic](https://3dprintmyidea.fr/gloweyes/#installer).** Branchez la carte, choisissez son modèle, cliquez sur « Installer ». Uniquement sur PC ou Mac, avec Chrome ou Edge (pas depuis un téléphone). La page installe toujours la dernière version.

**À la main, avec le fichier `.bin`** (navigateur Chrome ou Edge) :
1. Téléchargez dans la [dernière version](../../../releases/latest) le fichier **`gloweyes-<carte>-complete.bin`** de votre carte : `xiao_c3`, `supermini`, `xiao_s3` ou `esp32`.
   **Prenez bien celui qui finit par `-complete`.** Le fichier `gloweyes-<carte>.bin` à côté ne contient que le programme, pour les mises à jour depuis l'appli : écrit à `0x0` sur une carte neuve, la carte ne démarre pas.
2. Ouvrez l'outil officiel d'Espressif : <https://espressif.github.io/esptool-js/>
3. Branchez la carte en USB (batterie débranchée) avec un câble qui transmet les données (beaucoup ne font que la charge), cliquez **Connect** et choisissez son port. Si rien n'apparaît, débranchez, maintenez le bouton **BOOT** de la carte et rebranchez.
4. Adresse **`0x0`**, choisissez le fichier, puis **Program**. Débranchez et rebranchez à la fin.

**Pour les bidouilleurs** : projet PlatformIO, `pio run -e xiao_c3 -t upload` (ou `supermini`, `xiao_s3`, `esp32`). Les broches se changent dans [`src/config.h`](../src/config.h).

Ensuite, les mises à jour se font **depuis l'appli**, sans câble.

## 4. Premier démarrage

Pendant 4 secondes, chaque écran affiche une **flèche verte** et une lettre, **G** (œil gauche) ou **D** (œil droit). Tant que l'appli n'a jamais été ouverte depuis un téléphone, les écrans affichent **G/L** et **D/R** (lettres françaises et anglaises ensemble) ; ensuite, seulement la lettre de la langue du téléphone.
- **La flèche doit pointer vers le haut de la tête.** Si elle pointe vers le bas, choisissez l'autre **Modèle d'écran** (carte ronde ou carrée) dans les Réglages de l'appli, à partir de la 1.11. Un appareil neuf choisit tout seul « carte carrée » si un fil BLK est branché : avec un écran rond à 8 broches, choisissez « carte ronde ». Si elle est couchée, tournez l'écran dans son logement (ou changez `ROTATION_G` / `ROTATION_D` dans config.h).
- **La lettre G (ou G/L) doit apparaître dans l'œil gauche de la créature.** Sinon, inversez les deux fils CS, ou échangez les deux écrans.
- Sur une créature aux yeux sur les côtés (renne), les deux regards partent ensemble **vers le museau**. S'ils partent vers l'arrière, échangez les deux écrans.
- **Lapin de Pâques géant** (1.20 et plus) : dans l'appli, ouvrez **Réglages**, **Créature et nom**, choisissez **Lapin** puis enregistrez. Les yeux regardent alors devant, avec ses paupières et ses couleurs. Une carte neuve démarre toujours en renne.

## 5. L'appli GlowEyes

Chaque appareil a son propre WiFi : un nom comme **GlowEyes-7F3A** et un mot de passe créé au hasard au premier démarrage.

1. Au premier démarrage, l'œil gauche affiche un **QR code** (écran **bleu**, « 1. Le WiFi ») : visez-le avec l'appareil photo du téléphone et acceptez la connexion. L'œil droit affiche le nom du WiFi et le mot de passe en clair.
2. Une coche **verte** confirme la connexion. Selon le téléphone, l'appli s'ouvre toute seule. Sinon, un **second QR code** (écran **orange**, « 2. L'appli ») apparaît juste après la connexion, à tout moment et quelle que soit la façon de rejoindre le WiFi : visez-le pour l'ouvrir, ou allez sur **http://192.168.4.1**.

<img src="ecrans_acces.svg" width="100%" alt="Ce que montrent les yeux : écran bleu pour le WiFi de la créature, écran vert une fois connecté, écran orange pour ouvrir l'appli, 6 chiffres pour se faire reconnaître sur le WiFi de la maison">

> **Ne publiez pas de photo de l'écran bleu** : son QR code contient le mot de passe WiFi de votre créature, même si l'œil droit n'est pas sur l'image. Attendez que les yeux s'animent, ou masquez le QR code.

Autour de chaque écran, un anneau se vide : c'est le temps restant avant le retour des yeux. Les yeux s'animent dès que l'appli est ouverte, ou au bout de 3 minutes si aucun téléphone ne se connecte. Tant qu'aucun téléphone ne s'est connecté, le QR code revient à chaque démarrage.

- **Revoir le QR code** : éteignez et rallumez 3 fois de suite (ou plus), en laissant allumé moins de 15 secondes à chaque fois. Avant la 1.19.9 : 3 fois exactement, moins de 5 secondes. Il reste affiché 2 minutes.
- **WiFi de la maison réglé** : à chaque démarrage, l'œil gauche affiche pendant 8 secondes un QR code qui ouvre l'appli, sans code à taper (1.11 et plus). Votre téléphone doit être sur le WiFi de la maison.
- **Sans écran branché** : le nom et le mot de passe s'affichent dans la console série (115200 bauds), par exemple celle de la page d'installation. Appuyez sur Entrée pour les réafficher.
- **Mise à jour depuis une version d'avant la 1.10** : si l'appareil a déjà été réglé, il garde son WiFi et le mot de passe **gloweyes**. Ce mot de passe est le même sur tous les anciens appareils : pour en avoir un à vous, réinstallez le fichier `-complete` (point suivant), puis refaites vos réglages.
- **Réinstaller le fichier `-complete`** efface les réglages : l'appareil crée alors un nouveau mot de passe.

L'appli a quatre onglets :
- **Yeux** : allumer ou éteindre, couleur de l'iris (8 teintes, couleur libre ou **arc-en-ciel**), style (réaliste, manga ou chibi), couleur des paupières pour l'accorder au filament autour de l'œil (1.11.1 et plus), caractère du regard (calme, normal, vif), luminosité, boutons Cligner et Clin d'œil.
- **Nez** : couleur, luminosité et effets (fixe, pulsation, clignote, scintille, arc-en-ciel).
- **Horaires** : jusqu'à 6 plages d'allumage automatique, avec les jours de la semaine. Vos changements s'enregistrent tout seuls.
- **Réglages** : nom de la créature et langue, WiFi de la maison et Home Assistant, modèle d'écran, batterie externe et mises à jour. Touchez une ligne pour l'ouvrir.

### L'appli sur le WiFi de la maison

Une fois le WiFi de la maison réglé, l'appli s'ouvre aussi sur **http://\<nom\>.local** (par exemple `http://gloweyes.local`, ou le nom donné à votre créature), sans changer de WiFi.

#### Pourquoi un code ?

GlowEyes est un petit ordinateur relié à votre WiFi. Avant la version 1.11, toute personne sur ce WiFi (un invité, un voisin qui connaît le mot de passe) pouvait ouvrir l'appli : changer les couleurs, mais aussi modifier les réglages du WiFi ou installer un autre programme dans la carte. Avant la 1.10, le mot de passe du WiFi de la créature était aussi le même sur tous les appareils.

Désormais, chaque appareil a son propre mot de passe, et il faut **être devant la créature** pour en prendre le contrôle : c'est elle qui montre le code. Une seule fois suffit, sans compte à créer, et la reconnaissance se fait sans passer par Internet.

#### Se faire reconnaître, une fois par téléphone ou ordinateur

1. Ouvrez l'appli : l'écran « Première visite » apparaît.
2. Touchez **Afficher le code** : un code à 6 chiffres s'affiche sur les deux yeux, 3 chiffres en haut et 3 en bas, pendant 90 secondes (l'anneau montre le temps restant). Pas besoin de débrancher quoi que ce soit.
3. Tapez-le. C'est fait, le code ne sera plus demandé sur cet appareil.

#### Bon à savoir

- Le code ne sert qu'une fois : chaque nouvel appareil en demande un autre.
- Le téléphone qui règle le WiFi de la maison est reconnu tout seul s'il ouvre l'appli dans les 10 minutes.
- **Vous ne voyez pas les yeux ?** Touchez « Utiliser le mot de passe » : c'est celui du WiFi de la créature, pas celui de votre box.
- **Sur le WiFi de la créature**, aucun code n'est demandé : son mot de passe suffit. C'est le chemin de secours si un écran est en panne.
- Le code est redemandé si vous effacez les données du navigateur, si vous changez de navigateur ou en navigation privée.
- L'appli a deux adresses : le nom en `.local` et l'adresse IP. Depuis la 1.11.1, un téléphone reconnu sur l'une l'est aussi sur l'autre : la page se recharge une fois toute seule, c'est normal.
- **Pour oublier tous les téléphones reconnus**, réinstallez le fichier `-complete` : les réglages sont effacés et un nouveau mot de passe est créé.
- **Home Assistant** passe par votre serveur MQTT, avec son propre mot de passe : aucun code n'est demandé de ce côté.
- **Les limites** : cette protection écarte les curieux, elle ne remplace pas un bon mot de passe sur votre box. L'appli n'est pas chiffrée sur le réseau local, comme beaucoup de petits objets connectés. N'ouvrez jamais la créature vers Internet dans les réglages de la box ; pour la piloter à distance, passez par Home Assistant.

### GlowEyes+, le pack en option (1.19 et plus)

La version gratuite fonctionne avec le réglage **Renne** et garde toutes ses fonctions. Le pack GlowEyes+ ajoute :
- plus de 20 regards spéciaux : animaux, magiques et Halloween ;
- 10 humeurs animées, seules ou en séquence ;
- le réglage **Autre créature** : angle, position et taille de chaque œil, forme des paupières, fond de l'œil.

**Essai gratuit** : onglet Réglages, **Option**, puis « Essayer 30 minutes ». Il sert une seule fois par appareil et demande le WiFi de la maison. À la fin, la version gratuite revient toute seule.

Le pack s'achète une fois, à vie pour l'appareil : [prix et contenu](https://3dprintmyidea.fr/gloweyes/licence/?l=fr). Il marche sur toutes les cartes, mais les animations sont nettement moins fluides sur l'ESP32-C3 : faites l'essai avant d'acheter.

**Vie privée** : l'essai et l'achat envoient à 3dprintmyidea.fr le numéro de l'appareil, tiré de sa puce. L'appli demande aussi si la carte peut indiquer chaque jour sa version, son modèle et sa créature. Sans votre accord, cette information n'est pas envoyée.

### L'appli sur l'écran d'accueil

Rien à installer depuis un magasin d'applications : l'appli s'ajoute à l'écran d'accueil avec son icône. Sur le WiFi de la maison, ouvrez d'abord **http://\<nom\>.local** : cette adresse ne change jamais.
- **iPhone, iPad** (Safari) : **Partager** (parfois derrière le bouton **···**), **Sur l'écran d'accueil**, puis **Ajouter**. Au premier lancement, l'icône peut redemander le code une fois.
- **Android** (Chrome) : menu **⋮**, **Ajouter à l'écran d'accueil**, puis **Créer un raccourci** si Chrome le propose.

Les mêmes étapes sont dans l'appli, onglet Réglages, **Sur l'écran d'accueil** (1.11.2 et plus).

### Les mises à jour

Onglet Réglages, **Mise à jour et dépannage** : l'appli cherche la dernière version et l'installe, et les yeux affichent l'avancement. Le WiFi de la maison est nécessaire. Vos réglages sont gardés.

**Un souci ? (1.19.9 et plus)** Dans la même rubrique, **Réparer** télécharge et réinstalle la dernière version en gardant tous les réglages. **Remettre à neuf** fait de même, puis efface tout : nom, couleurs, horaires, WiFi et Home Assistant. Une licence GlowEyes+ reste sur la carte. Le QR code du WiFi réapparaît ensuite sur les yeux.

**La créature redémarre toute seule ? (1.19.10 et plus)** La même rubrique affiche les **Derniers démarrages** : ce qui a relancé la carte et combien de temps elle avait tenu. Plusieurs « coupure de courant » rapprochées : essayez un autre câble, puis un autre chargeur (5 V, 2 A), et vérifiez les soudures du 5 V et du GND. **WiFi économe**, dans l'onglet Réglages, réduit aussi le courant demandé par la radio.

**Envoyer un diagnostic (1.19.11 et plus)** Toujours dans la même rubrique, l'appli prépare un relevé technique et l'affiche en entier. **Envoyer** le transmet à l'atelier et donne un code à communiquer ; **Copier** permet de le coller dans un message, sans internet. Il ne contient ni le nom ou le mot de passe du WiFi, ni adresse, ni identifiants Home Assistant, et il est effacé après 30 jours.

**Mise à jour automatique (1.12 et plus)** : par défaut, rien ne s'installe sans vous. Si vous préférez ne plus y penser, activez l'interrupteur dans **Mise à jour**. La créature installe alors les nouvelles versions deux jours après les avoir trouvées, à un moment calme : juste après un démarrage, la nuit entre 2 h et 5 h, ou yeux éteints. Si une nouvelle version ne démarre pas correctement, la carte revient toute seule à la précédente.

**Versions signées (1.12 et plus)** : chaque version publiée est signée par l'atelier, avec une clé gardée en dehors de GitHub. Avant une installation automatique, la carte vérifie cette signature et refuse tout programme qui ne la porte pas. Avec le bouton « Installer », la vérification est faite aussi et l'appli en affiche le résultat, mais elle ne bloque pas encore : c'est une période d'observation.

**Un fichier `.bin` envoyé à la main** doit lui aussi être signé, et prévu pour votre carte : sinon il est refusé et la version en place continue de tourner. L'appli contrôle le fichier dès que vous le choisissez : elle affiche sa version et sa signature, et rien n'est envoyé avant l'appui sur « Installer ». Les fichiers `gloweyes-<carte>.bin` de la 1.12 et des suivantes conviennent, pas ceux des versions plus anciennes.

**Vous préparez votre propre version ?** Elle s'installe par le port USB de la carte, comme une carte neuve, jamais par l'appli ni par le WiFi. Une personne connectée à votre réseau ne peut donc pas remplacer le programme à distance.

**Vie privée** : reliée au WiFi de la maison, la créature demande à GitHub, une fois par jour et à chaque démarrage, si une nouvelle version existe. GitHub compte ces lectures, ce qui donne une idée du nombre de créatures en service. Aucun identifiant, réglage ou nom n'est envoyé. Comme pour toute visite d'un site, GitHub voit votre adresse Internet ; l'atelier, lui, ne voit que des totaux.

**Si vous venez de la 1.10 ou d'une version plus ancienne :**
- Rien à refaire : nom, WiFi, mot de passe, couleurs, horaires et Home Assistant sont gardés.
- Après la mise à jour, **le premier téléphone qui ouvre l'appli dans les 10 minutes est reconnu tout seul**. Les autres passent une fois par le code affiché sur les yeux.
- Si la page restée ouverte indique « Hors ligne », rechargez-la.
- La coupure de courant pendant une mise à jour n'est pas grave : l'ancienne version reste en place, relancez simplement.

### Home Assistant

Réglez le serveur MQTT dans l'onglet Réglages. La créature apparaît toute seule : lumières Yeux et Nez, boutons Cligner et Clin d'œil, style, caractère, programmation et mise à jour du firmware. Depuis la 1.19.9 : bouton Redémarrer, lien vers l'appli, signal WiFi, adresse IP et dernier démarrage, et des options dans la langue de l'appli. Aucun code n'est demandé de ce côté.

**Pour les bidouilleurs, depuis la 1.11** : les commandes envoyées directement à l'adresse de la créature (scripts, `rest_command`) et l'appli affichée dans une carte « Page web » de Home Assistant sont refusées. Passez par les entités MQTT. L'envoi sans fil depuis PlatformIO demande le mot de passe de l'appareil : `upload_protocol = espota` et `upload_flags = --auth=<mot de passe>`.

### Un souci ?

- **Une image d'œil en miroir, brouillée ou aux mauvaises couleurs après un branchement** : depuis la 1.11, les écrans se remettent d'eux-mêmes en moins de 30 secondes. Si ça dure, c'est un fil, une prise ou l'écran : échangez les deux écrans pour voir si le défaut suit.
- **Les paupières se ferment de bas en haut** : choisissez l'autre **Modèle d'écran** dans les Réglages.
- **L'appli ne répond plus après avoir débranché et rebranché** : attendez une minute, la créature se reconnecte toute seule. Si vous avez plusieurs bornes WiFi du même nom, elle rejoint la plus proche.

## 6. Intégrer les yeux dans votre créature

Cotes du module écran le plus courant (à vérifier sur le vôtre) :
- carte ronde **Ø38**, zone d'affichage noire **Ø35** ;
- **45 mm** de long avec la languette, languette de **23 mm** de large ;
- **4 mm** d'épaisseur au bord, composants au centre du dos.

Ce qui marche bien sur le renne :
- **L'œil** : une ouverture de Ø33 environ devant l'écran, un logement Ø39,2 pour la carte ronde, une encoche pour la languette (l'écran ne peut pas tourner), puis une rondelle d'**adhésif moussé** de 1 mm collée sur le bord de l'écran et une entretoise qui plaque l'écran contre la paroi. Mettez **un point de colle** sur l'entretoise une fois en place, pour qu'elle ne bouge pas quand on manipule la tête. **Pas besoin de dôme** : l'écran nu derrière la paupière rend très bien.
- **Le démontage** : chaque coupelle d'œil tient par 2 aimants Ø6 x 3, avec 2 aimants en face. Aucune colle.
- **Les fils** : un canal de Ø12 par œil vers une cavité qui reçoit la carte et la batterie externe. Prévoyez la place de la fiche USB.
- **Une créature déjà imprimée** : avec un remplissage faible, une tête se creuse à l'outil rotatif et se perce au foret long. C'est plus simple de prévoir la cavité dans le fichier avant l'impression.

## 7. Autonomie

Environ 1 W au total : yeux, nez rouge et WiFi. Une batterie externe de 5 000 mAh tient donc **12 à 15 heures** environ (estimation), une 10 000 mAh deux fois plus. Pour un allumage tous les soirs, branchez plutôt un chargeur USB.

Le **WiFi GlowEyes** reste allumé en permanence (réglage d'origine). Pour économiser la batterie, désactivez **WiFi GlowEyes toujours allumé** dans l'onglet Réglages et choisissez la durée avant coupure, sans téléphone connecté (1 à 240 minutes). Une fois ce délai passé, éteignez puis rallumez la créature pour le retrouver. Si elle est reliée à votre box, l'appli reste accessible par le WiFi de la maison, et le WiFi GlowEyes revient tout seul au bout d'une minute environ si la box ne répond plus. Exception : en mode batterie externe et sans box, il reste allumé, sinon la batterie se couperait. (À partir de la 1.19.9.)

Le mode **batterie externe** est actif par défaut (onglet Réglages). La créature ne se met jamais en veille profonde, sinon la batterie externe, qui croit que plus rien n'est branché, se couperait toute seule.

## Et le renne ?

Le renne de la photo est le très beau modèle d'**O.HA 3D** sur MakerWorld. Pour y loger l'électronique, sa tête, ses coupelles d'yeux, sa touffe, son museau et son nez ont été modifiés : une cavité sous la touffe de poils pour la carte et la batterie, des canaux vers les yeux et le nez, des logements d'écran, plus un boîtier de carte et des entretoises d'écran. **Avec l'accord de son auteur, ces pièces sont partagées en profil d'impression sur le modèle d'origine : [Animated Screen Eyes + Glowing Nose (GlowEyes)](https://makerworld.com/fr/models/3373859-rentier-75cm-noams#profileId-4420344).** Le renne reste sous la licence de son auteur : pensez à booster le modèle d'origine !

**Les deux entretoises d'écran n'ont pas la même hauteur, c'est normal** : la tête n'est pas symétrique. La plus haute (21 mm, `screen_spacer_R`) va dans l'**œil droit**, la plus basse (16 mm, `screen_spacer_L`) dans l'**œil gauche**. Inversées, elles entrent quand même, mais la coupelle ne se referme pas à plat d'un côté et l'écran flotte de l'autre. Elles se posent dans les deux sens : tournez-les pour que la fente laisse passer les fils.

Tout ce qui est électronique est gratuit pour un usage personnel : le programme, l'appli et ce guide. Questions et idées sont les bienvenues dans les [Issues](../../../issues) du dépôt.

## 📸 Votre créature a pris vie ?

**Montrez-la !** Publiez une photo ou une vidéo en identifiant **[3DPrint My Idea sur Facebook](https://www.facebook.com/3DPrintMyIdea/)** ou **[@3dprintmyidea sur Instagram](https://www.instagram.com/3dprintmyidea/)**, avec **#GlowEyes**. Les plus belles pourront être repartagées, avec votre accord.

**Le guide vous a servi ?** Vous pouvez offrir un café à l'atelier : il finance les écrans de test et les prochaines créatures.

[![Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/3dprintmyidea)

---

*GlowEyes, son appli et ce guide sont créés par [3DPrint My Idea](https://3dprintmyidea.fr). Un like sur [MakerWorld](https://makerworld.com/fr/@3DPrintMyIDea) fait toujours plaisir.*
