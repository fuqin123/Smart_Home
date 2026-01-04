import QtQuick 2.0
import QtQuick.Controls 2.0
import App 1.0
Rectangle{
    width:300
    height: 80
    color: "transparent"
    // 公共信息
    property string title: ""
    property string value: ""
    Column{
        spacing:10
        Text{
            text: title
            color: "black"
            font.pixelSize: 20
        }
        Rectangle{
            width:300
            height: 40
            radius:10
            border.color: "#e0e0e0"; border.width: 1.5
            color: "transparent"
            Text{
                text: value
                font.pixelSize: 20
            }
        }
    }
}
