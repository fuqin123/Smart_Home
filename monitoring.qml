import QtQuick 2.12
import QtQuick.Window 2.12
import QtQuick.Controls 2.12
import QtMultimedia 5.12
import App 1.0
Rectangle {
    anchors.fill: parent
    color: "#F1F8FD"

    Rectangle {
        width: parent.width
        height: 60
        color: "transparent"
        Text {
            id: statusText
            text: "监控"
            font.bold: true
            color: "black"
            font.pixelSize: 40
            anchors { left: parent.left; top: parent.top; margins: 20 }
        }
    }
    // 摄像头显示区域
    MediaPlayer {
        id: gstCamera
        source: "gst-pipeline:v4l2src device=/dev/video1 !" +
                "video/x-raw,width=320,height=240,framerate=25/1 !" +
                "videoconvert ! fbdevsink"
        autoPlay: true
        onError: {
            console.error("监控错误:", errorString)
            statusText.text = "错误: " + errorString
        }
        onPlaybackStateChanged: {
            if (playbackState === MediaPlayer.PlayingState) {
                statusText.text = "监控运行中"
            }
        }
    }

    VideoOutput {
        anchors.fill: parent
        source: gstCamera
        fillMode: VideoOutput.PreserveAspectFit
    }
    
    // 控制区域

    // 天气
        Rectangle {
        id: weatherarea
        width: parent.width -40
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.bottomMargin: 40
        anchors.leftMargin: 20
        height: 80
        radius: 18
        color: "#ffffff"
        border.color: "#e0e0e0"; border.width: 1.5
        // 从 C++ 注册的单例对象
        property var weather: WeatherHelper.weather
        property var notice: WeatherHelper.notice
        property var area: WeatherHelper.area
        property var quality: WeatherHelper.quality

        Row {
            anchors.left: parent.left; anchors.top: parent.top
            anchors.margins: 12; spacing: 15

            /* 图标 */
            //Text { font.pixelSize: 40; text: "qrc:/icon/tianqi.svg" }
            Image {
                id: iconImg
                height: 50
                width: 50
                source: "qrc:/icon/tianqi.svg"
            }
            /* 温度+描述 */
            Column {
                spacing: 2
                Text { font.pixelSize: 24; font.bold: true; text: weatherarea.weather}
                Text { font.pixelSize: 12; color: "#666666"; text: "空气质量：" + weatherarea.quality + " " + weatherarea.notice }
            }

            //Item { width: parent.width - weatherCol.width - iconCol.width - 40; height: 1 }

            /* 右侧 位置+时间 */
            Column {
                id: weatherCol
                spacing: 2
                Text { font.pixelSize: 12; color: "#666666"; text: weatherarea.area }
                //Text { font.pixelSize: 10; color: "#9aa0a6"; text: "更新 09:30" }
            }
        }
    }
}
