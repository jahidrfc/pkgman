//@Working_Group
/>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import Qt.labs.qmlmodels
import QtQuick.Controls.Material.impl
import QtQuick.Templates as T
import QtQuick.Controls.impl



ApplicationWindow {
    id: windowRoot
    width: 640
    height: 480
    minimumWidth: 640
    minimumHeight: 480
    visible: true
    title: qsTr("Hello World")
    
    ColumnLayout {
        spacing: 10
        Layout.fillWidth: true
        Layout.fillHeight: true
        width: parent.width
        height: parent.height
        anchors.fill: parent
        Layout.alignment: Qt.AlignCenter
        
        Rectangle {
            Layout.alignment: Qt.AlignCenter
            width: 600
            height: 88
            color: Material.color(Material.LightGreen)
            
            border.color: Material.color(Material.Pink)
            border.width: 2
            radius: Material.ExtraSmallScale
            
            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.alignment: Qt.AlignCenter
                
                Rectangle {
                    width: 48 + 16
                    height: 88
                    Layout.alignment: Qt.AlignCenter
                    color: Material.color(Material.Blue)
                    
                    Rectangle {
                        width: 48
                        height: 48
                        anchors.centerIn: parent
                        color: Material.color(Material.Grey)
                        radius: Material.FullScale
                        
                        Image {
                            anchors.centerIn: parent
                            id: name
                            source: "file:C:/Users/admin/Downloads/package_2_FILL0_wght400_GRAD0_opsz24.svg"
                        }
                    }
                    
                }
                
                ColumnLayout {
                    height: parent.height
                    Layout.alignment: Qt.AlignCenter
                    spacing: 16
                    
                    Rectangle {
                        width: 300
                        Text {
                            text: qsTr("web3-nodash")
                        }
                    }
                    
                    Rectangle {
                        width: 300
                        
                        Text {
                            text: qsTr("^3.2.1")
                        }
                    }
                }
                
                Rectangle {
                    width: 48 + 16
                    height: 88
                    Layout.alignment: Qt.AlignCenter
                    
                    Image {
                        anchors.centerIn: parent
                        source: "file:C:/Users/admin/Downloads/developer_board_FILL0_wght400_GRAD0_opsz24.svg"
                    }
                }
                
                Rectangle {
                    width: 48 + 16
                    height: 88
                    
                    Layout.alignment: Qt.AlignCenter
                    
                    Image {
                        anchors.centerIn: parent
                        source: "file:C:/Users/admin/Downloads/check_circle_FILL1_wght400_GRAD0_opsz24.svg"
                    }
                }
                
                Rectangle {
                    width: 48 + 16
                    height: 88
                    
                    Layout.alignment: Qt.AlignCenter
                    
                    Image {
                        anchors.centerIn: parent
                        source: "file:C:/Users/admin/Downloads/link_FILL0_wght400_GRAD0_opsz24.svg"
                    }
                }
                
            }
        }
        
        
        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
        }
    }
    
}


//@Working_Group
/>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import Qt.labs.qmlmodels
import QtQuick.Controls.Material.impl

// import QtQuick.Controls

// ApplicationWindow {


ApplicationWindow {
    id: windowRoot
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")
    // Material.theme: Material.Light
    // Material.accent: Material.Orange
    // Material.primary: Material.Orange

    property var tableModel: TableModel {
        TableModelColumn { display: "CXX"}
        TableModelColumn { display: "name" }
        TableModelColumn { display: "color" }

        rows: [
            {
                "CXX": "CXX",
                "name": "cat",
                "color": "black"
            },
            {
                "CXX": "CXX",
                "name": "dog",
                "color": "brown"
            },
            {
                "CXX": "CXX",
                "name": "bird",
                "color": "white"
            }
        ]
    }

    property var headerModel: ListModel {
        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }        ListElement { name: "CXX"; icon: "" }
        ListElement { name: "Name"; icon: "qrc:/images/abc.svg" }
        ListElement { name: "Color"; icon: "qrc:/images/abc.svg" }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        RowLayout {
            spacing: 8
            // anchors.centerIn: parent
            Layout.alignment: Qt.AlignCenter
            Button {
                icon.name: "Open"
                icon.source: "qrc:/images/abc.svg"
                display: AbstractButton.IconOnly
                Material.roundedScale: Material.SmallScale
                // Material.accent: Material.color(Material.Orange)
                // Material.background: Material.Orange
                // Material.foreground: Material.Black
                // Material.theme: Material.Light
                // Material.accent: Material.Orange
                // Material.primary: Material.Orange
                Material.foreground: "#FFA531"
                Material.background: "#FFFFFF"
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                }
            }
            // TextEdit {
            //     text: "C://Users/project/AProj/package.json"
            // }
            TextField {
                placeholderText: "Path Folder"
                text: "Hello, World!"
                font.pixelSize: 20
                color: "blue"
                focus: true
            }

            // TextInput {
            //     text: "Hello, World!"
            //     font.pixelSize: 20
            //     color: "blue"
            //     focus: true
            // }
        }

        ColumnLayout {
            Layout.alignment: Qt.AlignCenter
            Layout.fillWidth: parent
            Layout.fillHeight: parent
            anchors.centerIn: parent
            Rectangle {
                Layout.alignment: Qt.AlignCenter
                Layout.fillWidth: parent
                Layout.fillHeight: parent
                anchors.centerIn: parent
                // The background color will show through the cell
                // spacing, and therefore become the grid line color.
                // color: Qt.styleHints.appearance === Qt.Light ? palette.mid : palette.midlight

                HorizontalHeaderView {
                    id: horizontalHeader
                    anchors.left: tableView.left
                    anchors.top: parent.top
                    syncView: tableView
                    clip: true
                    model: headerModel
                    boundsBehavior: Flickable.StopAtBounds
                    resizableColumns: false
                    resizableRows: false

                    // resizable: false


                    // delegate
                    delegate: ItemDelegate {

                        contentItem: Rectangle {

                            // IconImage {
                            //     source: model.icon
                            // }
                            color: "lightblue"

                            Text {
                                visible: model.name !== "CXX"
                                text: model.name
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                anchors.centerIn: parent
                            }



                            CheckBox {
                                visible: model.name === "CXX"
                                anchors.centerIn: parent
                            }


                        }

                        // width: tableView.columnWidth(styleData.column)
                        // height: horizontalHeader.height
                    }

                    // TableModel: TableModel
                }

                VerticalHeaderView {
                    id: verticalHeader
                    anchors.top: tableView.top
                    anchors.left: parent.left
                    syncView: tableView
                    clip: true
                    boundsBehavior: Flickable.StopAtBounds
                    resizableColumns: false
                    resizableRows: false


                    delegate:
                        CheckBox {
                    }
                    // }
                }


                ListView {
                    width: 180; height: 200
                    boundsBehavior: Flickable.StopAtBounds

                    Component {
                        id: contactsDelegate
                        Rectangle {
                            id: wrapper
                            width: 180
                            height: contactInfo.height
                            color: ListView.isCurrentItem ? "black" : "red"
                            Text {
                                id: contactInfo
                                text: model.name
                                color: wrapper.ListView.isCurrentItem ? "red" : "black"
                            }
                        }
                    }

                    model: headerModel
                    delegate: contactsDelegate
                    focus: true
                    // ScrollBar.vertical: ScrollBar {
                    //            background: Rectangle { color: "red" }
                    //            contentItem: Rectangle { implicitWidth: 10; implicitHeight: 10; color: "blue" }
                    //        }
                    ScrollBar.vertical: ScrollBar {
                        id: scrollBar
                        parent: scrollView.parent
                        policy: ScrollBar.AlwaysOn
                        x: scrollView.mirrored ? 0 : scrollView.width - width
                        y: scrollView.topPadding
                        height: scrollView.availableHeight
                        active: scrollView.ScrollBar.horizontal.active
                        contentItem: Rectangle {
                            implicitWidth: 6
                            implicitHeight: 100
                            radius: width/2
                            color: scrollBar.pressed ? "orange" : "green"
                        }
                    }
                }

                // TableView {
                //     id: tableView
                //     anchors.left: verticalHeader.right
                //     anchors.top: horizontalHeader.bottom
                //     anchors.right: parent.right
                //     anchors.bottom: parent.bottom
                //     clip: true
                //     resizableColumns: false
                //     resizableRows: false

                //     columnSpacing: 2
                //     rowSpacing: 4

                //     model: tableModel
                //     boundsBehavior: Flickable.StopAtBounds
                //     // interactive: false


                //     // delegate: DelegateChooser
                //     delegate: Rectangle {
                //         implicitWidth: 100
                //         implicitHeight: 20
                //         color: Material.color(Material.Orange)

                //         Material.accent: Material.Orange
                //         Material.foreground: Material.Orange
                //         Material.background: Material.Orange

                //         Label {
                //             // color: Material.Orange
                //             // Material.accent: Material.Red
                //             visible: model.display !== "CXX"
                //             Material.foreground: Material.Blue
                //             // Material.background: Material.Orange

                //             text: model.display
                //             horizontalAlignment: Text.AlignHCenter
                //             verticalAlignment: Text.AlignVCenter
                //             anchors.centerIn: parent
                //         }


                //         CheckBox {
                //             visible: model.display === "CXX"
                //             anchors.centerIn: parent
                //         }
                //     }
                // }
                // delegate: DelegateChooser {
                //     Switc
                // }
            }
        }

        // RowLayout {
        //     width: 100
        //     height: 200
        //     Layout.alignment: Qt.AlignCenter
        //     Layout.fillWidth: parent
        //     Layout.fillHeight: parent
        //     anchors.centerIn: parent

        //     // Button {
        //     //     text: "Major"
        //     //     radius
        //     // }

        //     // Button {
        //     //     text: "Minor"
        //     // }

        //     // Button {
        //     //     text: "Patch"
        //     // }

        //     Row {
        //         spacing: -1
        //         ButtonGroup { id: buttonGroup }

        //         Button {
        //             id: button1
        //             text: "Button 1"
        //             checkable: true
        //             ButtonGroup.group: buttonGroup
        //             background: Rectangle {
        //                 color: button1.checked ? "lightblue" : "white"
        //                 border.color: "black"
        //                 border.width: 1
        //                 radius: button1.checked ? 8 : 0
        //             }
        //         }

        //         Button {
        //             id: button2
        //             text: "Button 2"
        //             checkable: true
        //             ButtonGroup.group: buttonGroup
        //             background: Rectangle {
        //                 color: button2.checked ? "lightblue" : "white"
        //                 border.color: "black"
        //                 border.width: 1
        //             }
        //         }

        //         Button {
        //             id: button3
        //             text: "Button 3"
        //             checkable: true
        //             ButtonGroup.group: buttonGroup
        //             background: Rectangle {
        //                 color: button3.checked ? "lightblue" : "white"
        //                 border.color: "black"
        //                 border.width: 1
        //                 radius: button3.checked ? 8 : 0
        //             }
        //         }
        //     }

        // }
        RowLayout {
            visible: true
            width: 100
            height: 200
            Layout.alignment: Qt.AlignCenter
            Layout.fillWidth: parent
            // Layout.fillHeight: parent
            anchors.centerIn: parent

            Material.background: Material.Blue

            Rectangle {
                width: 100
                height: 200
                Material.background: Material.Blue
                Material.foreground: Material.Blue
                Material.accent: Material.Blue
                // Material.backgroundColor: Material.Blue

                Layout.alignment: Qt.AlignCenter
                Layout.fillWidth: parent
                Layout.fillHeight: parent
                anchors.centerIn: parent

                Button {
                    text: "Hello"
                }
            }
        }



        //     anchors.fill: parent
        //     spacing: 10

        //     Rectangle {
        //         Layout.fillWidth: true
        //         Layout.fillHeight: true
        //         color: "red"
        //     }

        //     Rectangle {
        //         Layout.fillWidth: true
        //         Layout.fillHeight: true
        //         color: "blue"
        //     }
        // }
        // Row {
        //     spacing: 32
        //     anchors.centerIn: parent
        //     Button {
        //         icon.name: "Open"
        //         icon.source: "qrc/images/abc.svg"
        //     }
        //     TextEdit {
        //         text: "C://Users/project/AProj/package.json"
        //     }
        // }
        // Row {
        //     TableView {

        //     }
        //     ProgressBar {

        //     }
        // }
        // Row {
        //     Label {
        //         text: "Run Command"
        //     }

        //     TextEdit {
        //         // PlaceholderText: "npm i"
        //     }
        // }

        // Row {
        //     Button {
        //         text: "Major"
        //     }

        //     Button {
        //         text: "Minor"
        //     }

        //     Button {
        //         text: "Patch"
        //     }

        //     Button {
        //         text: "Proceed"
        //     }
        // }
    }
}
// }

// ApplicationWindow {
//     width: 640
//     height: 480
//     visible: true
//     title: qsTr("Hello World")
// }
