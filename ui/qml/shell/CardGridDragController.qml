import QtQuick

QtObject {
    id: controller

    required property GridView view
    property string dragCardId: ""
    property string dragCardType: ""
    property string dragScope: "all"
    property int dragFromVisibleIndex: -1
    property int dragInsertionIndex: -1
    readonly property bool dragActive: dragFromVisibleIndex >= 0

    function currentScope(activeView) {
        if (activeView === "snippet") {
            return "snippet"
        }
        if (activeView === "path") {
            return "path"
        }
        return "all"
    }

    function beginCardDrag(cardId, cardType, visibleOrderIndex, activeView) {
        dragCardId = cardId
        dragCardType = cardType
        dragScope = currentScope(activeView)
        dragFromVisibleIndex = visibleOrderIndex
        dragInsertionIndex = visibleOrderIndex
    }

    function updateCardDragInsertion(insertionIndex) {
        if (!dragActive) {
            return
        }
        dragInsertionIndex = Math.max(0, Math.min(insertionIndex, view.count))
    }

    function updateCardDragInsertionFromScene(sceneX, sceneY) {
        if (!dragActive || view.count === 0) {
            return
        }

        var point = view.mapFromItem(null, sceneX, sceneY)
        var contentX = point.x + view.contentX
        var contentY = point.y + view.contentY
        var columns = Math.max(1, Math.floor(view.width / view.cellWidth))
        var row = Math.max(0, Math.floor(contentY / view.cellHeight))
        var column = Math.max(0, Math.floor(contentX / view.cellWidth))
        var insertionIndex = row * columns + column

        if ((contentX % view.cellWidth) > view.cellWidth / 2) {
            insertionIndex += 1
        }

        updateCardDragInsertion(insertionIndex)
    }

    function effectiveInsertionIndex() {
        var effectiveInsertion = dragInsertionIndex
        if (effectiveInsertion > dragFromVisibleIndex) {
            effectiveInsertion -= 1
        }
        return effectiveInsertion
    }

    function previewIndexFor(index) {
        if (!dragActive || dragInsertionIndex < 0) {
            return index
        }

        var targetIndex = effectiveInsertionIndex()
        if (dragFromVisibleIndex === index) {
            return index
        }
        if (targetIndex < dragFromVisibleIndex && index >= targetIndex && index < dragFromVisibleIndex) {
            return index + 1
        }
        if (targetIndex > dragFromVisibleIndex && index > dragFromVisibleIndex && index <= targetIndex) {
            return index - 1
        }
        return index
    }

    function previewOffsetX(index) {
        var previewIndex = previewIndexFor(index)
        return (previewIndex % Math.max(1, Math.floor(view.width / view.cellWidth)) - index % Math.max(1, Math.floor(view.width / view.cellWidth))) * view.cellWidth
    }

    function previewOffsetY(index) {
        var columns = Math.max(1, Math.floor(view.width / view.cellWidth))
        var previewIndex = previewIndexFor(index)
        return (Math.floor(previewIndex / columns) - Math.floor(index / columns)) * view.cellHeight
    }

    function itemAtEffectiveIndex(effectiveIndex) {
        var current = 0
        for (var i = 0; i < view.count; ++i) {
            if (i === dragFromVisibleIndex) {
                continue
            }
            if (current === effectiveIndex) {
                return view.itemAtIndex(i)
            }
            current += 1
        }
        return null
    }

    function finishCardDrag(shellFacade) {
        if (dragCardId !== "") {
            var placement = "append"
            var anchor = undefined
            var effectiveInsertion = effectiveInsertionIndex()
            var postRemovalCount = Math.max(0, view.count - 1)

            if (view.count === 0 || effectiveInsertion <= 0) {
                placement = "prepend"
            } else if (effectiveInsertion >= postRemovalCount) {
                placement = "append"
            } else {
                placement = "before"
                var anchorItem = itemAtEffectiveIndex(effectiveInsertion)
                if (anchorItem) {
                    anchor = {
                        "id": anchorItem.cardId,
                        "type": anchorItem.cardType
                    }
                }
            }

            if (!(placement === "before" && anchor && anchor.id === dragCardId && anchor.type === dragCardType)) {
                shellFacade.reorderCard({
                    "moving": {
                        "id": dragCardId,
                        "type": dragCardType
                    },
                    "scope": dragScope,
                    "placement": placement,
                    "anchor": anchor
                })
            }
        }

        cancelCardDrag()
    }

    function cancelCardDrag() {
        dragCardId = ""
        dragCardType = ""
        dragScope = "all"
        dragFromVisibleIndex = -1
        dragInsertionIndex = -1
    }
}
