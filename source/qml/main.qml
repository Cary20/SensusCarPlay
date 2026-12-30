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
    property string version: "1.0.16-dim13"
    property int dimMode: 0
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
    property int wiped: 0
    property int sure: 0
    // Copying the radio's libraries: 1 it goes on, 2 done, 3 no stick, 4 failed
    property int libraries: 0
    property int libraryDone: 0
    property int libraryCount: 0
    property int libraryKept: 0
    property int libraryCopying: 0
    property string libraryGuide: libraries===1 ? (libraryCopying ? "Copying to the USB stick" : "Reading the radio programs")+(libraryCount ? ": "+libraryDone+" of "+libraryCount : "")+". Keep the stick in and this screen open." :
        libraries===2 ? "Saved "+libraryKept+" of "+libraryCount+" files. You can remove the USB stick." :
        libraries===3 ? "No USB stick found. Plug one in and tap again." : "The radio programs could not be copied. The report on the USB stick says why."
    // CarPlay without a cable: 1 it works, 2 it is over, 3 it broke off. How far it came over Bluetooth;
    // the car's hotspot: 1 ready, 2 not told, 3 it does not go on; knocks: 1 our answer is lost, 2 the phone got through;
    // far: 1 a guest of the hotspot answers the radio, 2 the iPhone was found there, 4 it agreed to connect
    property int blue: 0
    property int blueStep: 0
    property int blueError: 0
    property int hotspot: 0
    property int knocks: 0
    property int far: 0
    property string blueGuide: "Wireless test: "+(blue===1 ?
        (now ? (mainPictures ? "it works, CarPlay runs without a cable." : "the iPhone is connected, waiting for the picture.") : live ? "the iPhone disconnected. It may come again." : joined ? "the iPhone has reached us over Wi-Fi. Unlock it and allow CarPlay." :
         blueStep<2 ? "starting." : blueStep===2 ? "on the iPhone turn Bluetooth off and on. If nothing happens in a minute, remove the car there and pair it again." :
         blueStep<7 ? "the iPhone is talking to us. Please wait." :
         blueStep===7 ? (hotspot===2 || hotspot===3 ? "please open the car’s Wi-Fi hotspot settings and turn the hotspot on." : "the iPhone wants the Wi-Fi, getting the car’s hotspot ready.") :
         far>=4 ? "the iPhone agreed to connect. Unlock it and wait." : far>=2 ? "the iPhone was found on the hotspot, asking it to connect." : "check that the iPhone is on the car’s hotspot, then wait.") :
        (mainPictures ? "success, CarPlay ran without a cable." : live ? "the iPhone connected, but no picture came." : joined ? "the iPhone reached us over Wi-Fi, but did not finish." :
         blue===3 ? "it stopped unexpectedly." :
         blueStep<2 ? "the car did not let us in, error "+blueError+"." : blueStep===2 ? "the iPhone did not come." :
         blueStep<5 ? "the iPhone came, but did not accept us." : blueStep===5 ? "the iPhone accepted us, but not the signature." :
         blueStep===6 ? "the iPhone accepted us, but did not ask for CarPlay." : blueStep===7 ? "the car did not give us its hotspot." :
         knocks===1 ? "the iPhone called us over Wi-Fi, but our answer did not get back." : far>=4 ? "the iPhone agreed to connect, but did not reach us." : far>=2 ? "the iPhone was found on the hotspot, but did not agree to connect." : far===1 ? "a device on the hotspot answered, but no iPhone with CarPlay." : "nothing on the hotspot answered the radio.")+(exported===1 ? " The report is on the USB stick." : " Save the report to a USB stick (Settings, Test)."))
    Timer { running: !!sure; interval: 5000; onTriggered: sure=0 }
    onRunningChanged: sure=0
    signal wantsFullScreen()
    signal probe(int what)
    property bool over: running>1
    property string guide: running===4 ? "接收服务未启动" :
        running===3 ? "服务已中止，请在诊断中导出日志" :
        running===2 ? (problem ? "服务启动受阻" : live ? "连接已断开" : joined ? "配对未完成" : phone ? "已识别设备，未完成连接" : "未检测到 iPhone")+(exported===1 ? " · 日志已保存" : " · 可导出诊断日志") :
        running===1 ? (saving ? "正在写入诊断日志，请勿移除 U 盘" : step<2 ? "正在初始化车载通道…" :
                       now ? (mainError ? "已连接但画面未就绪，请导出诊断日志" : "CarPlay 已就绪") :
                       live ? "设备已断开，请重新连接" :
                       joined ? "请在 iPhone 上解锁并授权 CarPlay" :
                       phone ? "已识别 iPhone，请解锁屏幕" :
                               "请解锁 iPhone 并接入白框 USB 接口") :
        "请先移除数据线，轻触「开启 PolarPlay」后重新接入"
    // 0 waiting, 1 good, 2 bad
    function none(text) { return over ? text : "等待中" }
    function row(name,good,bad,yes,no) { return [name, good ? yes : bad ? no : none("未执行"), good ? 1 : bad ? 2 : 0] }
    property var rows: [
        row("系统防火墙", wall===1, wall, "已放行", "错误 "+(wall&65535)),
        row("车载接收端", shownToPhone===1, shownToPhone || problem, "已广播", "错误 "+(problem || (shownToPhone&65535))),
        row("设备应答", asked>=200 && asked<300, asked, "已应答", asked===1 ? "无响应" : "已拒绝: "+asked),
        row("数据握手", joined, false, "已建立", ""),
        row("安全配对", verified===1, verified===2 || paired===2, "已通过", "未通过"),
        row("硬件鉴权", chip>0 && chip<65536, chip>=65536, "已认证", "未认证"),
        row("无损音频", sounded, false, soundKind===1 ? "媒体" : soundKind===2 ? "语音" : "已就绪", ""),
        row("中控全屏", mainPictures && !mainError, mainError, mainWidth+" × "+mainHeight+"   •   "+mainPictures, "错误 "+mainError),
        row("仪表投屏", mapDrawn && !mapDecoder && !mapDisplay, mapDecoder || mapDisplay, "已投屏   •   "+mapDrawn, mapDisplay ? "显示错误 "+mapDisplay : "解码错误 "+(mapDecoder&65535))
    ]
    property int autoStart: 0
    property int oldMusic: 0                             // music goes the way it did before 1.0.7
    property int autoFailed: 0                           // 1 it could not be changed, 2 it went off by itself
    property bool big: !!full || !nativeHost
    property int page: 0                                 // 0 the first screen, 1 settings, 2 test
    property bool settings: big && page>0
    onNowChanged: if(now) page=0                         // when the phone has gone, the first screen is there again
    property string words: libraries && running!==1 && blue!==1 ? libraryGuide : blue ? blueGuide : guide
    // Nordic Polestar Engineered palette
    property color surface: "#18181b"
    property color secondary: "#a6a6b0"
    property color accent: "#e5b84b"
    property color warning: "#ffb340"
    property color positive: "#42df80"
    property bool failed: running===3 || running===4 || (running===2 && !live) ||
                          !!mainError || blue===3 || libraries>=3
    property string headline: libraries && running!==1 && blue!==1 ?
                                  ["", "正在导出", "导出完成", "请接入 U 盘", "导出失败"][libraries] :
                              blue ? (blue===1 ? "无线测试中" : "测试已结束") :
                              running===1 ? (saving ? "正在保存" : step<2 ? "系统就绪中" :
                                  now ? (mainError ? "画面异常" : "已连接") :
                                  live ? "已断开" : joined || phone ? "正在建立连接" : "请接入数据线") :
                              failed ? "未能连接" : running ? "已断开" : "连接 iPhone"
    property string actionText: running===1 ? "断开连接" : running ? "重新连接" : "开启 PolarPlay"
    property bool canConnect: libraries!==1 && blue!==1 && (running!==1 || step>1)

    // The radio owns this part of the tile. All controls stay below it.
    Rectangle {
        objectName: "header"
        visible: !!activePane && banner>0
        x: placeX; y: placeY-banner; width: placeWidth; height: banner
        color: "#09090b"; clip: true
        Image { objectName: "logo"; x: 16; anchors.verticalCenter: parent.verticalCenter; source: "logo.png" }
        Text {
            objectName: "headerText"
            x: 126; anchors.verticalCenter: parent.verticalCenter
            font.pixelSize: 36; font.bold: true; color: "white"; text: "SensusCarPlay"
        }
        Rectangle { x: 36; width: parent.width-72; height: 1; anchors.bottom: parent.bottom; color: "#36363b" }
    }
    Rectangle {
        id: pane
        visible: activePane || !nativeHost
        x: placeX; y: placeY
        width: placeWidth || root.width; height: placeHeight || root.height
        color: "#09090b"; clip: true
        Image {
            anchors.fill: parent
            source: "bg.jpg"
            fillMode: Image.PreserveAspectCrop
            visible: !big || !now || !!mainError || page>0
        }
        Rectangle {
            anchors.fill: parent
            color: "#9a09090b"
            visible: !big || !now || !!mainError || page>0
        }
        Item {
            visible: big
            width: parent.width; height: 100
            Image { visible: !settings; x: 22; y: 10; width: 80; height: 80; source: "logo.png" }
            Text {
                x: settings ? 36 : 104; anchors.verticalCenter: parent.verticalCenter
                font.pixelSize: settings ? 40 : 28; font.bold: true; color: "white"
                text: settings ? "设置" : "PolarPlay"
            }
            Item {
                objectName: "gear"
                visible: !now || !!mainError || page>0
                width: 178; height: parent.height; anchors.right: parent.right
                Text {
                    anchors.right: parent.right; anchors.rightMargin: 36; anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 28; font.bold: settings; color: gearTap.pressed ? "white" : accent
                    text: settings ? "完成" : "设置"
                }
                MouseArea { id: gearTap; anchors.fill: parent; onClicked: page=page ? 0 : 1 }
            }
        }
        Column {
            visible: !big
            z: 10
            anchors.centerIn: parent; width: parent.width-64; spacing: 16
            Text {
                visible: pane.height>300
                width: parent.width; horizontalAlignment: Text.AlignHCenter; font.pixelSize: 26
                font.bold: true; color: "white"; text: banner ? headline : "PolarPlay"
            }
            Text {
                objectName: "tileWords"
                width: parent.width; horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap; maximumLineCount: 2; elide: Text.ElideRight
                font.pixelSize: 22; color: failed ? warning : secondary
                text: banner && now && !mainError && !blue ? "已连接 · 轻触进入全屏" :
                      running || blue || libraries ? words : "轻触进入全屏 CarPlay"
            }
            Rectangle {
                objectName: "wide"
                anchors.horizontalCenter: parent.horizontalCenter
                width: 340; height: 74; radius: 37
                color: larger.pressed ? "#2c2d33" : "#1c1d22"
                border.color: accent; border.width: 2
                Text { objectName: "wideText"; anchors.centerIn: parent; font.pixelSize: 26; font.bold: true; color: "white"; text: "全屏 PolarPlay" }
            }
            Row {
                z: 5
                visible: pane.height>240
                anchors.horizontalCenter: parent.horizontalCenter
                width: parent.width; height: 46; spacing: 8
                Repeater {
                    model: ["自动", "仅地图", "地图+音乐", "纯音乐"]
                    delegate: Rectangle {
                        width: (parent.width-24)/4; height: 46; radius: 14
                        color: dimMode===index ? "#2d2a20" : "#222227"
                        border.color: dimMode===index ? accent : "transparent"
                        border.width: dimMode===index ? 2 : 0
                        Text { anchors.centerIn: parent; font.pixelSize: 18; font.bold: dimMode===index; color: dimMode===index ? accent : "white"; text: modelData }
                        MouseArea { anchors.fill: parent; onClicked: root.probe(11+index) }
                    }
                }
            }
        }
        Item {
            visible: big && page===0
            anchors.fill: parent
            Image {
                id: illustration
                anchors.horizontalCenter: parent.horizontalCenter
                // Leave room for multiline diagnostics without moving the button.
                y: Math.min(Math.round(parent.height*0.19), connectButton.y-illustration.height-heading.height-instructions.height-84)
                source: "devices.png"
            }
            Text {
                id: heading
                anchors.horizontalCenter: parent.horizontalCenter; y: illustration.y+illustration.height+42
                color: "white"; font.pixelSize: 46; font.bold: true; text: headline
            }
            Text {
                id: instructions; objectName: "words"
                anchors.horizontalCenter: parent.horizontalCenter; y: heading.y+heading.height+14
                width: parent.width-88; horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap; font.pixelSize: 27
                color: failed ? warning : secondary; text: words
            }
            Rectangle {
                id: connectButton; objectName: "connect"
                anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 102
                width: parent.width-128; height: 96; radius: 48
                color: !start.enabled ? surface : running===1 ? (start.pressed ? "#652527" : "#3e1a1e") :
                       start.pressed ? "#2c2d33" : "#1c1d22"
                border.color: !start.enabled || running===1 ? "transparent" : accent
                border.width: !start.enabled || running===1 ? 0 : 2
                Text {
                    anchors.centerIn: parent; font.pixelSize: 32; font.bold: true
                    color: !start.enabled ? secondary : running===1 ? "#ff7572" : "white"
                    text: actionText
                }
                MouseArea {
                    id: start
                    anchors.fill: parent; enabled: canConnect
                    onClicked: { libraries=0; root.probe(running===1 ? 3 : 1) }
                }
            }
            Row {
                anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 34
                spacing: 12
                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter; width: 14; height: 14; radius: 7
                    color: now ? positive : running===1 || blue===1 ? accent : "#85858f"
                }
                Text {
                    font.pixelSize: 22; color: secondary
                    text: (blue===1 ? "无线" : "有线") + (now ? " · 已连接" : running===1 || blue===1 ? " · 连接中…" : " · 就绪") +
                          (autoStart ? "   •   随车自启" : "")
                }
            }
        }
        Rectangle {
            visible: settings
            x: 32; y: 102; width: parent.width-64; height: 72; radius: 20; color: surface
            Repeater {
                model: 2
                Rectangle {
                    objectName: "tab"+index
                    width: (parent.width-12)/2; height: 62; radius: 16; x: 5+index*(width+2); y: 5
                    color: page===index+1 ? "#36363c" : tabTap.pressed ? "#28282d" : "transparent"
                    Text {
                        anchors.centerIn: parent; font.pixelSize: 25; font.bold: page===index+1
                        color: page===index+1 ? accent : "white"; text: index ? "诊断" : "常规"
                    }
                    MouseArea { id: tabTap; anchors.fill: parent; onClicked: page=index+1 }
                }
            }
        }
        Item {
            visible: big && page===1
            x: 32; y: 212; width: parent.width-64; height: parent.height-212
            Rectangle {
                width: parent.width; height: 100; radius: 24; color: surface
                Text { x: 26; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 28; color: "white"; text: "随车自动启动" }
                Rectangle {
                    objectName: "switch"
                    anchors.right: parent.right; anchors.rightMargin: 24; y: 22; width: 98; height: 56; radius: 28
                    color: autoStart ? "#30c85a" : "#525257"; opacity: libraries===1 ? 0.5 : 1
                    Rectangle { x: autoStart ? 46 : 4; y: 4; width: 48; height: 48; radius: 24; color: "white" }
                    MouseArea { anchors.fill: parent; anchors.margins: -18; enabled: libraries!==1; onClicked: root.probe(autoStart ? 8 : 7) }
                }
            }
            Text {
                objectName: "explain"
                x: 22; y: 120; width: parent.width-44; wrapMode: Text.WordWrap; font.pixelSize: 24; color: autoFailed ? warning : secondary
                text: autoFailed===2 ? "已自动关闭：连续两次随车启动未能打开界面，可重新开启再试。" :
                          autoFailed ? "设置未生效，请重启应用后再试。" :
                          autoStart ? "已启用：车辆启动约 1 分钟后自动就绪。如需停用，重启车机或在 U 盘放置 SensusCarPlay-off 空文件。" :
                                      "未启用：开启后接入 iPhone 将自动进入全屏 PolarPlay。"
            }
            Rectangle {
                x: 0; y: 260; width: parent.width; height: 156; radius: 24; color: surface
                Text { x: 26; y: 20; font.pixelSize: 26; color: "white"; text: "仪表盘视图" }
                Text { anchors.right: parent.right; anchors.rightMargin: 24; y: 24; font.pixelSize: 19; color: secondary; text: "长按播放键 2 秒切换" }
                Row {
                    x: 24; y: 74; width: parent.width-48; height: 60; spacing: 12
                    Repeater {
                        model: ["自动", "仅地图", "地图+音乐", "纯音乐"]
                        delegate: Rectangle {
                            width: (parent.width-36)/4; height: 60; radius: 16
                            color: dimMode===index ? "#2d2a20" : "#27272c"
                            border.color: dimMode===index ? accent : "transparent"
                            border.width: dimMode===index ? 2 : 0
                            Text { anchors.centerIn: parent; font.pixelSize: 21; font.bold: dimMode===index; color: dimMode===index ? accent : "white"; text: modelData }
                            MouseArea { anchors.fill: parent; onClicked: root.probe(11+index) }
                        }
                    }
                }
            }
            Text {
                x: 22; anchors.bottom: parent.bottom; anchors.bottomMargin: 40; width: parent.width-44
                wrapMode: Text.WordWrap; font.pixelSize: 20; color: secondary
                text: "PolarPlay · Sensus Edition "+root.version+"\n基于开源项目 LIVI 与 SensusCarPlay 定制 (GPL-3.0)"
            }
        }
        // ---- the test: how far it has come, and the reports
        Item {
            visible: big && page===2
            anchors.fill: parent
            Text {
                id: help; objectName: "testGuide"
                x: 36; y: 189; width: parent.width-(running===1 && !blue ? 160 : 72); height: 108; verticalAlignment: Text.AlignVCenter
                wrapMode: Text.WordWrap; font.pixelSize: 21; color: failed ? warning : secondary; text: words
            }
            Text {
                anchors.right: parent.right; anchors.rightMargin: 52; anchors.verticalCenter: help.verticalCenter
                font.pixelSize: 19; color: secondary; text: running===1 && !blue ? Math.floor(ms/1000)+" 秒" : ""
            }
            Rectangle {
                x: 32; y: 306; width: parent.width-64; height: 376; radius: 22; color: surface
            }
            Column {
                id: rowsList
                x: 54; y: 314; width: parent.width-108
                Repeater {
                    model: 9
                    Item {
                        width: parent.width; height: 40
                        Rectangle { width: parent.width; height: 1; visible: index>0; color: "#35353a" }
                        Text { anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 23; color: "white"; text: rows[index][0] }
                        Text {
                            objectName: "row"+index
                            anchors.verticalCenter: parent.verticalCenter; anchors.right: parent.right; font.pixelSize: 24
                            color: [secondary,positive,warning][rows[index][2]]; text: rows[index][1]
                        }
                    }
                }
            }
            Rectangle {
                objectName: "button4"
                anchors.bottom: parent.bottom; anchors.bottomMargin: 92; x: 32; width: (parent.width-76)/2; height: 66; radius: 18
                color: copying.pressed ? "#39393d" : surface
                Text {
                    anchors.centerIn: parent; font.pixelSize: 21; color: copying.enabled ? accent : "#85858f"
                    text: libraries===1 ? "导出中…" : "导出程序到 U 盘"
                }
                MouseArea { id: copying; anchors.fill: parent; enabled: running!==1 && blue!==1 && libraries!==1; onClicked: root.probe(6) }
            }
            Rectangle {
                objectName: "button5"
                anchors.bottom: parent.bottom; anchors.bottomMargin: 92; x: 44+width; width: (parent.width-76)/2; height: 66; radius: 18
                color: musicTap.pressed ? "#39393d" : surface
                Text { anchors.centerIn: parent; font.pixelSize: 21; color: !musicTap.enabled ? "#85858f" : oldMusic ? warning : accent; text: oldMusic ? "音乐通道：备用" : "音乐通道：原厂媒体" }
                MouseArea { id: musicTap; anchors.fill: parent; enabled: libraries!==1; onClicked: root.probe(oldMusic ? 9 : 10) }
            }
            Row {
                anchors.bottom: parent.bottom; anchors.bottomMargin: 16; x: 32; spacing: 12
                Repeater {
                    model: 4
                    Rectangle {
                        objectName: "button"+index
                        width: (pane.width-100)/4; height: 66; radius: 18
                        color: tap.pressed ? "#39393d" : index===2 && sure ? "#9d2226" : surface
                        Text {
                            anchors.centerIn: parent; font.pixelSize: 20
                            color: !tap.enabled ? "#85858f" : index===2 ? (sure ? "white" : "#ff716c") :
                                   (!index && running===1) || (index===3 && blue===1) ? "#ff716c" : accent
                            text: index===3 ? (blue===1 ? "停止测试" : "无线测试") : index===2 ? (sure ? "确认清除?" : ["清除数据","已清除","未完成"][wiped]) : index ? ["导出日志","已保存","无 U 盘","保存失败"][exported] : actionText
                        }
                        MouseArea { id: tap; anchors.fill: parent;
                            enabled: libraries!==1 && (index===3 ? running!==1 || blue===1 : blue!==1 && (index===2 ? running!==1 : index ? over || blue>1 : canConnect))
                            onClicked: {
                                if(index!==1) libraries=0;
                                if(index===3) root.probe(5);
                                else if(index!==2) root.probe(index ? 2 : running===1 ? 3 : 1);
                                else if(sure) { sure=0; root.probe(4) }
                                else sure=1;
                            }
                        }
                    }
                }
            }
        }
        // The host draws the phone's picture over this.
        Rectangle {
            objectName: "carplay"
            anchors.fill: parent; visible: !!playing && big; z: 1; color: "black"
            Text { anchors.centerIn: parent; font.pixelSize: 26; color: secondary; text: "正在加载 PolarPlay…" }
            // As Qt 5.1 has it. It says nothing of a finger that leaves while there are more than maximumTouchPoints,
            // so all of them are let in and the third is left out here.
            MultiPointTouchArea {
                id: finger; objectName: "fingers"
                anchors.fill: parent; enabled: !!full
                minimumTouchPoints: 1; maximumTouchPoints: 10
                property var slots: ({})                 // which of the two a touch is
                // One number for one finger: x, y, 1 down and 3 moves, and which of the two it is.
                function tell(points,bits) {
                    for(var i=0;i<points.length;i++) {
                        var p=points[i], id=p.pointId;
                        if(slots[id]===undefined) {
                            var used=0;
                            for(var k in slots) used|=1<<slots[k];
                            if(!bits || used===3) continue;
                            slots[id]=used&1;
                        }
                        var x=Math.max(0,Math.min(747,Math.floor(p.x*748/width))), y=Math.max(0,Math.min(855,Math.floor(p.y*856/height)));
                        root.probe(0x1000000+x+y*1024+bits*0x100000+slots[id]*0x800000);
                        if(!bits) delete slots[id];
                    }
                }
                onPressed: tell(touchPoints,1)
                onUpdated: tell(touchPoints,3)
                onReleased: tell(touchPoints,0)
                onCanceled: tell(touchPoints,0)
            }
        }
        // A touch anywhere in the tile opens the whole screen, nothing else.
        MouseArea { id: larger; anchors.fill: parent; z: 3; enabled: !full && !!nativeHost; onClicked: root.wantsFullScreen() }
    }
}
