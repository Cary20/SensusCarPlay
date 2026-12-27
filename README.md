# SensusCarPlay

Badanie, czy na Volvo Sensus IHU 3.2 da się zrobić własny odbiornik CarPlay. Pakiet 0x000000E9. Projekt nieoficjalny, niezwiązany z Volvo ani Apple, używasz na własne ryzyko. **Wersja 0.1.0 nie pokazuje jeszcze CarPlay.** W Homebrew dodaj `klusekP/SensusCarPlay`.

## 0.1.0-alpha • Sprawdzenie

Na postoju odłącz iPhone'a i dotknij **Sprawdź**. Gdy aplikacja o to poprosi, podłącz go kablem, otwórz fabryczny CarPlay i zostaw na ekranie przez 40 s. Badanie trwa najwyżej 150 s i ma działać dalej, gdy radio zamknie aplikację. Raport `sprawdzenie.txt` trafia na pendrive do folderu `SensusCarPlay`.

- Układ autoryzacyjny Apple przez sterownik `IPD1:`: odczyt certyfikatu i podpis losowych danych, sprawdzony kluczem z certyfikatu. Drugi raz przy działającym CarPlay.
- Sterowniki, karty sieciowe i porty TCP pojawiające się po podłączeniu telefonu.
- Bonjour: ogłoszenie własnej usługi `_sensustest._tcp` i szukanie usług CarPlay.
- Własny port na IPv6 i gniazdo Bluetooth.
- Czy proces `DiPO.exe` można otworzyć. Program nic w nim nie zmienia.

Aplikacja nie zmienia plików ani ustawień radia. Raport nie zawiera certyfikatu, podpisu, adresów ani nazw telefonu. Aplikacji nie sprawdzano jeszcze w aucie.
