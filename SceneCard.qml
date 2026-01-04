import QtQuick 2.0
import QtQuick.Controls 2.0
import App 1.0
Button{
    id:sceneCard
    width: 200
    height: 60
    property alias iconSource: iconImg.source
    property alias colorbtn: backbtn.color
    property string scenctext: ""
    property string roomName: ""
    // 每一项对应的map
    property var scenestatus: ({})
    //property string  statusText: ""
    property string offstext: "未启用"
    property string ontext: "已启用"
    // 按下的时候状态进行更改
    onPressed: {
        //console.log("scenestatus:", scenestatus)
        if (pressed) {
            sceneCard.scenestatus.isOn = !sceneCard.scenestatus.isOn
            sceneCard.scenestatus.statusText = sceneCard.scenestatus.isOn ? ontext : offstext
        }
    }
    // 释放时进行状态更改
    onReleased:{
        //scenestatus["isOn"] = isOn
        // 发送场景状态到后端
        //console.log("scenestatus.isOn:", sceneCard.scenestatus.isOn, sceneCard.scenestatus.statusText)
        GlobalData.updateDevicedata(roomName, scenestatus)
    }

    background: Rectangle{
        id:backbtn
        radius: 30
    }
    Image {
        id: iconImg
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.topMargin: 10
        anchors.leftMargin: 20
        height: 40
        width: 40
    }
    Text{
        anchors.left: iconImg.right
        anchors.leftMargin: 10
        anchors.top: parent.top
        anchors.topMargin: 15
        text:scenctext
    }
    Rectangle{
        id:statusicon
        anchors.left: iconImg.right
        anchors.leftMargin: 10
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 15
        width: 4
        height: 4
        radius: 2
        color: sceneCard.scenestatus.isOn ? '#1def67' : "#6E707D"
    }

    Text{
        text:sceneCard.scenestatus.statusText
        anchors.left: statusicon.right
        anchors.leftMargin: 10
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 13
        font.pixelSize: 10
    }
}
