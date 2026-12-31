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
    property int resizeEnabled: 0
    property int tileVideo: 0
    property int touchWide: 748
    property int videoWidth: 0
    property int videoHeight: 0
    property int videoY: 0
    property string version: "1.0.19-dim22"
    property int dimMode: 0
    property int dimScale: 2
    property int mainFps: 0
    property int mainDpi: 0
    property int darkMap: 0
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
    property int soundError: 0
    property int wiped: 0
    property int sure: 0
    property int libraries: 0
    property int libraryDone: 0
    property int libraryCount: 0
    property int libraryKept: 0
    property int libraryCopying: 0
    property string libraryGuide: libraries===1 ? (libraryCopying ? "正在保存到 U 盘" : "正在读取车机程序")+(libraryCount ? ": "+libraryDone+"/"+libraryCount : "")+"，请勿拔出 U 盘" :
        libraries===2 ? "已保存 "+libraryKept+"/"+libraryCount+" 个文件，现在可安全拔出 U 盘" :
        libraries===3 ? "未检测到 U 盘，请插入后重试" : "程序读取失败，请导出诊断日志查看原因"
    property int blue: 0
    property int blueStep: 0
    property int blueError: 0
    property int hotspot: 0
    property int knocks: 0
    property int far: 0
    property string blueGuide: "无线测试："+(blue===1 ?
        (now ? (mainPictures ? "已通过无线连接成功" : "已连接 iPhone，等待画面") : live ? "连接已断开，等待重连" : joined ? "已接入热点，请在手机确认 CarPlay" :
         blueStep<2 ? "启动中…" : blueStep===2 ? "请在 iPhone 开关一次蓝牙，若无反应请重新配对" :
         blueStep<7 ? "正在与 iPhone 握手…" :
         blueStep===7 ? (hotspot===2 || hotspot===3 ? "请打开车机 Wi-Fi 热点开关" : "正在准备车机热点…") :
         far>=4 ? "iPhone 已同意连接，请解锁等待" : far>=2 ? "已发现 iPhone，正在请求连接" : "请确认 iPhone 已连入车机热点") :
        (mainPictures ? "无线测试成功" : live ? "已连接但无画面" : joined ? "已连入热点但握手未完成" :
         blue===3 ? "测试异常中止" :
         blueStep<2 ? "服务受阻 ("+blueError+")" : blueStep===2 ? "未检测到 iPhone" :
         blueStep<5 ? "手机未接受连接" : blueStep===5 ? "认证未通过" :
         blueStep===6 ? "未请求 CarPlay" : blueStep===7 ? "未获取到热点" :
         knocks===1 ? "热点应答未回传" : far>=4 ? "同意连接但通道未通" : far>=2 ? "发现手机但未同意" : far===1 ? "热点有非 CarPlay 设备" : "热点无应答"))
    Timer { running: !!sure; interval: 5000; onTriggered: sure=0 }
    onRunningChanged: sure=0
    signal wantsFullScreen()
    signal probe(int what)
    property bool over: running>1
    property string guide: running===4 ? "服务启动失败，请重启车机或导出日志" :
        running===3 ? "连接服务异常中断，请导出日志排查" :
        running===2 ? (problem ? "接收服务未能启动" : live ? "连接已断开，可重新接入数据线" : joined ? "iPhone 握手未完成" : phone ? "已发现设备但未授权" : "未检测到 iPhone") :
        running===1 ? (step<2 ? "正在准备接收通道，请稍候…" :
                       now ? (mainError ? "画面显示异常，请导出诊断日志" : soundError ? "音频通道异常，正在重试…" : "CarPlay 已就绪") :
                       live ? "iPhone 已断开，重新插线即可恢复" :
                       joined ? "正在建立安全连接，请解锁 iPhone" :
                       phone ? "正在唤醒 CarPlay，请解锁 iPhone" :
                               "请解锁 iPhone 并接入白框 USB 接口") :
        "轻触「开启 VPlay」并接入 iPhone 数据线"
    function none(text) { return over ? text : "等待中" }
    function row(name,good,bad,yes,no) { return [name, good ? yes : bad ? no : none("未执行"), good ? 1 : bad ? 2 : 0] }
    property var rows: [
        row("车机防火墙", wall===1, wall, "已放行", "错误 "+(wall&65535)),
        row("接收服务", shownToPhone===1, shownToPhone || problem, "已广播", "错误 "+(problem || (shownToPhone&65535))),
        row("设备应答", asked>=200 && asked<300, asked, "已应答", asked===1 ? "无响应" : "已拒绝 "+asked),
        row("数据握手", joined, false, "已建立", ""),
        row("安全配对", verified===1, verified===2 || paired===2, "已通过", "未通过"),
        row("硬件鉴权", chip>0 && chip<65536, chip>=65536, "已认证", "未认证"),
        row("无损音频", sounded, false, soundKind===1 ? "媒体" : soundKind===2 ? "语音" : "已就绪", ""),
        row("中控全屏", mainPictures && !mainError, mainError, mainWidth+" × "+mainHeight+" · "+mainPictures, "错误 "+mainError),
        row("仪表投屏", mapDrawn && !mapDecoder && !mapDisplay, mapDecoder || mapDisplay, "已投屏 · "+mapDrawn, mapDisplay ? "显示错误 "+mapDisplay : "解码错误 "+(mapDecoder&65535))
    ]
    property int mapView: 0
    property int mapSide: 0
    property int mapEta: 1
    property int mapSize: 0
    property int mapZoom: 5
    property int autoStart: 0
    property int oldMusic: 0
    property int autoFailed: 0
    property bool big: !!full || !nativeHost
    property int page: 0                                 // 0 首页, 1 连接, 2 仪表, 3 画面, 4 诊断详情
    property bool settings: big && page>0
    onNowChanged: if(now) page=0
    property string words: libraries && running!==1 && blue!==1 ? libraryGuide : blue ? blueGuide : guide
    // Nordic Polestar / VPlay palette
    property color surface: "#18181b"
    property color surfaceAlt: "#222226"
    property color secondary: "#a6a6b0"
    property color accent: "#e5b84b"
    property color warning: "#ffb340"
    property color positive: "#42df80"
    property bool failed: running===3 || running===4 || (running===2 && !live) ||
                          !!mainError || blue===3 || libraries>=3
    property string headline: libraries && running!==1 && blue!==1 ?
                                  ["", "正在导出", "导出完成", "请接入 U 盘", "导出失败"][libraries] :
                              blue ? (blue===1 ? "无线测试中" : "测试已结束") :
                              running===1 ? (step<2 ? "系统就绪中" :
                                  now ? (mainError ? "画面异常" : "已连接") :
                                  live ? "已断开" : joined || phone ? "正在建立连接" : "请接入数据线") :
                              failed ? "未能连接" : running ? "已断开" : "连接 iPhone"
    property string actionText: running===1 ? "断开连接" : running ? "重新连接" : "开启 VPlay"
    property bool canConnect: libraries!==1 && blue!==1 && (running!==1 || step>1)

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
            visible: (!big && !tileVideo) || (big && (!now || !!mainError || page>0))
        }
        Rectangle {
            anchors.fill: parent
            visible: (!big && !tileVideo) || (big && (!now || !!mainError || page>0))
            gradient: Gradient {
                GradientStop { position: 0.0; color: settings ? "#ee09090b" : "#d809090b" }
                GradientStop { position: 0.45; color: settings ? "#e009090b" : "#6009090b" }
                GradientStop { position: 1.0; color: settings ? "#f209090b" : "#a809090b" }
            }
        }
        // Top bar in full-screen home & settings
        Item {
            visible: big && (!now || page>0)
            width: parent.width; height: 86; z: 2
            Rectangle {
                visible: page===4
                x: 24; y: 18; width: 112; height: 50; radius: 14; color: backTap.pressed ? "#323238" : surface
                Text { anchors.centerIn: parent; font.pixelSize: 22; color: accent; text: "← 返回" }
                MouseArea { id: backTap; anchors.fill: parent; onClicked: page=3 }
            }
            Image { x: 26; y: 17; source: "logo.png"; width: 52; height: 52; visible: !settings }
            Text {
                x: settings ? (page===4 ? 152 : 34) : 94; anchors.verticalCenter: parent.verticalCenter
                font.pixelSize: settings ? 36 : 30; font.bold: true; color: "white"
                text: page===4 ? "连接诊断" : settings ? "VPlay 设置" : "VPlay"
            }
            Item {
                objectName: "gear"
                visible: !now && !libraries && blue!==1
                anchors.right: parent.right; anchors.rightMargin: 12; width: 80; height: 80
                Rectangle {
                    anchors.centerIn: parent; width: 58; height: 58; radius: 16
                    color: gearTap.pressed ? "#323238" : "#1c1c20"
                    border.color: settings ? accent : "#303036"; border.width: 1
                }
                Image { anchors.centerIn: parent; source: settings ? "close.png" : "settings.png" }
                MouseArea { id: gearTap; anchors.fill: parent; onClicked: page = settings ? 0 : 1 }
            }
        }
        // Small tile view
        Item {
            visible: !big && !tileVideo
            anchors.fill: parent
            Text {
                visible: pane.height>300
                x: 32; y: 24; width: parent.width-64; horizontalAlignment: Text.AlignHCenter; font.pixelSize: 28
                font.bold: true; color: "white"; text: banner ? headline : "VPlay"
            }
            Text {
                objectName: "tileWords"
                visible: pane.height>240
                x: 40; y: pane.height>300 ? 72 : 28; width: parent.width-80; horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap; font.pixelSize: 23; color: failed ? warning : secondary; text: words
            }
            Rectangle {
                objectName: "wide"
                anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 84
                width: 340; height: 74; radius: 37
                color: larger.pressed ? "#2c2d33" : "#1c1d22"
                border.color: accent; border.width: 2
                Text { objectName: "wideText"; anchors.centerIn: parent; font.pixelSize: 26; font.bold: true; color: "white"; text: "全屏 VPlay" }
                MouseArea { id: larger; anchors.fill: parent; onClicked: root.wantsFullScreen() }
            }
            Row {
                z: 5
                anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 28
                spacing: 10
                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter; width: 12; height: 12; radius: 6
                    color: now ? positive : running===1 ? accent : "#85858f"
                }
                Text {
                    font.pixelSize: 21; color: secondary
                    text: (now ? "已连接" : running===1 ? "等待连接" : "未启动") + (autoStart ? " · 随车自启" : "")
                }
            }
        }
        // Live CarPlay tile (1.0.18+)
        Item {
            visible: !big && !!tileVideo
            anchors.fill: parent
            Rectangle { anchors.fill: parent; color: "black" }
            MultiPointTouchArea {
                objectName: "tileTouch"
                x: 0; y: videoY; width: parent.width; height: videoHeight
                maximumTouchPoints: 2
                touchPoints: [
                    TouchPoint { id: tileOne },
                    TouchPoint { id: tileTwo }
                ]
                function send(p,kind) {
                    if(!p.pressed && kind!==2) return;
                    var tx = Math.max(0, Math.min(touchWide-1, Math.round(p.x * touchWide / Math.max(1, width))));
                    var ty = Math.max(0, Math.min(483, Math.round(p.y * 484 / Math.max(1, height))));
                    root.probe(0x1000000 | tx | (ty<<10) | (kind<<20) | ((p===tileTwo?1:0)<<23));
                }
                onPressed: { for(var i=0;i<touchPoints.length;i++) send(touchPoints[i],1); }
                onUpdated: { for(var i=0;i<touchPoints.length;i++) send(touchPoints[i],3); }
                onReleased: { for(var i=0;i<touchPoints.length;i++) send(touchPoints[i],2); }
                onCanceled: { for(var i=0;i<touchPoints.length;i++) send(touchPoints[i],2); }
            }
        }
        // Full-screen Home (page === 0)
        Item {
            visible: big && !settings && !now
            anchors.fill: parent
            Text {
                id: heading
                anchors.horizontalCenter: parent.horizontalCenter; y: 150
                color: "white"; font.pixelSize: 48; font.bold: true; text: headline
            }
            Text {
                id: instructions; objectName: "words"
                anchors.horizontalCenter: parent.horizontalCenter; y: heading.y+heading.height+16
                width: parent.width-96; horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap; font.pixelSize: 26
                color: failed ? warning : secondary; text: words
            }
            Rectangle {
                id: connectButton; objectName: "connect"
                anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 96
                width: parent.width-140; height: 92; radius: 46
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
                anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 36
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
        // Settings 3-Tab Bar (page 1..3)
        Rectangle {
            visible: big && page>=1 && page<=3
            x: 32; y: 98; width: parent.width-64; height: 68; radius: 20; color: surface
            Repeater {
                model: ["连接", "仪表", "画面"]
                Rectangle {
                    objectName: "tab"+index
                    width: (parent.width-16)/3; height: 58; radius: 15; x: 6+index*(width+2); y: 5
                    color: page===index+1 ? "#303038" : tabTap.pressed ? "#26262c" : "transparent"
                    border.color: page===index+1 ? "#45454e" : "transparent"; border.width: 1
                    Text {
                        anchors.centerIn: parent; font.pixelSize: 24; font.bold: page===index+1
                        color: page===index+1 ? accent : "white"; text: modelData
                    }
                    MouseArea { id: tabTap; anchors.fill: parent; onClicked: page=index+1 }
                }
            }
        }
        // Tab 1: 连接
        Item {
            visible: big && page===1
            x: 32; y: 192; width: parent.width-64; height: parent.height-210
            Rectangle {
                x: 0; y: 0; width: parent.width; height: 96; radius: 22; color: surface
                Text { x: 24; y: 18; font.pixelSize: 26; color: "white"; text: "随车自动启动" }
                Text { x: 24; y: 54; font.pixelSize: 19; color: autoFailed ? warning : secondary; text: autoFailed ? "设置未生效，请重启后重试" : autoStart ? "启动约 1 分钟后自动就绪" : "开启后插线自动进入全屏 VPlay" }
                Rectangle {
                    objectName: "switch"
                    anchors.right: parent.right; anchors.rightMargin: 22; y: 20; width: 96; height: 56; radius: 28
                    color: autoStart ? "#30c85a" : "#525257"; opacity: libraries===1 ? 0.5 : 1
                    Rectangle { x: autoStart ? 44 : 4; y: 4; width: 48; height: 48; radius: 24; color: "white" }
                    MouseArea { anchors.fill: parent; anchors.margins: -14; enabled: libraries!==1; onClicked: root.probe(autoStart ? 8 : 7) }
                }
            }
            Rectangle {
                x: 0; y: 116; width: parent.width; height: 96; radius: 22; color: surface
                Text { x: 24; y: 18; font.pixelSize: 26; color: "white"; text: "主页实时小卡片" }
                Text { x: 24; y: 54; font.pixelSize: 19; color: secondary; text: running===1 ? "断开连接后可修改此项" : "在车机主页卡片内实时显示 CarPlay" }
                Rectangle {
                    anchors.right: parent.right; anchors.rightMargin: 22; y: 20; width: 96; height: 56; radius: 28
                    color: resizeEnabled ? "#30c85a" : "#525257"; opacity: running===1 ? 0.45 : 1
                    Rectangle { x: resizeEnabled ? 44 : 4; y: 4; width: 48; height: 48; radius: 24; color: "white" }
                    MouseArea { anchors.fill: parent; anchors.margins: -14; enabled: running!==1 && blue!==1; onClicked: root.probe(resizeEnabled ? 12 : 11) }
                }
            }
            Rectangle {
                x: 0; y: 232; width: parent.width; height: 124; radius: 22; color: surface
                Text { x: 24; y: 18; font.pixelSize: 25; color: "white"; text: "导航语音与混音" }
                Text { anchors.right: parent.right; anchors.rightMargin: 24; y: 22; font.pixelSize: 18; color: secondary; text: "重连生效" }
                Row {
                    x: 20; y: 62; width: parent.width-40; height: 48; spacing: 12
                    Repeater {
                        model: ["原厂混音 · 清晰", "备用通道"]
                        Rectangle {
                            width: (parent.width-12)/2; height: 48; radius: 14
                            color: (!oldMusic && index===0) || (oldMusic && index===1) ? "#2d2a20" : surfaceAlt
                            border.color: (!oldMusic && index===0) || (oldMusic && index===1) ? accent : "transparent"; border.width: 2
                            Text { anchors.centerIn: parent; font.pixelSize: 21; color: ((!oldMusic && index===0) || (oldMusic && index===1)) ? accent : "white"; text: modelData }
                            MouseArea { anchors.fill: parent; onClicked: root.probe(9+index) }
                        }
                    }
                }
            }
            Rectangle {
                objectName: "exportLogsGeneral"
                x: 0; y: 376; width: parent.width; height: 84; radius: 22; color: exportGenTap.pressed ? "#2c2d33" : surface
                Text { x: 24; anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 25; color: "white"; text: "诊断日志" }
                Text {
                    anchors.right: parent.right; anchors.rightMargin: 24; anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 22; font.bold: true
                    color: exported===1 ? positive : exported>1 && exported<4 ? warning : accent
                    text: ["导出到 U 盘", "已保存", "无 U 盘", "保存失败", "导出中…"][exported]
                }
                MouseArea { id: exportGenTap; anchors.fill: parent; enabled: libraries!==1; onClicked: root.probe(2) }
            }
        }
        // Tab 2: 仪表
        Item {
            visible: big && page===2
            x: 32; y: 192; width: parent.width-64; height: parent.height-210
            Rectangle {
                x: 0; y: 0; width: parent.width; height: 132; radius: 22; color: surface
                Text { x: 24; y: 18; font.pixelSize: 25; color: "white"; text: "仪表显示模式" }
                Text { anchors.right: parent.right; anchors.rightMargin: 24; y: 22; font.pixelSize: 18; color: secondary; text: "连按播放键 2 次切换" }
                Row {
                    x: 20; y: 66; width: parent.width-40; height: 50; spacing: 10
                    Repeater {
                        model: ["原生地图", "镜像音乐", "镜像地图"]
                        Rectangle {
                            width: (parent.width-20)/3; height: 50; radius: 14
                            color: dimMode===index ? "#2d2a20" : surfaceAlt
                            border.color: dimMode===index ? accent : "transparent"; border.width: 2
                            Text { anchors.centerIn: parent; font.pixelSize: 21; font.bold: dimMode===index; color: dimMode===index ? accent : "white"; text: modelData }
                            MouseArea { anchors.fill: parent; onClicked: root.probe(13+index) }
                        }
                    }
                }
            }
            Rectangle {
                x: 0; y: 148; width: parent.width; height: 132; radius: 22; color: surface
                Text { x: 24; y: 18; font.pixelSize: 25; color: "white"; text: "仪表地图元素" }
                Text { anchors.right: parent.right; anchors.rightMargin: 24; y: 22; font.pixelSize: 18; color: secondary; text: "重连生效" }
                Row {
                    x: 20; y: 66; width: parent.width-40; height: 50; spacing: 10
                    Repeater {
                        model: ["标准", "纯地图", "指引卡"]
                        Rectangle {
                            width: (parent.width-20)/3; height: 50; radius: 14
                            color: mapView===index ? "#2d2a20" : surfaceAlt
                            border.color: mapView===index ? accent : "transparent"; border.width: 2
                            Text { anchors.centerIn: parent; font.pixelSize: 21; font.bold: mapView===index; color: mapView===index ? accent : "white"; text: modelData }
                            MouseArea { anchors.fill: parent; onClicked: root.probe(0x100+index) }
                        }
                    }
                }
            }
            Rectangle {
                x: 0; y: 296; width: parent.width; height: 132; radius: 22; color: surface
                Text { x: 24; y: 18; font.pixelSize: 25; color: "white"; text: "仪表缩放" }
                Text { anchors.right: parent.right; anchors.rightMargin: 24; y: 22; font.pixelSize: 18; color: secondary; text: "适配圆盘边缘 · 实时生效" }
                Row {
                    x: 20; y: 66; width: parent.width-40; height: 50; spacing: 10
                    Repeater {
                        model: ["88%", "95%", "100%", "108%"]
                        Rectangle {
                            width: (parent.width-30)/4; height: 50; radius: 14
                            color: dimScale===index ? "#2d2a20" : surfaceAlt
                            border.color: dimScale===index ? accent : "transparent"; border.width: 2
                            Text { anchors.centerIn: parent; font.pixelSize: 21; font.bold: dimScale===index; color: dimScale===index ? accent : "white"; text: modelData }
                            MouseArea { anchors.fill: parent; onClicked: root.probe(20+index) }
                        }
                    }
                }
            }
            Rectangle {
                x: 0; y: 444; width: parent.width; height: 92; radius: 22; color: surface
                Text { x: 24; y: 16; font.pixelSize: 25; color: "white"; text: "强制深色地图" }
                Text { x: 24; y: 52; font.pixelSize: 18; color: secondary; text: "全天候暗夜地图风格 · 重连生效" }
                Rectangle {
                    anchors.right: parent.right; anchors.rightMargin: 22; y: 18; width: 96; height: 56; radius: 28
                    color: darkMap ? "#30c85a" : "#525257"
                    Rectangle { x: darkMap ? 44 : 4; y: 4; width: 48; height: 48; radius: 24; color: "white" }
                    MouseArea { anchors.fill: parent; anchors.margins: -14; onClicked: root.probe(darkMap ? 30 : 31) }
                }
            }
        }
        // Tab 3: 画面
        Item {
            visible: big && page===3
            x: 32; y: 192; width: parent.width-64; height: parent.height-210
            Rectangle {
                x: 0; y: 0; width: parent.width; height: 132; radius: 22; color: surface
                Text { x: 24; y: 18; font.pixelSize: 25; color: "white"; text: "主屏帧率" }
                Text { anchors.right: parent.right; anchors.rightMargin: 24; y: 22; font.pixelSize: 18; color: secondary; text: "推荐 30 / 60 FPS · 重连生效" }
                Row {
                    x: 20; y: 66; width: parent.width-40; height: 50; spacing: 10
                    Repeater {
                        model: ["30 FPS", "48 FPS", "60 FPS"]
                        Rectangle {
                            width: (parent.width-20)/3; height: 50; radius: 14
                            color: mainFps===index ? "#2d2a20" : surfaceAlt
                            border.color: mainFps===index ? accent : "transparent"; border.width: 2
                            Text { anchors.centerIn: parent; font.pixelSize: 21; font.bold: mainFps===index; color: mainFps===index ? accent : "white"; text: modelData }
                            MouseArea { anchors.fill: parent; onClicked: root.probe(24+index) }
                        }
                    }
                }
            }
            Rectangle {
                x: 0; y: 148; width: parent.width; height: 132; radius: 22; color: surface
                Text { x: 24; y: 18; font.pixelSize: 25; color: "white"; text: "CarPlay 双屏视野" }
                Text { anchors.right: parent.right; anchors.rightMargin: 24; y: 22; font.pixelSize: 18; color: secondary; text: "调整图标与地图密度 · 重连生效" }
                Row {
                    x: 20; y: 66; width: parent.width-40; height: 50; spacing: 10
                    Repeater {
                        model: ["标准", "大视野", "大字体"]
                        Rectangle {
                            width: (parent.width-20)/3; height: 50; radius: 14
                            color: mainDpi===index ? "#2d2a20" : surfaceAlt
                            border.color: mainDpi===index ? accent : "transparent"; border.width: 2
                            Text { anchors.centerIn: parent; font.pixelSize: 21; font.bold: mainDpi===index; color: mainDpi===index ? accent : "white"; text: modelData }
                            MouseArea { anchors.fill: parent; onClicked: root.probe(27+index) }
                        }
                    }
                }
            }
            Row {
                x: 0; y: 300; width: parent.width; height: 76; spacing: 14
                Rectangle {
                    width: (parent.width-14)/2; height: 76; radius: 20; color: diagBtn.pressed ? "#2c2d33" : surface
                    Text { anchors.centerIn: parent; font.pixelSize: 22; font.bold: true; color: accent; text: "连接诊断详情 →" }
                    MouseArea { id: diagBtn; anchors.fill: parent; onClicked: page=4 }
                }
                Rectangle {
                    objectName: "button4"
                    width: (parent.width-14)/2; height: 76; radius: 20; color: copying.pressed ? "#2c2d33" : surface
                    Text {
                        anchors.centerIn: parent; font.pixelSize: 21; color: copying.enabled ? "white" : "#85858f"
                        text: libraries===1 ? "导出中…" : "导出程序到 U 盘"
                    }
                    MouseArea { id: copying; anchors.fill: parent; enabled: running!==1 && blue!==1 && libraries!==1; onClicked: root.probe(6) }
                }
            }
            Text {
                x: 16; anchors.bottom: parent.bottom; anchors.bottomMargin: 14; width: parent.width-32
                wrapMode: Text.WordWrap; font.pixelSize: 19; color: secondary
                text: "VPlay · Sensus Edition "+root.version+"\n基于 SensusCarPlay 1.0.19 与 LIVI 深度定制 (GPL-3.0)"
            }
        }
        // Page 4: Diagnostics subpage
        Item {
            visible: big && page===4
            anchors.fill: parent
            Text {
                id: help; objectName: "testGuide"
                x: 34; y: 98; width: parent.width-(running===1 && !blue ? 150 : 68); height: 72; verticalAlignment: Text.AlignVCenter
                wrapMode: Text.WordWrap; font.pixelSize: 20; color: failed ? warning : secondary; text: words
            }
            Text {
                anchors.right: parent.right; anchors.rightMargin: 38; anchors.verticalCenter: help.verticalCenter
                font.pixelSize: 19; color: secondary; text: running===1 && !blue ? Math.floor(ms/1000)+" 秒" : ""
            }
            Rectangle { x: 32; y: 180; width: parent.width-64; height: 376; radius: 22; color: surface }
            Column {
                id: rowsList
                x: 54; y: 188; width: parent.width-108
                Repeater {
                    model: 9
                    Item {
                        width: parent.width; height: 40
                        Rectangle { width: parent.width; height: 1; visible: index>0; color: "#35353a" }
                        Text { anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 22; color: "white"; text: rows[index][0] }
                        Text {
                            objectName: "row"+index
                            anchors.verticalCenter: parent.verticalCenter; anchors.right: parent.right; font.pixelSize: 22
                            color: [secondary,positive,warning][rows[index][2]]; text: rows[index][1]
                        }
                    }
                }
            }
            Row {
                anchors.bottom: parent.bottom; anchors.bottomMargin: 24; x: 32; spacing: 12
                Repeater {
                    model: 4
                    Rectangle {
                        objectName: "button"+index
                        width: (pane.width-100)/4; height: 68; radius: 18
                        color: tap.pressed ? "#39393d" : index===2 && sure ? "#9d2226" : surface
                        Text {
                            anchors.centerIn: parent; font.pixelSize: 20
                            color: !tap.enabled ? "#85858f" : index===2 ? (sure ? "white" : "#ff716c") :
                                   (!index && running===1) || (index===3 && blue===1) ? "#ff716c" : accent
                            text: index===3 ? (blue===1 ? "停止测试" : "无线测试") : index===2 ? (sure ? "确认清除?" : ["清除数据","已清除","未完成"][wiped]) : index ? ["导出日志","已保存","无 U 盘","保存失败","导出中…"][exported] : actionText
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
        Rectangle {
            objectName: "carplay"
            anchors.fill: parent; visible: !!playing && big; z: 1; color: "black"
            Text { anchors.centerIn: parent; font.pixelSize: 26; color: secondary; text: "正在加载 VPlay…" }
            MultiPointTouchArea {
                objectName: "touch"
                anchors.fill: parent
                maximumTouchPoints: 2
                touchPoints: [
                    TouchPoint { id: one },
                    TouchPoint { id: two }
                ]
                function send(p,kind) {
                    if(!p.pressed && kind!==2) return;
                    var tx = Math.max(0, Math.min(touchWide-1, Math.round(p.x * touchWide / Math.max(1, width))));
                    var ty = Math.max(0, Math.min(855, Math.round(p.y * 856 / Math.max(1, height))));
                    root.probe(0x1000000 | tx | (ty<<10) | (kind<<20) | ((p===two?1:0)<<23));
                }
                onPressed: { for(var i=0;i<touchPoints.length;i++) send(touchPoints[i],1); }
                onUpdated: { for(var i=0;i<touchPoints.length;i++) send(touchPoints[i],3); }
                onReleased: { for(var i=0;i<touchPoints.length;i++) send(touchPoints[i],2); }
                onCanceled: { for(var i=0;i<touchPoints.length;i++) send(touchPoints[i],2); }
            }
        }
    }
}
