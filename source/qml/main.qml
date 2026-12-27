import QtQuick 2.0

Item {
    id: root
    width: 768; height: 1024
    property int placeX: 0
    property int placeY: 0
    property int placeWidth: 0
    property int placeHeight: 0
    property int banner: 0
    property int full: 0
    property int activePane: 0
    property int nativeHost: 0
    property int running: 0
    property int ms: 0
    property int step: 0
    property int problem: 0
    property int wall: 0
    property int shownToPhone: 0
    property int phone: 0
    property int asked: 0
    property int joined: 0
    property int paired: 0
    property int verified: 0
    property int chip: 0
    property int session: 0
    property int offers: 0
    property int live: 0
    property int mainPictures: 0
    property int mainWidth: 0
    property int mainHeight: 0
    property int mapPictures: 0
    property int mapWidth: 0
    property int mapHeight: 0
    property int exported: 0
    property int now: 0
    property int playing: 0
    property int mainError: 0
    property int mapDecoder: 0
    property int mapDrawn: 0
    property int mapDisplay: 0
    property int soundKind: 0
    property int sounded: 0
    property int saving: 0
    property int clocks: 0
    property int wiped: 0
    property int sure: 0
    Timer { running: !!sure; interval: 5000; onTriggered: sure=0 }
    onRunningChanged: sure=0
    signal wantsFullScreen()
    signal probe(int what)
    property bool over: running>1
    property string guide: running===4 ? "Odbiornik nie wystartował." :
        running===3 ? "Odbiornik przerwał pracę. Zapisz raport na pendrive." :
        running===2 ? (problem ? "Odbiornik nie mógł zacząć." : live ? "Rozłączono." : joined ? "iPhone wszedł, ale nie skończył łączenia." : phone ? "iPhone jest, ale się nie połączył." : "Radio nie zobaczyło iPhone’a.")+(exported===1 ? " Raport jest na pendrive." : " Zapisz raport na pendrive.") :
        running===1 ? (saving ? "Zapisuję raport i pliki do analizy. Nie wyjmuj pendrive’a." : step<2 ? "Przygotowuję odbiornik. Jeszcze nie podłączaj iPhone’a." :
                       now ? (mainError ? "iPhone połączony, ale środkowy obraz nie działa. Zatrzymaj i zapisz raport." : "iPhone połączony.") :
                       live ? "iPhone się rozłączył. Podłącz go ponownie albo zatrzymaj odbiornik." :
                       joined ? "iPhone się łączy. Odblokuj go i zgódź się na CarPlay." :
                       phone ? "Wołam iPhone’a. Odblokuj go i zgódź się na CarPlay." :
                               "Teraz odblokuj iPhone’a i podłącz go kablem.") :
        "Odłącz iPhone’a, a potem dotknij Połącz."
    // 0 waiting, 1 good, 2 bad
    function none(text) { return over ? text : "czekam" }
    function row(name,good,bad,yes,no) { return [name, good ? yes : bad ? no : none("nie doszło"), good ? 1 : bad ? 2 : 0] }
    property var rows: [
        row("Zapora radia", wall===1, wall, "przepuszcza", "błąd "+(wall&65535)),
        row("Nasz odbiornik", shownToPhone===1, shownToPhone || problem, "ogłoszony", "błąd "+(problem || (shownToPhone&65535))),
        row("iPhone", asked>=200 && asked<300, asked, "przyjął wezwanie", asked===1 ? "nie odpowiada" : "odmówił: "+asked),
        row("Połączenie z nami", joined, false, "jest", ""),
        row("Parowanie", verified===1, verified===2 || paired===2, "gotowe", "odrzucone"),
        row("Autoryzacja Apple", chip>0 && chip<65536, chip>=65536, "podpisane", "układ nie podpisał"),
        row("Dźwięk", sounded, false, soundKind===1 ? "muzyka" : soundKind===2 ? "rozmowa" : "odebrany", ""),
        row("Obraz na środek", mainPictures && !mainError, mainError, mainWidth+" × "+mainHeight+"   •   "+mainPictures, "błąd "+mainError),
        row("Mapa na zegarach", mapDrawn && !mapDecoder && !mapDisplay, mapDecoder || mapDisplay, "narysowana   •   "+mapDrawn, mapDisplay ? "błąd ekranu "+mapDisplay : "błąd dekodera "+(mapDecoder&65535))
    ]
    Rectangle {
        id: pane
        visible: activePane || !nativeHost
        x: placeX; y: placeY
        width: placeWidth || root.width; height: placeHeight || root.height
        color: "#07131d"; clip: true
        Text {
            id: title
            x: 28; y: 24; font.pixelSize: 32; color: "white"; text: "SensusCarPlay"
        }
        Text {
            anchors.right: parent.right; anchors.rightMargin: 28; anchors.baseline: title.baseline
            font.pixelSize: 22; color: "#9db6c4"
            text: running===1 ? Math.floor(ms/1000)+" s" : "0.8.1"
        }
        Text {
            id: help
            x: 28; anchors.top: title.bottom; anchors.topMargin: 16; width: parent.width-56
            wrapMode: Text.WordWrap; font.pixelSize: 26; color: running===3 || running===4 ? "#ffca81" : "#77e4d3"
            text: full || !nativeHost || running ? guide : "Dotknij, aby otworzyć na pełnym ekranie."
        }
        Column {
            visible: !!full || !nativeHost
            x: 28; anchors.top: help.bottom; anchors.topMargin: 22; width: parent.width-56
            Repeater {
                model: 9
                Item {
                    width: parent.width; height: 54
                    Rectangle { width: parent.width; height: 1; color: "#1d3444" }
                    Text { anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 25; color: "white"; text: rows[index][0] }
                    Text {
                        objectName: "row"+index
                        anchors.verticalCenter: parent.verticalCenter; anchors.right: parent.right; font.pixelSize: 25
                        color: ["#9db6c4","#44dec4","#ffca81"][rows[index][2]]; text: rows[index][1]
                    }
                }
            }
        }
        Text {
            visible: !!full || !nativeHost
            anchors.bottom: parent.bottom; anchors.bottomMargin: 124; x: 28; width: parent.width-56
            wrapMode: Text.WordWrap; font.pixelSize: 17; color: "#7f98a6"
            text: "Based on LIVI by Lasse Heitgres (https://github.com/f-io/LIVI). GPL-3.0, bez gwarancji."
        }
        Row {
            visible: !!full || !nativeHost
            anchors.bottom: parent.bottom; anchors.bottomMargin: 34; x: 28; spacing: 14
            Repeater {
                model: 3
                Rectangle {
                    objectName: "button"+index
                    width: (pane.width-84)/3; height: 80; radius: 12
                    color: !tap.enabled ? "#2b4352" : index===2 ? (sure ? "#ff9b8a" : "#9db6c4") : index ? "#ffe494" : "#44dec4"
                    Text {
                        anchors.centerIn: parent; font.pixelSize: 21; color: tap.enabled ? "#07131d" : "#9db6c4"
                        text: index===2 ? (sure ? "Na pewno usunąć?" : ["Wyczyść dane","Dane usunięte","Nie wszystko usunięte"][wiped]) : index ? ["Na pendrive","Zapisano na pendrive","Brak pendrive’a","Błąd zapisu"][exported] : running===1 ? "Zatrzymaj" : running ? "Połącz ponownie" : "Połącz"
                    }
                    MouseArea { id: tap; anchors.fill: parent; 
                        enabled: index===2 ? running!==1 : index ? over : running!==1 || step>1
                        onClicked: {
                            if(index!==2) root.probe(index ? 2 : running===1 ? 3 : 1);
                            else if(sure) { sure=0; root.probe(4) }
                            else sure=1;
                        }
                    }
                }
            }
        }
        // The host draws the phone's picture over this.
        Rectangle {
            objectName: "carplay"
            anchors.fill: parent; visible: !!playing; color: full ? "black" : "#07131d"
            Text { anchors.centerIn: parent; font.pixelSize: 26; color: "#9db6c4"; text: "Czekam na obraz" }
            MouseArea {
                id: finger
                anchors.fill: parent; enabled: !!full; preventStealing: true
                // One number: x, y, 1 the finger is down, 2 it moves
                function tell(m,bits) {
                    var x=Math.max(0,Math.min(747,Math.floor(m.x*748/width))), y=Math.max(0,Math.min(855,Math.floor(m.y*856/height)));
                    root.probe(0x1000000+x+y*1024+bits*0x100000);
                }
                property int lastX: 0
                property int lastY: 0
                onPressed: { lastX=mouse.x; lastY=mouse.y; tell(mouse,1) }
                onPositionChanged: { lastX=mouse.x; lastY=mouse.y; tell(mouse,3) }
                onReleased: tell(mouse,0)
                onCanceled: tell({x:lastX,y:lastY},0)
            }
        }
        // In the tile the picture is only to be seen: a touch opens the whole screen, nothing else.
        MouseArea { anchors.fill: parent; enabled: !full && !!nativeHost; onClicked: root.wantsFullScreen() }
        Column {
            visible: !full && !!nativeHost && !!playing
            anchors.right: parent.right; anchors.rightMargin: 12; anchors.verticalCenter: parent.verticalCenter; spacing: 8
            Text { width: 176; horizontalAlignment: Text.AlignRight; font.pixelSize: 20; color: "#9db6c4"; text: "Mapa zegarów:" }
            Repeater {
                model: ["+","−"]
                Rectangle {
                    objectName: "zoom"+index
                    width: 176; height: 144; radius: 10; color: press.pressed ? "#44dec4" : "#1d3444"
                    Text { anchors.centerIn: parent; font.pixelSize: 64; color: "white"; text: modelData }
                    MouseArea { id: press; anchors.fill: parent; onClicked: root.probe(20+index) }
                }
            }
        }
        // Beside the small picture: what the driver display shows.
        Column {
            objectName: "clocks"
            visible: !full && !!nativeHost && !!playing
            x: 12; anchors.verticalCenter: parent.verticalCenter; spacing: 8
            Text { width: 176; font.pixelSize: 20; color: "#9db6c4"; text: "Na zegarach:" }
            Repeater {
                model: ["Mapa","Mapa i czas","Wybór iPhone’a","Tylko skręt"]
                Rectangle {
                    objectName: "clocks"+index
                    width: 176; height: 68; radius: 10; color: clocks===index ? "#44dec4" : "#1d3444"
                    Text { anchors.centerIn: parent; font.pixelSize: 21; color: clocks===index ? "#07131d" : "white"; text: modelData }
                    MouseArea { anchors.fill: parent; onClicked: root.probe(10+index) }
                }
            }
        }
    }
}
