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
    property string version: "2.0-r3"
    property int mapView: 0
    property int mapSide: 1
    property int mapEta: 0
    property int mapZoom: 5
    property int mapSong: 1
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
    property string libraryGuide: libraries===1 ? (libraryCopying ? "正在导出至 U 盘" : "正在读取车载程序")+(libraryCount ? "（"+libraryDone+"/"+libraryCount+"）" : "")+"，请勿拔出 U 盘。" :
        libraries===2 ? "已保存 "+libraryKept+"/"+libraryCount+" 个文件，可安全移除 U 盘。" :
        libraries===3 ? "未检测到 U 盘，请接入后重试。" : "导出未能完成，请查看 U 盘诊断报告。"
    // CarPlay without a cable: 1 it works, 2 it is over, 3 it broke off. How far it came over Bluetooth;
    // the car's hotspot: 1 ready, 2 not told, 3 it does not go on; knocks: 1 our answer is lost, 2 the phone got through;
    // far: 1 a guest of the hotspot answers the radio, 2 the iPhone was found there, 4 it agreed to connect
    property int blue: 0
    property int blueStep: 0
    property int blueError: 0
    property int hotspot: 0
    property int knocks: 0
    property int far: 0
    property string blueGuide: "无线测试："+(blue===1 ?
        (now ? (mainPictures ? "已通过无线连接 CarPlay。" : "设备已连接，正在等待画面。") : live ? "设备已断开，正在等待重连。" : joined ? "设备已接入热点，请解锁并允许 CarPlay。" :
         blueStep<2 ? "正在启动。" : blueStep===2 ? "请在 iPhone 开关一次蓝牙；若仍无响应，请删除车机配对后重连。" :
         blueStep<7 ? "正在与 iPhone 通信，请稍候。" :
         blueStep===7 ? (hotspot===2 || hotspot===3 ? "请在车机设置中开启车载 Wi-Fi 热点。" : "正在准备车载热点。") :
         far>=4 ? "iPhone 已同意连接，请解锁屏幕。" : far>=2 ? "已在热点发现 iPhone，正在请求连接。" : "请确认 iPhone 已连入车载热点。") :
        (mainPictures ? "无线 CarPlay 测试成功。" : live ? "已连接但未收到画面。" : joined ? "已接入热点但未完成握手。" :
         blue===3 ? "测试意外中止。" :
         blueStep<2 ? "系统未允许启动（错误 "+blueError+"）。" : blueStep===2 ? "未检测到 iPhone。" :
         blueStep<5 ? "iPhone 未接受连接。" : blueStep===5 ? "鉴权签名未通过。" :
         blueStep===6 ? "iPhone 未发起 CarPlay 请求。" : blueStep===7 ? "未能获取车载热点。" :
         knocks===1 ? "热点应答未回传。" : far>=4 ? "iPhone 同意连接但未能建立通道。" : far>=2 ? "已在热点发现 iPhone 但未同意连接。" : far===1 ? "热点有其他设备应答，但非 CarPlay 设备。" : "热点内无设备应答。"))+(exported===1 ? " 报告已存至 U 盘。" : " 可在设置→诊断导出报告。")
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
        "请先移除数据线，轻触「开启 VPlay」后重新接入"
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
    property int navSplit: 0                             // separate RG Output track for nav prompts (opt-in)
    property int autoFailed: 0                           // 1 it could not be changed, 2 it went off by itself
    property bool big: !!full || !nativeHost
    onBigChanged: if(!big && page!==0) page=0
    property int page: 0                                 // 0 the first screen, 1 settings, 2 test
    onPageChanged: root.probe(page>0 ? 16 : 15)
    property bool settings: big && page>0
    onNowChanged: if(!now && page===0) page=0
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
    property string actionText: running===1 ? "断开连接" : running ? "重新连接" : "开启 VPlay"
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
            font.pixelSize: 36; font.bold: true; color: "white"; text: "VPlay"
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
            visible: !big || !now || !!mainError || page>0
            gradient: Gradient {
                GradientStop { position: 0.0; color: settings ? "#ee09090b" : "#cc09090b" }
                GradientStop { position: 0.35; color: settings ? "#d809090b" : "#2409090b" }
                GradientStop { position: 0.72; color: settings ? "#d809090b" : "#1809090b" }
                GradientStop { position: 1.0; color: settings ? "#ee09090b" : "#cc09090b" }
            }
        }
        Item {
            visible: big
            width: parent.width; height: 100
            Image { visible: !settings; x: 22; y: 10; width: 80; height: 80; source: "logo.png" }
            Text {
                x: settings ? 36 : 104; anchors.verticalCenter: parent.verticalCenter
                font.pixelSize: settings ? 40 : 28; font.bold: true; color: "white"
                text: settings ? "设置" : "VPlay"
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
                font.bold: true; color: "white"; text: banner ? headline : "VPlay"
            }
            Text {
                objectName: "tileWords"
                width: parent.width; horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap; maximumLineCount: 2; elide: Text.ElideRight
                font.pixelSize: 22; color: failed ? warning : secondary
                text: banner && now && !mainError && !blue ? "已连接 · 轻触进入全屏" :
                      running || blue || libraries ? words : "轻触进入全屏 CarPlay"
            }
            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 12
                Rectangle {
                    objectName: "wide"
                    width: (banner && now && !mainError && !blue) ? 236 : 340; height: 74; radius: 37
                    color: larger.pressed ? "#2c2d33" : "#1c1d22"
                    border.color: accent; border.width: 2
                    Text { objectName: "wideText"; anchors.centerIn: parent; font.pixelSize: 25; font.bold: true; color: "white"; text: (banner && now && !mainError && !blue) ? "进入 CarPlay" : "全屏 VPlay" }
                }
                Rectangle {
                    visible: banner && now && !mainError && !blue
                    width: 148; height: 74; radius: 37; z: 6
                    color: tileSetTap.pressed ? "#2c2d33" : surface
                    border.color: "#4a4a55"; border.width: 2
                    Text { anchors.centerIn: parent; font.pixelSize: 22; font.bold: true; color: accent; text: "VPlay 设置" }
                    MouseArea {
                        id: tileSetTap; anchors.fill: parent; z: 10
                        onClicked: { page=1; root.probe(16); root.wantsFullScreen() }
                    }
                }
            }
        }
        Item {
            visible: big && page===0
            anchors.fill: parent
            Text {
                id: heading
                anchors.horizontalCenter: parent.horizontalCenter; y: 126
                color: "white"; font.pixelSize: 48; font.bold: true; text: headline
            }
            Text {
                id: instructions; objectName: "words"
                anchors.horizontalCenter: parent.horizontalCenter; y: heading.y+heading.height+14
                width: parent.width-88; horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap; font.pixelSize: 26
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
                model: 3
                Rectangle {
                    objectName: "tab"+index
                    width: (parent.width-14)/3; height: 62; radius: 16; x: 5+index*(width+2); y: 5
                    color: page===index+1 ? "#36363c" : tabTap.pressed ? "#28282d" : "transparent"
                    Text {
                        anchors.centerIn: parent; font.pixelSize: 24; font.bold: page===index+1
                        color: page===index+1 ? accent : "white"; text: ["常规","仪表盘","诊断"][index]
                    }
                    MouseArea { id: tabTap; anchors.fill: parent; onClicked: page=index+1 }
                }
            }
        }
        Item {
            visible: big && page===1
            x: 32; y: 206; width: parent.width-64; height: parent.height-206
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
                                      "未启用：开启后接入 iPhone 将自动进入全屏 VPlay。"
            }
            Rectangle {
                objectName: "navSplitSwitch"
                x: 0; y: 244; width: parent.width; height: 92; radius: 24; color: surface
                Text { x: 26; y: 18; font.pixelSize: 25; color: "white"; text: "导航独立音轨" }
                Text { x: 26; y: 52; font.pixelSize: 18; color: secondary; text: "播歌时调媒体音量，报路口时单独调导航音量（可随时关闭）" }
                Rectangle {
                    anchors.right: parent.right; anchors.rightMargin: 24; y: 18; width: 98; height: 56; radius: 28
                    color: navSplit ? "#30c85a" : "#525257"; opacity: libraries===1 ? 0.5 : 1
                    Rectangle { x: navSplit ? 46 : 4; y: 4; width: 48; height: 48; radius: 24; color: "white" }
                    MouseArea { anchors.fill: parent; anchors.margins: -12; enabled: libraries!==1; onClicked: root.probe(navSplit ? 18 : 17) }
                }
            }
            Rectangle {
                objectName: "exportLogsGeneral"
                x: 0; y: 356; width: parent.width; height: 84; radius: 24; color: exportGenTap.pressed ? "#2c2d33" : surface
                Text {
                    x: 26; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 25; color: "white"
                    text: "诊断日志"
                }
                Text {
                    anchors.right: parent.right; anchors.rightMargin: 26; anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 23; font.bold: true
                    color: exported===1 ? positive : exported>1 ? warning : accent
                    text: ["导出到 U 盘", "已保存", "无 U 盘", "保存失败"][exported]
                }
                MouseArea { id: exportGenTap; anchors.fill: parent; enabled: libraries!==1; onClicked: root.probe(2) }
            }
            Text {
                x: 22; anchors.bottom: parent.bottom; anchors.bottomMargin: 24; width: parent.width-44
                wrapMode: Text.WordWrap; font.pixelSize: 20; color: secondary
                text: "VPlay · Sensus Edition "+root.version+"\n基于开源项目 LIVI 与 SensusCarPlay 定制 (GPL-3.0)"
            }
        }
        Item {
            visible: big && page===2
            x: 32; y: 194; width: parent.width-64; height: parent.height-194
            Column {
                width: parent.width; spacing: 10
                Repeater {
                    model: 2
                    Rectangle {
                        id: choice
                        property int setting: [0,1][index]
                        property int chosen: [mapView,mapSide][index]
                        property var words: [["地图+指引","仅地图","仅指引"],["自动","居左","居右","居顶"]][index]
                        property bool can: libraries!==1 && (index!==1 || mapView===0)
                        width: parent.width; height: 108; radius: 22; color: surface; opacity: can ? 1 : 0.5
                        Text { x: 24; y: 8; font.pixelSize: 24; color: "white"; text: ["显示内容","转向框位置"][index] }
                        Repeater {
                            model: choice.words.length
                            Rectangle {
                                objectName: "map"+choice.setting+index
                                width: (choice.width-20-(choice.words.length-1)*8)/choice.words.length; height: 54; radius: 16
                                x: 10+index*(width+8); y: 44
                                color: choice.chosen===index ? "#076bdf" : pick.pressed ? "#39393d" : "#2c2c30"
                                Text { anchors.centerIn: parent; width: parent.width-16; horizontalAlignment: Text.AlignHCenter; fontSizeMode: Text.HorizontalFit; minimumPixelSize: 14; font.pixelSize: 22; font.bold: choice.chosen===index; color: "white"; text: choice.words[index] }
                                MouseArea { id: pick; anchors.fill: parent; enabled: choice.can; onClicked: root.probe(256+choice.setting*16+index) }
                            }
                        }
                    }
                }
                Rectangle {
                    objectName: "mapZoom"
                    width: parent.width; height: 74; radius: 22; color: surface; opacity: libraries===1 ? 0.5 : 1
                    Text { x: 24; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 24; color: "white"; text: "地图视野缩放" }
                    Text {
                        objectName: "zoomWords"
                        anchors.right: parent.right; anchors.rightMargin: 104; width: 190; horizontalAlignment: Text.AlignHCenter; fontSizeMode: Text.HorizontalFit; minimumPixelSize: 14
                        anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 22; color: mapZoom===5 ? secondary : "white"
                        text: mapZoom===5 ? "标准" : mapZoom<5 ? "拉远 "+(5-mapZoom)+" 级" : "拉近 "+(mapZoom-5)+" 级"
                    }
                    Repeater {
                        model: 2
                        Rectangle {
                            objectName: "zoom"+index
                            width: 84; height: 54; radius: 18; y: 10; x: index ? parent.width-width-10 : parent.width-398
                            color: zoomTap.pressed ? "#39393d" : "#2c2c30"
                            Text { anchors.centerIn: parent; font.pixelSize: 36; color: zoomTap.enabled ? "white" : "#85858f"; text: index ? "+" : "−" }
                            MouseArea { id: zoomTap; anchors.fill: parent; enabled: libraries!==1 && (index ? mapZoom<10 : mapZoom>0); onClicked: root.probe(256+4*16+mapZoom+(index ? 1 : -1)) }
                        }
                    }
                }
                Rectangle {
                    objectName: "mapEta"
                    width: parent.width; height: 74; radius: 22; color: surface; opacity: libraries===1 ? 0.5 : 1
                    Text { x: 24; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 24; color: "white"; text: "到达时间" }
                    Rectangle {
                        anchors.right: parent.right; anchors.rightMargin: 24; y: 9; width: 98; height: 56; radius: 28
                        color: mapEta ? positive : "#525257"
                        Rectangle { x: mapEta ? 46 : 4; y: 4; width: 48; height: 48; radius: 24; color: "white" }
                    }
                    MouseArea { anchors.fill: parent; enabled: libraries!==1; onClicked: root.probe(256+2*16+(mapEta ? 0 : 1)) }
                }
                Rectangle {
                    objectName: "mapSong"
                    width: parent.width; height: 74; radius: 22; color: surface; opacity: libraries===1 ? 0.5 : 1
                    Text { x: 24; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 24; color: "white"; text: "底部歌曲显示" }
                    Repeater {
                        model: [3,0,1]
                        Rectangle {
                            objectName: "map5"+modelData
                            width: 126; height: 54; radius: 16; y: 10; x: parent.width-10-(3-index)*width-(2-index)*8
                            color: mapSong===modelData ? "#076bdf" : songTap.pressed ? "#39393d" : "#2c2c30"
                            Text { anchors.centerIn: parent; width: parent.width-12; horizontalAlignment: Text.AlignHCenter; fontSizeMode: Text.HorizontalFit; minimumPixelSize: 14; font.pixelSize: 22; font.bold: mapSong===modelData; color: "white"; text: ["关闭","切歌提示","常驻"][index] }
                            MouseArea { id: songTap; anchors.fill: parent; enabled: libraries!==1; onClicked: root.probe(256+5*16+modelData) }
                        }
                    }
                }
                Text {
                    objectName: "mapWords"
                    x: 24; width: parent.width-48; wrapMode: Text.WordWrap; font.pixelSize: 19; color: secondary
                    text: "分辨率锁定 1200×900（高清晰小箭头）。已连接 CarPlay 时修改以上选项均实时生效（Waze 不支持缩放）。"
                }
            }
        }
        // ---- the test: how far it has come, and the reports
        Item {
            visible: big && page===3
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
                            enabled: libraries!==1 && (index===3 ? running!==1 || blue===1 : blue!==1 && (index===2 ? running!==1 : index===1 ? true : canConnect))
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
            anchors.fill: parent; visible: !!playing && big && page===0; z: 1; color: "black"
            Text { anchors.centerIn: parent; font.pixelSize: 26; color: secondary; text: "正在加载 VPlay…" }
            // As Qt 5.1 has it. It says nothing of a finger that leaves while there are more than maximumTouchPoints,
            // so all of them are let in and the third is left out here.
            MultiPointTouchArea {
                id: finger; objectName: "fingers"
                anchors.fill: parent; enabled: !!full && page===0
                minimumTouchPoints: 1; maximumTouchPoints: 10
                property var slots: ({})                 // which of the two a touch is
                // One number for one finger: x, y, 1 down and 3 moves, and which of the two it is.
                function tell(points,bits) {
                    if(bits===1 && points.length>=3) { slots=({}); page=1; root.probe(16); return; }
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
        onVisibleChanged: {}
        // A touch anywhere in the tile opens the whole screen, nothing else.
        MouseArea { id: larger; anchors.fill: parent; z: 3; enabled: !full && !!nativeHost; onClicked: root.wantsFullScreen() }
    }
}
