# gucefVECTORGFX

Vector graphics: paths, strokes, paints and gradients, anti-aliased rasterizing and tessellation, data driven drawings (`.gupvgfx`), text layout from glyph outlines, procedural fields and shaded sphere maps. Also the scenes and boards of diagram editors, without a window or a widget.

## Main classes

`CCoverageRasterizer`, `CPathRenderer`, `CPaint`; `CDrawing`, `CDrawingRenderer`, `CDrawingLoader`, `CDrawingMeshCache`; `CTextLayout`, `CGlyphOutlineFont`; `CFieldGraph`; the `CSphere...` classes.

Scenes and boards:

| Classes | Role |
|---|---|
| `CSceneDocument`, `CSceneElement`, `CSceneOperation`, `CSceneUndoStack`, `CSceneStorage` | a document of elements that changes only by operations, its history and its file form |
| `CSceneIndex`, `CSceneViewport`, `CSceneHitTester` | what lies where, and the view on it |
| `CBoardElementType`, `CBoardPort`, `CBoardConnector`, `CBoardConnectorRouter`, `CBoardGraphQuery` | nodes with ports and the connections between them; the order of the connections of a port is stored on them and never follows from positions |
| `CIBoardConnectionRule`, `CIBoardChangeRule` | what a user of a board allows |
| `CIBoardTool`, `CBoardController`, `CBoardCommands`, `CBoardSelection` | input to operations |
| `CBoardLayeredLayout`, `CBoardTreeLayout` | layouts |
| `CIBoardStateSource`, `CBoardOverlayState` | states that are shown and not saved |
| `CBoardDrawingBuilder`, `CBoardPictureRenderer`, `CBoardGraphExporter` | the board as drawings, a picture, data or a text outline |

A `CBoardContext` holds what a user of a board supplies: the document, the element, port, state and mark types, the rules, the rights and, if the application has a history of its own, its undo source. A `CBoardController` works on it. Every change is a set of `CSceneOperation`s that goes through the rules, and applying the operations of two authors in any order gives the same document. `CBoardOverlayState::SetState` can be called from any thread; everything else belongs to the thread of the board.

A file (`.gupboard`, JSON) keeps the elements, zones and members that its reader does not know.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH, gucefGEOMETRY, gucefIMAGE, gucefVFS.
- Used by: assetpluginBLEND, fontpluginFREETYPE, gucefGUI; also test applications such as assetpluginBLEND_TestApp, gucefVECTORGFX_TestApp, guidriverImGuiOgre_TestApp.
