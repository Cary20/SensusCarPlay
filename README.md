# SensusCarPlay

Własny odbiornik CarPlay dla Volvo Sensus IHU 3.2: CarPlay na środkowym ekranie i osobna mapa na zegarach. Pakiet 0x000000E9. Projekt nieoficjalny, niezwiązany z Volvo ani Apple, używasz na własne ryzyko. **W aucie działają: obraz na środku i dotyk, mapa z informacjami o trasie na zegarach bez mrugania, muzyka, Siri i rozmowy telefoniczne.** W Homebrew dodaj `klusekP/SensusCarPlay`.

Based on LIVI by Lasse Heitgres (https://github.com/f-io/LIVI)

## SensusTube 0.1.0-alpha • Filmy z iPhone'a (próba)

Osobna aplikacja w tym samym repozytorium, pakiet 0x000000EB. Docelowo pokaże na ekranie auta film z iPhone'a, na przykład z YouTube, po kablu. **Ta wersja jeszcze nie odtwarza filmów.** Sprawdza, czy iPhone pokaże auto na liście AirPlay i jaki adres filmu przyśle. W aucie jeszcze jej nie sprawdzano, a testy rób tylko na postoju. Instrukcja i źródła: https://github.com/klusekP/SensusTube

Zatrzymaj SensusCarPlay, zanim użyjesz SensusTube. Plik `film.bin` z raportu zawiera adresy oglądanych filmów, więc go nie publikuj.

## 1.0.5-beta • Start razem z autem (eksperymentalny)

W ustawieniach znów działa przełącznik **Start with the car**. Domyślnie jest wyłączony. **Tej funkcji w aucie jeszcze nie sprawdzano.**

1. Otwórz aplikację, wejdź w ustawienia i włącz przełącznik.
2. Wyłącz auto, zamknij je i odczekaj kilka minut, aż radio całkiem się wyłączy. Potem uruchom auto i odczekaj około 2 minut.
3. Otwórz aplikację. Musi się to udać **raz**, zanim autostart zostanie włączony na stałe.
4. Przy następnym uruchomieniu auta podłącz iPhone'a po około 2 minutach. CarPlay powinien otworzyć się sam.

**Gdy aplikacja się nie otwiera** (kółko kręci się bez końca):
- Uruchom radio ponownie. Autostart sam wyłącza się na następny start, dopóki okno aplikacji choć raz się nie otworzy.
- Po dwóch nieudanych startach przełącznik wyłącza się na dobre.
- Możesz też włożyć pendrive z plikiem `SensusCarPlay-off.txt` (może być pusty). Wyłącza autostart w około 10 sekund i zapisuje raporty na pendrivie. Potem uruchom radio ponownie i usuń ten plik z pendrive'a.

## 1.0.4-beta • Rozmowa zaczęta zaraz po podłączeniu

- Rozmowa czeka, aż Bluetooth auta puści telefon (zwykle ok. 1 s, najwyżej 2,5 s od podłączenia). Dotyczy tylko rozmów zaczętych od razu po podłączeniu iPhone'a. Tej zmiany w aucie jeszcze nie sprawdzano.

## 1.0.3-beta • Nowa ikona, dźwięk zostaje po wyborze CarPlay na zegarach

- Nowa, ciemna i spokojniejsza ikona. Kolorowy jest tylko plus.
- Po wyborze CarPlay na zegarach aplikacja nie zamyka już swojego okna, bo ginął przez to dźwięk.
- Próba naprawy dolnego kafelka, który po takim wyborze zmienia się w pusty „iPhone” (jeszcze niesprawdzona w aucie). Jeśli nadal się zmienia, otwórz aplikację z listy aplikacji.

## 1.0.2-beta • Apple CarPlay znów na liście źródeł

- „Apple CarPlay” potrafiło całkiem zniknąć z listy mediów na zegarach. Radio układa tę listę raz i ją zapamiętuje, więc gdy zrobiło to chwilę za wcześnie, CarPlay już się nie pojawiał. Aplikacja każe teraz ułożyć listę od nowa po podłączeniu i po odłączeniu iPhone'a.
- **W aucie jeszcze nie sprawdzano.**

## 1.0.1-beta • Aplikacja znów się otwiera, kafelek po wyborze CarPlay na zegarach

- **Ważne: w 1.0.0 włączone „Start with the car” blokowało otwieranie aplikacji po ponownym uruchomieniu auta** (radio kręciło kółkiem bez końca). Start z autem jest usunięty, a przełącznik nieaktywny. Odłącz iPhone'a, zainstaluj tę wersję i uruchom radio ponownie.
- W małym widoku jest na środku przycisk **Full screen**, a nad nim stan połączenia. Obraz z iPhone'a jest teraz tylko na pełnym ekranie.
- Po każdym podłączeniu iPhone'a aplikacja prosi o pełny ekran, także gdy radio cofnęło ją do kafelka.
- Po wyborze CarPlay na zegarach radio chowało okno aplikacji i zostawiało na czwartym kafelku fabryczny CarPlay („iPhone”), który był pusty. Aplikacja wraca teraz sama na ekran, a kafelek dostaje z powrotem jej numer.
- Radio nadaje aplikacjom numery samo. Aby aplikacja poznała swój, **otwórz ją raz z listy aplikacji** przy podłączonym telefonie i zostaw na ekranie przez kilka sekund.
- Gdy okno trzeba otworzyć na nowo, dźwięk znika na kilka sekund.
- Zmiana jest w pamięci radia. Radio samo zapisuje układ kafelków przy wyłączaniu, tak jak po dotknięciu ikony aplikacji.
- **W aucie jeszcze nie sprawdzano, próbuj na postoju.**

## 1.0.0-beta • Nowy ekran

- Po otwarciu aplikacji na środku jest jeden przycisk **Connect**. Odłącz iPhone'a, dotknij go, a potem podłącz telefon kablem.
- Zębatka w prawym górnym rogu, widoczna bez podłączonego telefonu, otwiera ustawienia z dwiema zakładkami: **Settings** i **Test**. W **Test** jest cały dotychczasowy ekran z raportem i przyciskami.
- **Nie włączaj „Start with the car” w tej wersji.** Po ponownym uruchomieniu auta aplikacja się nie otwierała.

## 0.21.1-alpha • Kafelek „iPhone” otwiera naszą aplikację

- Po kilku zmianach źródła na zegarach w dolnym kafelku zostawał fabryczny CarPlay („iPhone” z logo), a nasza aplikacja działała niewidoczna. Teraz dotknięcie tego kafelka ma otworzyć naszą aplikację. Dźwięk może na chwilę zniknąć.
- **W aucie jeszcze nie sprawdzano.**

## 0.21.0-alpha • Rozmowy tak, jak w fabrycznym CarPlay

- iPhone dostaje dla rozmów te same formaty dźwięku co od fabrycznego CarPlay (8, 16 i 24 kHz). Wcześniej wybierał 32 kHz, którego wyjście rozmów w radiu nie przyjmuje.
- Przed rozmową sterownik mikrofonu jest przełączany w tryb rozmowy z usuwaniem echa, a po niej z powrotem.
- Na czas CarPlay radio jest proszone o zwolnienie Bluetooth, a po odłączeniu iPhone'a o jego przywrócenie. **Gdyby Bluetooth nie wrócił sam, otwórz aplikację jeszcze raz albo włącz go w ustawieniach radia.**
- Mapa na zegarach sięga niżej, prawie do cienkiej linii, a wskazówki mają odstęp od górnej krawędzi.
- Sprawdzone w aucie (V90CC, IHU 3.2): rozmowy i nowe położenie mapy działają.

## 0.20.2-alpha • Wybór CarPlay na zegarach

- W aucie działa: „Apple CarPlay” jest na liście źródeł i znika po odłączeniu telefonu.
- Po wyborze CarPlay na zegarach radio wkładało na czwarty kafelek swój własny CarPlay i zamykało okno aplikacji, a z nim dźwięk. Aplikacja prosi teraz radio o ponowne otwarcie okna. Połączenie z iPhone'em i mapa na zegarach nie są przerywane.
- Napis na kafelku mediów jest po takim wyborze wysyłany jeszcze raz.
- **W aucie jeszcze nie sprawdzano, próbuj na postoju.**

## 0.20.1-alpha • Przyciski na kierownicy

- Część naciśnięć „następny”, „poprzedni” i „odtwarzaj/pauza” ginęła. Aplikacja odczytuje je teraz częściej i nie myli początku nowego naciśnięcia z końcem poprzedniego.
- **W aucie jeszcze nie sprawdzano.**

## 0.20.0-alpha • Apple CarPlay na liście źródeł (próba)

- Radio dodaje „Apple CarPlay” do listy źródeł tylko wtedy, gdy jego własny program CarPlay odpowie, że ma telefon. Aplikacja ustawia teraz tę odpowiedź na czas połączenia z iPhone'em i cofa ją na końcu.
- Zmiana jest tylko w pamięci radia. Żaden plik auta nie jest zmieniany, a restart radia ją usuwa.
- **W aucie jeszcze nie sprawdzano, próbuj na postoju.**

## 0.19.0-alpha • Lista źródeł przy zegarach, kolejne podejście

- 0.18.0 w aucie: kafelek mediów pokazuje „Multimedia z Apple CarPlay”, ale na liście źródeł przy zegarach CarPlay nadal nie ma.
- Aplikacja wysyła trzy kolejne zdarzenia fabrycznego CarPlay, w tym to o mediach dla zegarów.
- Przycisk **Get screen programs** kopiuje na pendrive dwa programy radia, które rysują kafelki i listę źródeł, do analizy w domu. Tylko je czyta. To pliki Volvo: nie publikuj ich.
- **W aucie jeszcze nie sprawdzano, próbuj na postoju.** Jeśli ekran zgaśnie podczas kopiowania, wyjmij pendrive.

## 0.18.0-alpha • Kafelki i lista źródeł, drugie podejście

- W 0.17.0 przyciski zadziałały w aucie, ale napisy na kafelkach i lista źródeł się nie zmieniły.
- Teraz aplikacja wysyła do ekranu radia także zdarzenia, którymi fabryczny CarPlay mówi: jest iPhone, gra, pauza, odłączony.
- **W aucie jeszcze nie sprawdzano, pierwszy raz próbuj na postoju.** Gdyby radio zachowywało się dziwnie, dotknij **Stop** i odłącz iPhone'a.

## 0.17.0-alpha • Przyciski w aucie i CarPlay na liście źródeł

- Przyciski następny, poprzedni i play/pauza na kierownicy i pod ekranem: gdy źródłem jest CarPlay, radio przekazuje je tylko fabrycznemu CarPlay. Aplikacja odczytuje je teraz stamtąd i przekazuje do iPhone'a.
- Po połączeniu iPhone'a aplikacja zgłasza radiu, że CarPlay działa, tak jak fabryczny. „Apple CarPlay” powinien pojawić się na liście źródeł, także przy zegarach. Wybranie go na liście przy zegarach puszcza muzykę z iPhone'a.
- Przełączanie źródeł z 0.16.0 działa w aucie.
- **Przycisków i listy źródeł w aucie jeszcze nie sprawdzano, pierwszy raz próbuj na postoju.**

## 0.16.0-alpha • Źródłem dźwięku radia jest CarPlay

- Gdy puścisz muzykę z iPhone'a, aplikacja prosi radio o przełączenie źródła na „CarPlay”, tak jak fabryczny CarPlay. Po wybraniu radia FM iPhone powinien się zatrzymać.
- Po odłączeniu iPhone'a i po **Stop** aplikacja prosi o powrót poprzedniego źródła.
- Jeśli radio odmówi, działa sposób z 0.15.1: iPhone gra, a FM jest wyciszone.
- Po zatrzymaniu muzyki w CarPlay radio nie wraca samo: wybierz je w kafelku mediów. Tak robi też fabryczny CarPlay.
- Biblioteki z 0.15.3 skopiowały się w aucie bez problemu.
- **W aucie jeszcze nie sprawdzano, pierwszy raz próbuj na postoju.** Gdyby radio zachowywało się dziwnie, dotknij **Stop** i wybierz źródło w radiu.

## 0.15.3-alpha • Ostrożniejsze pobieranie bibliotek DiPO

- **0.15.2 zawieszała radio** po dotknięciu **Get DiPO libraries** (sprawdzone w aucie, przyczyna nieustalona). Nie używaj tego przycisku w 0.15.2.
- Teraz aplikacja czyta biblioteki tylko z pamięci działającego `DiPO.exe`, niczego nie doładowuje i nie zagląda do innych programów. Najpierw zapisuje pliki u siebie, potem na pendrive, powoli i z niskim priorytetem. Po 5 minutach sama kończy.
- **W aucie jeszcze nie sprawdzano. Próbuj tylko na postoju.** Jeśli ekran zgaśnie, wyjmij pendrive.

## 0.15.2-alpha • Przycisk do pobrania bibliotek DiPO

Fabryczny CarPlay (`DiPO.exe`) pokazuje w kafelkach „Multimedia z Apple CarPlay” i „Telefon z Apple CarPlay”. Żeby sprawdzić, jak zrobić to samo, potrzebne są biblioteki, których używa.

- Nowy przycisk **Get DiPO libraries**: włóż pendrive, dotknij przycisku i poczekaj na „Saved … of … DiPO libraries”. iPhone nie jest potrzebny. Może to potrwać kilka minut.
- Pliki trafiają do folderu `SensusCarPlay` na pendrivie (`…-pamiec.bin`). Aplikacja tylko je czyta, niczego w radiu nie zmienia. To pliki Volvo, nie publikuj ich.
- **Stop** nie zapisuje już bibliotek radia, chyba że mapa nie zadziałała na zegarach.
- Dźwięk działa tak jak w 0.15.1. **W aucie jeszcze nie sprawdzano.**

## 0.15.1-alpha • Muzyka z CarPlay po radiu

W teście 0.15.0 w aucie muzyka z CarPlay nie wracała po włączeniu radia: auto odmawiało aplikacji dźwięku. **Poprawki w aucie jeszcze nie sprawdzano.**

- Po odmowie aplikacja prosi radio o dźwięk tak, jak fabryczny CarPlay dla krótkich dźwięków. Radio powinno ucichnąć, a po zatrzymaniu muzyki w CarPlay może znowu zagrać.
- Aplikacja odczytuje, które źródło gra. Gdy wybierzesz inne, zatrzymuje muzykę w iPhonie.
- **Stop** z włożonym pendrive'em zapisuje też trzy biblioteki radia (pliki `-pamiec.bin`) do analizy w domu. To pliki Volvo, nie publikuj ich.

## 0.15.0-alpha • Dźwięk Siri i rozmów, muzyka po radiu

Wersja próbna. **W aucie jej jeszcze nie sprawdzano**, wyniki pochodzą z testów na komputerze.

- **Rozmowy i Siri:** aplikacja prosi radio o dźwięk tą samą funkcją co fabryczny CarPlay. Radio powinno wyciszyć to, co gra, i potem wrócić do grania. Rozmowy idą tak zawsze. Siri idzie tak, gdy gra coś innego niż muzyka z iPhone'a. Jeśli radio odmówi, działa poprzedni sposób.
- **Muzyka po przerwie:** gdy inne źródło przejmie dźwięk, iPhone dostaje informację, że to na chwilę. Jeśli auto odda dźwięk w ciągu 30 sekund, iPhone powinien sam wznowić muzykę. Po tym czasie muzykę włącza kierowca, jak w fabrycznym CarPlay.
- **Raporty:** zostają z trzech poprzednich uruchomień, więc kolejny start nie kasuje śladu po błędzie.

## 0.14.2-alpha • Bez dodatkowego programu

Aplikacja nie uruchamia już osobnego programu do odczytu nazw funkcji Bluetooth. Odczyt odbywa się na końcu **Wireless test**, gdy ktoś go włączy. **Tej wersji w aucie jeszcze nie sprawdzano.**

## 0.14.1-alpha • Pełny ekran

Zgłoszono, że aplikacja nie przechodzi na pełny ekran. Z wcześniejszych logów wynika, że auto czasem gubi taką prośbę, a aplikacja ponawiała ją tylko raz. **Poprawki w aucie jeszcze nie sprawdzano.**

- Aplikacja prosi o pełny ekran do 8 razy, co 2 sekundy. Po dotknięciu kafelka prosi od nowa.
- Jeśli auto nie potwierdzi, że skończyło przesuwać aplikację, ta nie czeka już bez końca.
- Jednorazowy odczyt nazw funkcji Bluetooth nie obciąża już radia przy otwieraniu aplikacji.

Test CarPlay bez kabla działa tak jak w 0.14.0, opis poniżej.

## 0.14.0-alpha • Radio samo szuka iPhone'a

Próba CarPlay bez kabla. Dotąd radio czekało, aż iPhone się odezwie. Teraz samo szuka go w hotspocie auta i wysyła mu prośbę o połączenie, tak jak LIVI. **Tej wersji w aucie jeszcze nie sprawdzano** i nie wiadomo, czy hotspot auta przepuści radio do telefonu. CarPlay po kablu działa tak jak w 0.13.0.

1. Zostaw w aucie internet z jego własnej karty. Hotspot osobisty w iPhonie nie jest potrzebny.
2. Włącz hotspot Wi-Fi auta i połącz z nim iPhone'a.
3. Odłącz kabel, otwórz aplikację i dotknij **Wireless test**. Potem wyłącz i włącz Bluetooth w iPhonie.
4. Odblokuj iPhone'a i odczekaj 3 minuty. Dotknij **Stop test**, a potem **Save to USB**.

Aplikacja pokazuje, czy coś w hotspocie odpowiada radiu, czy znalazła iPhone'a i czy zgodził się połączyć.

## 0.13.0-alpha • CarPlay z powrotem na dole

W 0.12.0 dźwięk po ponownym połączeniu i przyciski **zadziałały w aucie**, ale aplikacja przeniosła się do mediów. Teraz wraca na dół ekranu głównego, tak jak fabryczny CarPlay, a w mediach zostaje radio. **Tej wersji w aucie jeszcze nie sprawdzano.** Nie wiadomo, czy auto da na dole dźwięk i przyciski tak samo jak w mediach. Jeśli nie, w Homebrew można wrócić do 0.12.1.

- Gdy auto odmówi dźwięku, aplikacja prosi o niego ponownie szybciej niż dotąd.
- **Przygotowanie do rozmów:** iPhone przy połączeniu prosi auto o rozłączenie Bluetooth. Aplikacja jeszcze tego nie robi. Przy pierwszym uruchomieniu zapisuje nazwy funkcji Bluetooth w radiu, bez uruchamiania ich, żeby znaleźć właściwą.
- **SensusCarPlay Tile** nie jest już potrzebny i znika z repozytorium. Usuń go w Homebrew.

## 0.12.0-alpha • Dźwięk po ponownym połączeniu i przyciski

Dotyczy CarPlay po kablu. **Tej wersji w aucie jeszcze nie sprawdzano.**

- **Dźwięk:** po oddaniu dźwięku innemu źródłu auto odmawiało go aplikacji aż do ponownego uruchomienia. Aplikacja jest teraz zgłoszona w aucie jako multimedialna, tak jak radio, a po odmowie prosi o dźwięk ponownie na kilka sposobów.
- **Przyciski odtwarzania, następny i poprzedni utwór** trafiają do iPhone'a, gdy dźwięk należy do CarPlay. Nie wiadomo jeszcze, czy auto przekazuje w ten sposób także przyciski z kierownicy.

Po aktualizacji aplikacja może pojawić się w miejscu aplikacji multimedialnych. Sposób odbierania przycisków pochodzi z SensusAndroidAutoPlus (aaayd, GPL-3.0). Próby CarPlay bez kabla są na razie odłożone.

## 0.11.1-alpha • Droga z hotspotu do radia

W aucie iPhone **zgłosił gotowość do CarPlay bez kabla**, ale dostał od nas zły adres i nie dotarł do radia. Pomiar komputerem pokazał, że hotspot auta przepuszcza do radia tylko wtedy, gdy auto ma internet przez Bluetooth. Aplikacja czeka teraz na to połączenie i dopiero wtedy zaprasza iPhone'a, a gdy adres się zmieni, zaprasza od razu ponownie. **Tej wersji w aucie jeszcze nie sprawdzano.**

1. Na postoju włącz w iPhonie **Hotspot osobisty**, a w aucie wybierz internet **przez Bluetooth** z tego iPhone'a.
2. Włącz hotspot Wi-Fi auta i połącz z nim iPhone'a.
3. Odłącz kabel, otwórz aplikację i dotknij **Wireless test**.
4. W Ustawieniach iPhone'a rozłącz auto w Bluetooth i połącz je ponownie. Gdy zapyta o CarPlay, zgódź się.
5. Sprawdź, czy internet przez Bluetooth wrócił. Jeśli nie, włącz go w aucie jeszcze raz.
6. Na koniec dotknij **Stop test**, a potem **Save to USB**.

## 0.11.0-alpha • Próba CarPlay bez kabla

Próba Bluetooth udała się w aucie w całości: iPhone przyjął auto i poprosił o Wi-Fi. Przycisk **Wireless test** idzie teraz do końca: podaje iPhone'owi hotspot auta i adres naszego odbiornika. Jeśli iPhone do niego dotrze, rusza CarPlay bez kabla, z obrazem, dźwiękiem i mapą na zegarach. **Tej wersji w aucie jeszcze nie sprawdzano.** Nie wiadomo, czy hotspot auta przepuści iPhone'a do radia. CarPlay po kablu działa jak dotąd.

1. Na postoju włącz w ustawieniach auta hotspot Wi-Fi i połącz z nim iPhone'a, ten jeden raz ręcznie.
2. Odłącz kabel, otwórz aplikację i dotknij **Wireless test**.
3. Wyłącz i włącz Bluetooth w Ustawieniach iPhone'a. Jeśli przez minutę nic się nie dzieje, usuń auto z listy Bluetooth i sparuj je od nowa.
4. Gdy iPhone zapyta o CarPlay, zgódź się.
5. Na koniec dotknij **Stop test**, a potem **Save to USB**.

Jeśli hotspot jest wyłączony, aplikacja go włącza i **zostawia włączony**. Auto nie jest wtedy połączone z inną siecią Wi-Fi. Nazwę i hasło hotspotu dostaje tylko iPhone, w raporcie ich nie ma. Sposób odczytania hotspotu pochodzi z SensusAndroidAutoPlus (aaayd, GPL-3.0).

## 0.10.1-alpha • Poprawka próby Bluetooth

W aucie z IHU 3.2 **iPhone otworzył naszą usługę i przyjął nas jako auto z bezprzewodowym CarPlay**. Próba stanęła na wysłaniu certyfikatu układu Apple, bo radio nie przyjęło tak dużego kawałka danych. Teraz dane idą w mniejszych częściach. Sama próba przebiega tak jak w 0.10.0, a gdy iPhone zamilknie, kończy się po 45 sekundach. Tej poprawki w aucie jeszcze nie sprawdzano.

## 0.10.0-alpha • Próba Bluetooth

Nowy przycisk **Bluetooth test** sprawdza, czy iPhone zgodziłby się na CarPlay bez kabla. **To tylko próba: bezprzewodowego CarPlay jeszcze nie ma.** CarPlay po kablu działa jak w 0.9.0.

1. Na postoju odłącz iPhone'a od kabla, otwórz aplikację i dotknij **Bluetooth test**.
2. Gdy aplikacja o to poprosi, w iPhonie usuń auto z listy Bluetooth i sparuj je od nowa. Masz na to 5 minut, aplikację można w tym czasie opuścić.
3. Po wyniku dotknij **Save to USB**. Na pendrive trafi też `bluetooth.txt`, bez nazw i adresów.

Na czas próby aplikacja dodaje do Bluetootha auta dwie usługi, a na koniec je usuwa. Usług auta, jego ustawień ani plików nie zmienia. Sposób pochodzi z SensusAndroidAutoPlus (aaayd, GPL-3.0). iPhone może przy tym pokazać błąd CarPlay, bo na jego prośbę o Wi-Fi nikt nie odpowiada. Jeśli Bluetooth po próbie zachowuje się dziwnie, uruchom radio ponownie.

## 0.9.0-alpha • Jedna treść na zegarach

- Na zegarach jest zawsze to, co w 0.8.0 nazywało się **Wybór iPhone'a**. W Mapach Apple i Mapach Google pokazuje to mapę razem z informacjami o trasie (sprawdzone w aucie).
- Z kafelka zniknęły wszystkie przyciski: wybór treści oraz **+** i **−**. Zostaje sam podgląd CarPlay, a dotknięcie otwiera pełny ekran.
- Aplikacja jest po angielsku.
- W aucie potwierdzono też, że wyciszenie komunikatu o błędzie z 0.8.1 działa.

## 0.8.1-alpha • Bez komunikatu o błędzie CarPlay

- Gdy iPhone jest połączony z tą aplikacją, fabryczny CarPlay pomija swoje błędy, więc nie powinien pokazywać komunikatu „Błąd połączenia Apple CarPlay". Po zatrzymaniu albo odłączeniu iPhone'a zgłasza je znowu.
- Działa tylko z tą wersją fabrycznego programu, którą sprawdzono. Zmiana jest w pamięci, znika po restarcie radia, a plików Volvo nie dotyka.

## 0.8.0-alpha • Informacje o trasie na zegarach

- W kafelku na ekranie głównym, obok podglądu CarPlay, wybierasz treść zegarów: **Mapa**, **Mapa i czas** (z czasem dojazdu), **Wybór iPhone'a** albo **Tylko skręt**. Zmiana działa w trakcie połączenia i jest pamiętana.
- Przyciski **+** i **−** po drugiej stronie podglądu powiększają i pomniejszają mapę na zegarach.
- Wszystko rysuje iPhone i dotyczy to Map Apple. Co pokaże przy innych nawigacjach, trzeba sprawdzić w aucie.

## 0.7.1-alpha • Mikrofon w ChatGPT i rozmowach

- **ChatGPT:** paczki z mikrofonu były przy jego formacie (44,1 kHz) za duże na jedną ramkę sieci. Są teraz mniejsze.
- **Rozmowy telefoniczne:** gdy mikrofon milczy przez półtorej sekundy, aplikacja prosi radio o niego innym sposobem.
- **Ekran główny:** w kafelku znów jest podgląd CarPlay na żywo, a dotknięcie otwiera pełny ekran. Próba samoczynnego zwinięcia kafelka nie działała i została usunięta.

## 0.7.0-alpha • Mapa bez mrugania

- **Zegary:** mapa ma własną pamięć, a ekran czyta ją zamiast fabrycznej mapy. Nawigacja rysuje dalej w swoją, której wtedy nie widać. To sposób z [SensusAndroidAutoPlus](https://github.com/aaayd/SensusAndroidAutoPlus) (aaayd, GPL-3.0), gdzie działał w aucie z IHU 3.2. **Według jego autora radio raz uruchomiło się ponownie kilka sekund po włączeniu takiej mapy, z nieznanego powodu.** Dlatego sprawdzaj na postoju.
- Po zatrzymaniu, awarii albo rozłączeniu iPhone'a wraca mapa fabryczna. Jeśli ten sposób się nie uda, aplikacja rysuje tak jak wcześniej, z mruganiem.
- **Rozmowy:** usunięte stałe opóźnienie dźwięku o około pół sekundy, które mogło się pojawić na innym wyjściu.
- Kopie bibliotek i nawigacji trafiają na pendrive już tylko wtedy, gdy ten sposób się nie uda.

## 0.6.0-alpha • Rozmowy i mały kafelek

- **Mikrofon:** działa zawsze tak, jak wtedy, gdy było słychać Siri, i jest wzmacniany do 10 razy. Gdy mówi telefon, jest przyciszany, żeby rozmówca nie słyszał siebie.
- **Rozmowy telefoniczne:** gdy radio samo prowadzi rozmowę przez Bluetooth, nasz dźwięk jest wyciszany. Aplikacja próbuje wtedy innych wyjść, w każdej rozmowie następnego. Pewniejsze może być rozłączenie telefonu z autem w Bluetooth.
- **Ekran główny:** po wyjściu przyciskiem Home aplikacja dotyka za Ciebie paska nad kafelkiem, żeby go zwinąć. Jeśli radio tego nie przyjmie, zostaje niski pasek zamiast dużego obrazu. Dotknięcie otwiera pełny ekran.
- **Raport:** kopie bibliotek i nawigacji są czytane spod właściwych adresów. To pliki Volvo i mogą zawierać Twoje położenie: nie udostępniaj ich.

## 0.5.0-alpha • Odpowiedzi i pełny ekran

- **Odpowiedzi Siri i rozmówców:** dochodzą do aplikacji, ale w aucie ich nie słychać, prawdopodobnie dlatego, że radio wycisza muzykę, gdy trzymamy mikrofon. Pierwsze cztery rozmowy po dotknięciu **Połącz** próbują czterech różnych sposobów, a od piątej działa znów pierwszy: mikrofon jest oddawany, gdy mówi telefon.
- **Od razu pełny ekran** po otwarciu. Po wyjściu przyciskiem ekranu głównego zostaje kafelek z obrazem, a dotknięcie otwiera pełny ekran.
- **Zegary:** aplikacja nie czyści już mapy przez pomyłkę i oddaje swój obraz tuż przed odświeżeniem ekranu. Mruganie powinno być rzadsze, ale nie zniknie.
- Raport na pendrive zawiera teraz też kopie bibliotek i nawigacji z pamięci radia (pliki `*-pamiec.bin` i `*-dane.bin`, razem do 150 MB). To pliki Volvo i mogą zawierać Twoje położenie: nie udostępniaj ich.

## 0.4.1-alpha • Czyszczenie danych

**Wyczyść dane** usuwa z radia wszystko, co zapisała aplikacja: raporty, klucze parowania z telefonami i `mapa.h264` z wersji 0.2.x. Trzeba dotknąć dwa razy, a odbiornik musi być zatrzymany. Przy następnym połączeniu iPhone sparuje się od nowa. Plików na pendrive aplikacja nie usuwa.

## 0.4.0-alpha • Dźwięk

- **Dźwięk z głośników auta:** muzyka, nawigacja i rozmowy. Gdy wybierzesz radio, iPhone dostaje polecenie pauzy. Komunikaty nawigacji próbują wtedy grać na drugim wyjściu.
- **Mikrofon auta** dla rozmów i Siri.
- **Mały widok:** zamiast napisu pokazuje CarPlay na żywo, z dotykiem i przyciskiem **Pełny ekran**.
- **Zegary:** fabryczna nawigacja (`Navi.exe`) rysuje w tym samym miejscu co my, stąd mruganie. Nasza mapa jest teraz rysowana z każdym odświeżeniem ekranu, co powinno je zmniejszyć, ale go nie usunie.
- Po dotknięciu **Zatrzymaj** aplikacja kopiuje na Twój pendrive, obok raportu, `GraphicsLib.dll`, `Navi.exe` i biblioteki, którymi on rysuje, oraz zrzut jego pamięci (`Navi-pamiec.bin`), do ustalenia, jak zatrzymać tę drugą mapę. To pliki Volvo, a zrzut może zawierać Twoje położenie lub cele podróży: nie udostępniaj ich.

Dźwięk działa, dopóki radio nie zamknie aplikacji. Kod dźwięku i mikrofonu powstał na podstawie SensusAndroidAutoPlus (aaayd, GPL-3.0).

## 0.3.0-alpha • Obraz

Połączenie i oba obrazy sprawdzono w aucie w wersji 0.2.3. Ta wersja je pokazuje:

- **Środek:** CarPlay 748 × 856 z dotykiem jednym palcem.
- **Zegary:** mapa 640 × 480, niezależna od tego, co jest na środku. Aplikację można schować, mapa zostaje. Znika 3 s po tym, jak iPhone przestanie się odzywać. Potrzebny jest cyfrowy wyświetlacz 12,3".
- **Dźwięk:** odbiornik zgłasza iPhone'owi, że nie odtwarza dźwięku. Muzyka i głos nawigacji powinny zostać w telefonie albo iść przez Bluetooth.

Na postoju odłącz iPhone'a, dotknij **Połącz** i podłącz go kablem, gdy aplikacja o to poprosi. Odbiornik działa bez limitu czasu. Aby go wyłączyć, odłącz iPhone'a i dotknij **Zatrzymaj**. Do tego czasu fabryczny CarPlay nie działa. Raport `odbiornik.txt` nie zawiera już próbki mapy.

## 0.2.3-alpha • Podpis układu Apple

W 0.2.2 iPhone wszedł do naszego odbiornika i się z nim sparował, a układ Apple nie podpisał połączenia, bo aplikacja pytała go o wynik za wcześnie. Teraz czeka 300 ms, jak program fabryczny.

Nowa ikona, w rozmiarze zgodnym z ikoną Homebrew.

## 0.2.2-alpha • Dlaczego iPhone nie wchodzi

W 0.2.1 iPhone przyjął wezwanie, ale się nie połączył. Raport zapisuje teraz reguły zapory radia, odrzucone przez nią pakiety, połączenia na portach obu odbiorników i to, jak oba są ogłoszone. Tylko odczyt, bez adresów. Jeśli iPhone nie wejdzie w 40 s, aplikacja woła go do fabrycznego odbiornika, którego port jest zamknięty, a po 65 s podaje się za niego: używa jego numeru do końca próby, tylko w pamięci.

## 0.2.1-alpha • Poprawiona zapora

W 0.2.0 radio odrzuciło reguły, które miały wpuścić iPhone'a, a przyjęło blokadę, więc aplikacja odcięła samą siebie. Teraz każdy port ma własną regułę, a blokada włącza się tylko wtedy, gdy wpuszczanie działa. Raport podaje czas każdego kroku.

## 0.2.0-alpha • Połączenie

Na postoju odłącz iPhone'a, dotknij **Połącz** i podłącz go kablem, gdy aplikacja o to poprosi. Odblokuj telefon i zgódź się na CarPlay. Próba trwała najwyżej 3 minuty.

Aplikacja ogłasza własny odbiornik, wzywa iPhone'a, paruje się z nim, podpisuje połączenie układem Apple z radia i prosi o dwa obrazy: 748 × 856 na środek i 640 × 480 z mapą. Wersje 0.2.x tylko liczyły obrazy.

- Na czas próby zapora radia nie wpuszcza iPhone'a do fabrycznego odbiornika (port 7000). Reguły znikają z końcem próby.
- Aplikacja nie zmienia plików ani ustawień radia. We własnym folderze trzyma klucz odbiornika i klucze sparowanych telefonów.
- Na pendrive, do folderu `SensusCarPlay`, trafia raport `odbiornik.txt`, bez nazw, adresów i kluczy. Wersje 0.2.x zapisywały też `mapa.h264`, która może pokazywać, gdzie jesteś.

Po próbie odłącz iPhone'a i podłącz go ponownie, a fabryczny CarPlay powinien wrócić. Jeśli nie wróci, uruchom radio ponownie.

Licencja: GPL-3.0-or-later. Składniki: `NOTICE.txt`.

Kod źródłowy: https://github.com/klusekP/SensusCarPlay-Source (kopia tej wersji jest w folderze `source`).
