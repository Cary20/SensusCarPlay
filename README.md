# SensusCarPlay

Próba zrobienia własnego odbiornika CarPlay dla Volvo Sensus IHU 3.2, z osobną mapą na zegary. Pakiet 0x000000E9. Projekt nieoficjalny, niezwiązany z Volvo ani Apple, używasz na własne ryzyko. **Wersja 0.2.3 paruje się z iPhone'em, ale nie pokazuje jeszcze CarPlay.** W Homebrew dodaj `klusekP/SensusCarPlay`.

Based on LIVI by Lasse Heitgres (https://github.com/f-io/LIVI)

## 0.2.3-alpha • Podpis układu Apple

W 0.2.2 iPhone wszedł do naszego odbiornika i się z nim sparował, a układ Apple nie podpisał połączenia, bo aplikacja pytała go o wynik za wcześnie. Teraz czeka 300 ms, jak program fabryczny.

Nowa ikona, w rozmiarze zgodnym z ikoną Homebrew.

## 0.2.2-alpha • Dlaczego iPhone nie wchodzi

W 0.2.1 iPhone przyjął wezwanie, ale się nie połączył. Raport zapisuje teraz reguły zapory radia, odrzucone przez nią pakiety, połączenia na portach obu odbiorników i to, jak oba są ogłoszone. Tylko odczyt, bez adresów. Jeśli iPhone nie wejdzie w 40 s, aplikacja woła go do fabrycznego odbiornika, którego port jest zamknięty, a po 65 s podaje się za niego: używa jego numeru do końca próby, tylko w pamięci.

## 0.2.1-alpha • Poprawiona zapora

W 0.2.0 radio odrzuciło reguły, które miały wpuścić iPhone'a, a przyjęło blokadę, więc aplikacja odcięła samą siebie. Teraz każdy port ma własną regułę, a blokada włącza się tylko wtedy, gdy wpuszczanie działa. Raport podaje czas każdego kroku.

## 0.2.0-alpha • Połączenie

Na postoju odłącz iPhone'a, dotknij **Połącz** i podłącz go kablem, gdy aplikacja o to poprosi. Odblokuj telefon i zgódź się na CarPlay. Próba trwa najwyżej 3 minuty.

Aplikacja ogłasza własny odbiornik, wzywa iPhone'a, paruje się z nim, podpisuje połączenie układem Apple z radia i prosi o dwa obrazy: 748 × 856 na środek i 640 × 480 z mapą. Liczy obrazy i nic nie wyświetla. Dźwięk z iPhone'a jest w tym czasie odrzucany.

- Na czas próby zapora radia nie wpuszcza iPhone'a do fabrycznego odbiornika (port 7000). Reguły znikają z końcem próby.
- Aplikacja nie zmienia plików ani ustawień radia. We własnym folderze trzyma klucz odbiornika i klucze sparowanych telefonów.
- Na pendrive, do folderu `SensusCarPlay`, trafia raport `odbiornik.txt` i `mapa.h264`: do 2 MB obrazu mapy. **Mapa może pokazywać, gdzie jesteś.** Raport nie zawiera nazw, adresów ani kluczy.

Wersji 0.2.3 nie sprawdzano jeszcze w aucie. Po próbie odłącz iPhone'a i podłącz go ponownie, a fabryczny CarPlay powinien wrócić. Jeśli nie wróci, uruchom radio ponownie.

Licencja: GPL-3.0-or-later. Składniki: `NOTICE.txt`.

Kod źródłowy jest w folderze `source`, budowanie: `python build.py`.
