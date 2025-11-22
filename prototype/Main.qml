import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import Qt.labs.qmlmodels
import QtQuick.Controls.Material.impl
import QtQuick.Templates as T
import QtQuick.Controls.impl
import Qt.labs.platform
import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material.impl
// import QtGraphicalEffects
// import Qt5Compat.GraphicalEffects

ApplicationWindow {
    id: windowRoot
    width: 640
    height: 480
    minimumWidth: 640
    minimumHeight: 480
    visible: true
    title: qsTr("Hello World")
    // color: "#030D1F"
    // opacity: 0.9

    property list<string> dep_list: [
        "file:F:/Users/admin/Downloads/IconPacked/deployed_code_FILL0_wght400_GRAD0_opsz24.svg",
        "file:F:/Users/admin/Downloads/IconPacked/developer_board_FILL0_wght400_GRAD0_opsz24.svg",
        "file:F:/Users/admin/Downloads/IconPacked/account_tree_FILL0_wght400_GRAD0_opsz24.svg",
        "file:F:/Users/admin/Downloads/IconPacked/extension_FILL0_wght400_GRAD0_opsz24.svg"
    ]

    property list<string> status_list: [
        "file:F:/Users/admin/Downloads/IconPacked/cached_FILL0_wght400_GRAD0_opsz24.svg",
        "file:F:/Users/admin/Downloads/IconPacked/warning_FILL0_wght400_GRAD0_opsz24.svg",
        "file:F:/Users/admin/Downloads/IconPacked/sync_problem_FILL0_wght400_GRAD0_opsz24.svg",
        "file:F:/Users/admin/Downloads/IconPacked/ac_unit_FILL0_wght400_GRAD0_opsz24.svg",
        "file:F:/Users/admin/Downloads/IconPacked/check_circle_FILL0_wght400_GRAD0_opsz24.svg"
    ]

    Column {
        anchors.centerIn: parent

        // ColumnLayout {
        //     RadioButton {
        //         checked: true
        //         text: qsTr("First")
        //     }
        //     RadioButton {
        //         text: qsTr("Second")
        //     }
        //     RadioButton {
        //         text: qsTr("Third")
        //         Material.accent: "blue"
        //     }
        // }
        BusyIndicator {
            running: true
            Material.accent: "blue"
            // height: 10
        }
        RoundButton {
            flat: true
            width: 400
            height: 400
            Text {
            text: "C"
            }
            radius: 2
        }
        // Button {
        //     contentItem: Text {

        //     }
        //     width: 400
        //     height: 400
        //     Text {
        //         text: "c"
        //     }
        //     flat: true
        //     radius: 2
        //     // border.width: 2
        //     // border.color: "red"
        //     // Material.elevation: 0
        //     // BoxShadow: {}
        // }
        // Frame {
        //     id: control
        //     width: 200
        //     height: 200
        //     // ColumnLayout {
        //     //     anchors.fill: parent
        //     //     CheckBox { text: qsTr("E-mail") }
        //     //     CheckBox { text: qsTr("Calendar") }
        //     //     CheckBox { text: qsTr("Contacts") }
        //     // }
        //     MouseArea {
        //                id: mouseArea
        //                anchors.fill: parent
        //                onClicked: ripple.trigger(Qt.point(mouseArea.width / 2, mouseArea.height / 2))
        //            }
        //     Ripple {
        //         id: ripple
        //         clip: true
        //         clipRadius: parent.radius
        //         width: parent.width
        //         height: parent.height
        //         pressed: mouseArea.pressed
        //         anchor: control
        //         active: enabled && (control.down || control.visualFocus || control.hovered)
        //         color: control.flat && control.highlighted ? control.Material.highlightedRippleColor : control.Material.rippleColor
        //     }
        // }
        // Pane {
        //     width: 120
        //     height: 120

        //     Material.elevation: 6

        //     // Material.rippleColor: "blue"

        //     Label {
        //         text: qsTr("I'm a card!")
        //         anchors.centerIn: parent
        //     }
        // }
        // CTButton_A {
        //     id: rectrect
        //     width: 848
        //     height: 80
        //     Material.background: "lightgreen"
        //     Material.roundedScale: Material.SmallScale
        //     checkable: true
        //     borderColor: checked && "blue"
        //     hasBorder: checked && true

        //     Row {
        //         anchors.centerIn: parent
        //         spacing: 16

        //         Rectangle {
        //             anchors.verticalCenter: parent.verticalCenter
        //             width: 48
        //             height: 48
        //             color: "white"
        //             radius: Material.FullScale
        //             IconImage {
        //                 anchors.centerIn: parent
        //                 source: dep_list[model.dependency_enum]
        //             }
        //         }

        //         Rectangle {
        //             anchors.verticalCenter: parent.verticalCenter
        //             width: 192
        //             height: parent.height
        //             color: "transparent"

        //             Column {
        //                 anchors.verticalCenter: parent.verticalCenter
        //                 Label {
        //                     // text: model.package_str
        //                     font.weight: 600
        //                     font.family: "Roboto Regular"
        //                 }
        //                 Label {
        //                     // text:model.version_str
        //                     font.family: "Roboto Regular"
        //                     font.weight: 400
        //                 }
        //             }
        //         }

        //         Row {
        //             anchors.verticalCenter: parent.verticalCenter
        //             spacing: -20
        //             ButtonGroup {
        //                 id: btngrpx
        //             }

        //             CTButton_A {
        //                 Material.accent: Material.Green
        //                 ButtonGroup.group: btngrpx
        //                 checkable: model.major_str !== "-"
        //                 icon.source: checked ? "qrc:/check.svg" : ""
        //                 text: model.major_str
        //                 Material.background: "#FFFBFE"
        //                 flat: true
        //                 width: 128
        //             }

        //             CTButton_A {
        //                 Material.accent: Material.Green
        //                 ButtonGroup.group: btngrpx
        //                 checkable: model.minor_str !== "-"
        //                 icon.source: checked ? "qrc:/check.svg" : ""
        //                 text: model.minor_str
        //                 Material.background: "#FFFBFE"
        //                 Material.roundedScale: Material.NotRounded
        //                 z: 4
        //                 flat: true
        //                 width: 128 - 20
        //             }

        //             CTButton_A {
        //                 Material.accent: Material.Green
        //                 ButtonGroup.group: btngrpx
        //                 checkable: model.patch_str !== "-"
        //                 icon.source: checked ? "qrc:/check.svg" : ""
        //                 text: model.patch_str
        //                 Material.background: "#FFFBFE"
        //                 flat: true
        //                 width: 128
        //             }
        //         }

        //         Row {
        //             anchors.verticalCenter: parent.verticalCenter
        //             spacing: 4

        //             // Button {
        //             //     anchors.verticalCenter: parent.verticalCenter
        //             //     Material.background: "transparent"
        //             //     icon.source: dep_list[model.dependency_enum]
        //             // }

        //             Button {
        //                 anchors.verticalCenter: parent.verticalCenter
        //                 Material.background: "transparent"

        //                 Image {
        //                     id: icon
        //                     source: status_list[model.status_enum]
        //                     anchors.centerIn: parent

        //                     RotationAnimator {
        //                         id: rotationAnimator
        //                         target: icon
        //                         from: 0
        //                         to: !model.finished_bool ? 360 : 0
        //                         duration: 2000
        //                         loops: Animation.Infinite
        //                         running: !model.finished_bool
        //                     }
        //                     rotation: model.finished_bool && 0
        //                 }
        //             }

        //             Button {
        //                 anchors.verticalCenter: parent.verticalCenter
        //                 Material.background: "transparent"
        //                 icon.source: "file:F:/Users/admin/Downloads/IconPacked/link_FILL0_wght400_GRAD0_opsz24.svg"
        //                 MouseArea {
        //                     id: mouseArea
        //                     anchors.fill: parent
        //                     cursorShape: Qt.PointingHandCursor
        //                     // onClicked: Qt.openUrlExternally("https://npmjs.com/package/" + model.package_str) // Replace with your URL
        //                 }
        //             }
        //         }
        //     }
        // }
        // Column
        // {
        //     spacing: 20

        //     Button
        //     {
        //         anchors.horizontalCenter: parent.horizontalCenter
        //         id: button
        //         text: "ripple demo"
        //     }

        //     Ripple {
        //         id: ripple
        //         anchors.horizontalCenter: parent.horizontalCenter
        //         clipRadius: 4
        //         width: 200
        //         height: 64
        //         pressed: button.pressed
        //         active: button.down || button.visualFocus || button.hovered
        //         color: "#20FFFFFF"
        //         layer.enabled: true
        //         // layer.effect: OpacityMask {
        //         //     maskSource: Rectangle
        //         //     {
        //         //         width: ripple.width
        //         //         height: ripple.height
        //         //         radius: 4
        //         //     }
        //         // }
        //     }
        // }
        Rectangle {
            color: "transparent"
            width: 896
            height: 80

            TextField {
                anchors.centerIn: parent
                placeholderText: "File Path"
                text: sigint.fileContext
                enabled: !sigint.isStreaming
                width: parent.width
                id: textf
                onEditingFinished: sigint.setFileContext(text)
            }

            Button {
                anchors.margins: 8
                anchors.right: textf.right
                anchors.verticalCenter: textf.verticalCenter
                Material.background: "transparent"
                icon.source: "file:F:/Users/admin/Downloads/IconPacked/folder_open_FILL0_wght400_GRAD0_opsz24.svg"


                FileDialog {
                    id: fileDialogx
                    // folder: StandardPaths.writableLocation(StandardPaths.CacheLocation)
                    nameFilters: ["Metadata (package.json)"]
                    onAccepted: sigint.setFileContext(file);
                }

                onClicked: fileDialogx.open()
            }

        }

        // Rectangle {
        //     width: 896
        //     height: 48

        //     Row {
        //         spacing: 4
        //         anchors.centerIn: parent

        //         CheckBox {
        //             Material.accent: "blue"
        //             anchors.verticalCenter: parent.verticalCenter
        //         }

        //         ProgressBar {
        //             Material.accent: "blue"
        //             width: 896 - 24
        //             anchors.verticalCenter: parent.verticalCenter
        //             indeterminate: true
        //         }
        //     }
        // }


        ListView {
            id: listView
            width: 896
            height: 600
            model: HocList
            boundsBehavior: Flickable.StopAtBounds
            clip: true


            Component {
                id: hocdel
                CTButton_A {
                    id: rectrect
                    width: 848
                    height: 80
                    Material.background: "lightgreen"
                    Material.roundedScale: Material.SmallScale
                    checkable: true
                    borderColor: checked && "blue"
                    hasBorder: checked && true

                    Row {
                        anchors.centerIn: parent
                        spacing: 16

                        Rectangle {
                            anchors.verticalCenter: parent.verticalCenter
                            width: 48
                            height: 48
                            color: "white"
                            radius: Material.FullScale
                            IconImage {
                                anchors.centerIn: parent
                                source: dep_list[model.dependency_enum]
                            }
                        }

                        Rectangle {
                            anchors.verticalCenter: parent.verticalCenter
                            width: 192
                            height: parent.height
                            color: "transparent"

                            Column {
                                anchors.verticalCenter: parent.verticalCenter
                                Label {
                                    text: model.package_str
                                    font.weight: 600
                                    font.family: "Roboto Regular"
                                }
                                Label {
                                    text:model.version_str
                                    font.family: "Roboto Regular"
                                    font.weight: 400
                                }
                            }
                        }

                        Row {
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: -20
                            ButtonGroup {
                                id: btngrpx
                            }

                            CTButton_A {
                                Material.accent: Material.Green
                                ButtonGroup.group: btngrpx
                                checkable: model.major_str !== "-"
                                icon.source: checked ? "qrc:/check.svg" : ""
                                text: model.major_str
                                Material.background: "#FFFBFE"
                                flat: true
                                width: 128
                            }

                            CTButton_A {
                                Material.accent: Material.Green
                                ButtonGroup.group: btngrpx
                                checkable: model.minor_str !== "-"
                                icon.source: checked ? "qrc:/check.svg" : ""
                                text: model.minor_str
                                Material.background: "#FFFBFE"
                                Material.roundedScale: Material.NotRounded
                                z: 4
                                flat: true
                                width: 128 - 20
                            }

                            CTButton_A {
                                Material.accent: Material.Green
                                ButtonGroup.group: btngrpx
                                checkable: model.patch_str !== "-"
                                icon.source: checked ? "qrc:/check.svg" : ""
                                text: model.patch_str
                                Material.background: "#FFFBFE"
                                flat: true
                                width: 128
                            }
                        }

                        Row {
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 4

                            // Button {
                            //     anchors.verticalCenter: parent.verticalCenter
                            //     Material.background: "transparent"
                            //     icon.source: dep_list[model.dependency_enum]
                            // }

                            Button {
                                anchors.verticalCenter: parent.verticalCenter
                                Material.background: "transparent"

                                Image {
                                    id: icon
                                    source: status_list[model.status_enum]
                                    anchors.centerIn: parent

                                    RotationAnimator {
                                        id: rotationAnimator
                                        target: icon
                                        from: 0
                                        to: !model.finished_bool ? 360 : 0
                                        duration: 2000
                                        loops: Animation.Infinite
                                        running: !model.finished_bool
                                    }
                                    rotation: model.finished_bool && 0
                                }
                            }

                            Button {
                                anchors.verticalCenter: parent.verticalCenter
                                Material.background: "transparent"
                                icon.source: "file:F:/Users/admin/Downloads/IconPacked/link_FILL0_wght400_GRAD0_opsz24.svg"
                                MouseArea {
                                    id: mouseArea
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: Qt.openUrlExternally("https://npmjs.com/package/" + model.package_str) // Replace with your URL
                                }
                            }
                        }
                    }
                }
            }

            delegate: hocdel
            focus: true

            ScrollBar.vertical: ScrollBar {
                width: 8
                id: scrollBar
                policy: ScrollBar.AlwaysOn
                active: listView.ScrollBar.vertical.active
                contentItem: Rectangle {
                    width: parent.width
                    radius: width/2
                    color: scrollBar.pressed ? "orange" : "green"
                }
            }
        }

        Rectangle {
            width: 896
            height: 80
            color: "transparent"

            TextField {
                anchors.centerIn: parent
                placeholderText: "Run Command"
                text: "npm i"
                width: parent.width
                id: textr
                enabled: iswc.checked
            }

            Switch {
                id: iswc
                anchors.margins: 8
                anchors.right: textr.right
                anchors.verticalCenter: textr.verticalCenter
                checked: true
            }
        }

        Rectangle {
            width: 896
            height: 80
            color: "transparent"

            Row {
                anchors.centerIn: parent
                spacing: 16
                Button {
                    text: "Major"
                    icon.source: "file:F:/Users/admin/Downloads/IconPacked/emergency_FILL0_wght400_GRAD0_opsz24.svg"
                    Material.background: "#FF3D00"
                    icon.color: "white"
                    Material.foreground: "white"
                    font.family: "Roboto Regular"
                    font.weight: 800
                }

                Button {
                    text: "Minor"
                    icon.source: "file:F:/Users/admin/Downloads/IconPacked/sync_alt_FILL0_wght400_GRAD0_opsz24.svg"
                    Material.background: "#3D5AFE"
                    icon.color: "white"
                    Material.foreground: "white"
                    font.family: "Roboto Regular"
                    font.weight: 800
                }

                Button {
                    text: "Patch"
                    icon.source: "file:F:/Users/admin/Downloads/IconPacked/vital_signs_FILL0_wght400_GRAD0_opsz24.svg"
                    Material.background: "#00E676"
                    icon.color: "white"
                    Material.foreground: "white"
                    font.family: "Roboto Regular"
                    font.weight: 800
                }



                Button {
                    text: "Proceed"
                    icon.source: "file:F:/Users/admin/Downloads/IconPacked/keyboard_command_key_FILL0_wght400_GRAD0_opsz24.svg"
                    Material.background: "#651FFF"
                    icon.color: "white"
                    Material.foreground: "white"
                    font.family: "Roboto Regular"
                    font.weight: 800
                }
            }
        }
    }
}
