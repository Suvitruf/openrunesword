VERSION 5.00
Begin VB.Form frmMap 
   Caption         =   "Map"
   ClientHeight    =   5385
   ClientLeft      =   1545
   ClientTop       =   1980
   ClientWidth     =   7725
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MDIChild        =   -1  'True
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   359
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   515
   Begin VB.Frame Frame1 
      Height          =   2325
      Left            =   15
      TabIndex        =   12
      Top             =   -30
      Width           =   1815
      Begin VB.CommandButton btnRedo 
         Enabled         =   0   'False
         Height          =   375
         Left            =   1125
         Picture         =   "Am_TileMap.frx":0000
         Style           =   1  'Graphical
         TabIndex        =   29
         ToolTipText     =   "Redo"
         Top             =   1860
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.CommandButton btnUndo 
         Enabled         =   0   'False
         Height          =   375
         Left            =   705
         Picture         =   "Am_TileMap.frx":0542
         Style           =   1  'Graphical
         TabIndex        =   28
         ToolTipText     =   "Undo"
         Top             =   1860
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.OptionButton optTool 
         Height          =   375
         Index           =   8
         Left            =   1335
         MaskColor       =   &H00BFBFBF&
         Picture         =   "Am_TileMap.frx":0A84
         Style           =   1  'Graphical
         TabIndex        =   27
         ToolTipText     =   "Hide Tile"
         Top             =   1440
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.OptionButton optTool 
         Height          =   375
         Index           =   7
         Left            =   915
         MaskColor       =   &H00BFBFBF&
         Picture         =   "Am_TileMap.frx":0FC6
         Style           =   1  'Graphical
         TabIndex        =   26
         ToolTipText     =   "Show Tile"
         Top             =   1440
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.OptionButton optTool 
         Height          =   375
         Index           =   6
         Left            =   495
         MaskColor       =   &H00BFBFBF&
         Picture         =   "Am_TileMap.frx":1508
         Style           =   1  'Graphical
         TabIndex        =   25
         ToolTipText     =   "Zoom Out"
         Top             =   1440
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.OptionButton optTool 
         Height          =   375
         Index           =   3
         Left            =   495
         Picture         =   "Am_TileMap.frx":1A4A
         Style           =   1  'Graphical
         TabIndex        =   24
         ToolTipText     =   "Zoom In"
         Top             =   1020
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.OptionButton optTool 
         Enabled         =   0   'False
         Height          =   375
         Index           =   5
         Left            =   1335
         MaskColor       =   &H00BFBFBF&
         Picture         =   "Am_TileMap.frx":1F8C
         Style           =   1  'Graphical
         TabIndex        =   23
         Top             =   1020
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.OptionButton optTool 
         Height          =   375
         Index           =   4
         Left            =   915
         Picture         =   "Am_TileMap.frx":24CE
         Style           =   1  'Graphical
         TabIndex        =   22
         ToolTipText     =   "Eye Dropper"
         Top             =   1020
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.OptionButton optTool 
         Height          =   375
         Index           =   2
         Left            =   1335
         MaskColor       =   &H00BFBFBF&
         Picture         =   "Am_TileMap.frx":2A10
         Style           =   1  'Graphical
         TabIndex        =   21
         ToolTipText     =   "Erase"
         Top             =   600
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.OptionButton optTool 
         Height          =   375
         Index           =   1
         Left            =   915
         MaskColor       =   &H00BFBFBF&
         Picture         =   "Am_TileMap.frx":2F52
         Style           =   1  'Graphical
         TabIndex        =   20
         ToolTipText     =   "Fill"
         Top             =   600
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.OptionButton optTool 
         Height          =   375
         Index           =   0
         Left            =   495
         MaskColor       =   &H00BFBFBF&
         Picture         =   "Am_TileMap.frx":3494
         Style           =   1  'Graphical
         TabIndex        =   19
         ToolTipText     =   "Paint"
         Top             =   600
         UseMaskColor    =   -1  'True
         Width           =   375
      End
      Begin VB.Frame Frame3 
         BorderStyle     =   0  'None
         Height          =   2100
         Left            =   75
         TabIndex        =   17
         Top             =   165
         Width           =   435
         Begin VB.OptionButton optTileLayer 
            Height          =   375
            Index           =   3
            Left            =   0
            MaskColor       =   &H00BFBFBF&
            Picture         =   "Am_TileMap.frx":39D6
            Style           =   1  'Graphical
            TabIndex        =   36
            ToolTipText     =   "Paint Encounter"
            Top             =   1695
            UseMaskColor    =   -1  'True
            Width           =   375
         End
         Begin VB.OptionButton optTileLayer 
            Height          =   360
            Index           =   2
            Left            =   0
            MaskColor       =   &H00BFBFBF&
            Picture         =   "Am_TileMap.frx":3F18
            Style           =   1  'Graphical
            TabIndex        =   35
            ToolTipText     =   "Bottom Layer"
            Top             =   1140
            UseMaskColor    =   -1  'True
            Width           =   375
         End
         Begin VB.OptionButton optTileLayer 
            Height          =   360
            Index           =   1
            Left            =   0
            MaskColor       =   &H00BFBFBF&
            Picture         =   "Am_TileMap.frx":445A
            Style           =   1  'Graphical
            TabIndex        =   34
            ToolTipText     =   "Middle Layer"
            Top             =   585
            UseMaskColor    =   -1  'True
            Width           =   375
         End
         Begin VB.OptionButton optTileLayer 
            Height          =   360
            Index           =   0
            Left            =   0
            MaskColor       =   &H00BFBFBF&
            Picture         =   "Am_TileMap.frx":499C
            Style           =   1  'Graphical
            TabIndex        =   33
            ToolTipText     =   "Top Layer"
            Top             =   15
            UseMaskColor    =   -1  'True
            Width           =   375
         End
         Begin VB.CheckBox chkTileShow 
            Height          =   150
            Index           =   2
            Left            =   0
            Picture         =   "Am_TileMap.frx":4EDE
            Style           =   1  'Graphical
            TabIndex        =   32
            ToolTipText     =   "Show Bottom Layer"
            Top             =   1500
            UseMaskColor    =   -1  'True
            Width           =   375
         End
         Begin VB.CheckBox chkTileShow 
            Height          =   150
            Index           =   1
            Left            =   0
            Picture         =   "Am_TileMap.frx":5420
            Style           =   1  'Graphical
            TabIndex        =   31
            ToolTipText     =   "Show Middle Layer"
            Top             =   945
            UseMaskColor    =   -1  'True
            Width           =   375
         End
         Begin VB.CheckBox chkTileShow 
            Height          =   150
            Index           =   0
            Left            =   0
            Picture         =   "Am_TileMap.frx":5962
            Style           =   1  'Graphical
            TabIndex        =   30
            ToolTipText     =   "Show Top Layer"
            Top             =   375
            UseMaskColor    =   -1  'True
            Width           =   375
         End
      End
      Begin VB.Frame Frame2 
         BorderStyle     =   0  'None
         Caption         =   "Frame2"
         Height          =   435
         Left            =   510
         TabIndex        =   13
         Top             =   165
         Width           =   1245
         Begin VB.OptionButton optBrushSize 
            Height          =   375
            Index           =   2
            Left            =   825
            Picture         =   "Am_TileMap.frx":5EA4
            Style           =   1  'Graphical
            TabIndex        =   16
            ToolTipText     =   "Large Brush"
            Top             =   15
            UseMaskColor    =   -1  'True
            Width           =   375
         End
         Begin VB.OptionButton optBrushSize 
            Height          =   375
            Index           =   1
            Left            =   405
            Picture         =   "Am_TileMap.frx":63E6
            Style           =   1  'Graphical
            TabIndex        =   15
            ToolTipText     =   "Medium Brush"
            Top             =   15
            UseMaskColor    =   -1  'True
            Width           =   375
         End
         Begin VB.OptionButton optBrushSize 
            Height          =   375
            Index           =   0
            Left            =   -15
            Picture         =   "Am_TileMap.frx":6928
            Style           =   1  'Graphical
            TabIndex        =   14
            ToolTipText     =   "Small Brush"
            Top             =   15
            UseMaskColor    =   -1  'True
            Width           =   375
         End
      End
   End
   Begin VB.PictureBox picTiles 
      AutoRedraw      =   -1  'True
      Height          =   2310
      Left            =   15
      ScaleHeight     =   150
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   118
      TabIndex        =   5
      Top             =   2715
      Width           =   1830
      Begin VB.VScrollBar vsbTiles 
         Height          =   2340
         LargeChange     =   6
         Left            =   1575
         Max             =   154
         TabIndex        =   18
         Top             =   0
         Width           =   195
      End
      Begin VB.Shape shpSelect 
         BorderColor     =   &H0000FFFF&
         BorderWidth     =   2
         Height          =   1140
         Left            =   45
         Top             =   15
         Width           =   1485
      End
   End
   Begin VB.ListBox lstEncItems 
      Height          =   960
      Left            =   15
      Style           =   1  'Checkbox
      TabIndex        =   11
      Top             =   3750
      Visible         =   0   'False
      Width           =   1800
   End
   Begin VB.ListBox lstEncCreatures 
      Height          =   510
      Left            =   15
      Style           =   1  'Checkbox
      TabIndex        =   10
      Top             =   2970
      Visible         =   0   'False
      Width           =   1800
   End
   Begin VB.ComboBox cmbTileSet 
      Height          =   315
      Left            =   15
      Sorted          =   -1  'True
      Style           =   2  'Dropdown List
      TabIndex        =   6
      Top             =   2355
      Width           =   1815
   End
   Begin VB.HScrollBar hsbMap 
      Height          =   195
      LargeChange     =   12
      Left            =   1905
      Max             =   116
      TabIndex        =   3
      Top             =   4815
      Width           =   5085
   End
   Begin VB.PictureBox picBox 
      Height          =   4755
      Left            =   1890
      ScaleHeight     =   313
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   341
      TabIndex        =   0
      Top             =   45
      Width           =   5175
      Begin VB.PictureBox picMap 
         Appearance      =   0  'Flat
         AutoRedraw      =   -1  'True
         BackColor       =   &H00808080&
         BorderStyle     =   0  'None
         ForeColor       =   &H80000008&
         Height          =   9000
         Left            =   0
         ScaleHeight     =   600
         ScaleMode       =   3  'Pixel
         ScaleWidth      =   800
         TabIndex        =   1
         Top             =   0
         Width           =   12000
         Begin VB.Line lnCursor 
            BorderColor     =   &H0000FFFF&
            BorderWidth     =   2
            Index           =   3
            X1              =   148
            X2              =   100
            Y1              =   72
            Y2              =   48
         End
         Begin VB.Line lnCursor 
            BorderColor     =   &H0000FFFF&
            BorderWidth     =   2
            Index           =   2
            X1              =   196
            X2              =   148
            Y1              =   48
            Y2              =   72
         End
         Begin VB.Line lnCursor 
            BorderColor     =   &H0000FFFF&
            BorderWidth     =   2
            Index           =   1
            X1              =   148
            X2              =   196
            Y1              =   24
            Y2              =   48
         End
         Begin VB.Line lnCursor 
            BorderColor     =   &H0000FFFF&
            BorderWidth     =   2
            Index           =   0
            X1              =   100
            X2              =   148
            Y1              =   48
            Y2              =   24
         End
      End
   End
   Begin VB.CommandButton btnMap 
      Height          =   195
      Left            =   7080
      TabIndex        =   4
      Top             =   4800
      Width           =   195
   End
   Begin VB.VScrollBar vsbMap 
      Height          =   4560
      LargeChange     =   12
      Left            =   7095
      Max             =   230
      TabIndex        =   2
      Top             =   30
      Width           =   195
   End
   Begin VB.ComboBox cmbEncounters 
      Height          =   315
      Left            =   15
      Sorted          =   -1  'True
      Style           =   2  'Dropdown List
      TabIndex        =   7
      Top             =   2355
      Width           =   1815
   End
   Begin VB.Label lblEncItems 
      Caption         =   "Items:"
      Height          =   195
      Left            =   45
      TabIndex        =   9
      Top             =   3510
      Width           =   1575
   End
   Begin VB.Label lblEncCreatures 
      Caption         =   "Creatures:"
      Height          =   195
      Left            =   30
      TabIndex        =   8
      Top             =   2715
      Width           =   1575
   End
End
Attribute VB_Name = "frmMap"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim TreeViewX As TreeView
Public MapX As Map
Dim TileNow As Tile
Dim EncounterX As New Encounter
Dim ItemX As Item

' Stacks for Undo/Redo
Dim TopTile() As Integer
Dim MiddleTile() As Integer
Dim BottomTile() As Integer
Dim EncPointer() As Integer
Dim UndoVisible() As Integer
Dim UndoTop As Integer, UndoBottom As Integer
Dim RedoTop As Integer

Dim XClick As Integer, YClick As Integer
Dim OnLoad As Integer
Dim PicSize As Double
Dim TileList() As TileList
Dim MouseButton As Integer
Dim MouseDown As Integer

' For painting the map
Dim MapScale As Double
Dim TileWidth As Integer
Dim TileHeight As Integer
Dim PaintTool As Integer
Public PaintLevel As Integer
Dim LastTool As Integer
Dim LastLevel As Integer
Const bdToolPaint = 0
Const bdToolFill = 1
Const bdToolErase = 2
Const bdToolZoomIn = 3
Const bdToolDropper = 4
Const bdToolHand = 5
Const bdToolZoomOut = 6
Const bdToolEyeOpen = 7
Const bdToolEyeClosed = 8

Const bdLevelTop = 0
Const bdLevelMiddle = 1
Const bdLevelBottom = 2
Const bdLevelEncounter = 3

Const bdDrawBottom = 1
Const bdDrawMiddle = 2
Const bdDrawTop = 3
Const bdEraseAll = 4

' For drawing the map
Const bdMapBottom As Integer = 0
Const bdMapMiddle As Integer = 1
Const bdMapItems As Integer = 2
Const bdMapMonsters As Integer = 3
Const bdMapParty As Integer = 4
Const bdMapDoors As Integer = 5
Const bdMapTop As Integer = 6
Const bdMapDim As Integer = 7
Const bdMapEnc As Integer = 8
Const bdSideLeft As Integer = 1
Const bdSideTop As Integer = 2
Const bdSideRight As Integer = 4
Const bdSideFirstBottom As Integer = 8
Const bdSideSecondBottom As Integer = 16
Const bdTileEncYellow As Integer = -5
Const bdTileFlatGray As Integer = -4
Const bdTileDarkGray As Integer = -3
Const bdTileGray As Integer = -2
Const bdTileBlack As Integer = -1

Public Sub CenterMap(XMap As Integer, YMap As Integer)
    MapX.Left = XMap + 2
    MapX.Top = YMap - Int(Sqr((picMap.ScaleWidth ^ 2) + (picMap.ScaleHeight ^ 2)) / 108) + 1
End Sub


Private Sub AddUndo()
    Dim x As Integer, y As Integer
    Static UndoCycle As Integer
    Screen.MousePointer = 11
    UndoTop = LoopNumber(0, 15, UndoTop, 1)
    RedoTop = UndoTop
    If UndoTop = 0 Then
        UndoBottom = 0
        UndoCycle = True
    ElseIf UndoCycle = True Then
        UndoBottom = LoopNumber(0, 15, UndoTop, 1)
    End If
    For x = 0 To MapX.Width: For y = 0 To MapX.Height
        TopTile(UndoTop, x, y) = MapX.TopTile(x, y)
        MiddleTile(UndoTop, x, y) = MapX.MiddleTile(x, y)
        BottomTile(UndoTop, x, y) = MapX.BottomTile(x, y)
        EncPointer(UndoTop, x, y) = MapX.EncPointer(x, y)
        UndoVisible(UndoTop, x, y) = MapX.Visible(x, y)
    Next y: Next x
    btnRedo.Enabled = False
    btnUndo.Enabled = True
    Screen.MousePointer = 0
End Sub

Private Sub ApplyUndo()
    Dim x As Integer, y As Integer
    Screen.MousePointer = 11
    UndoTop = LoopNumber(0, 15, UndoTop, -1)
    For x = 0 To MapX.Width: For y = 0 To MapX.Height
        MapX.TopTile(x, y) = TopTile(UndoTop, x, y)
        MapX.MiddleTile(x, y) = MiddleTile(UndoTop, x, y)
        MapX.BottomTile(x, y) = BottomTile(UndoTop, x, y)
        MapX.EncPointer(x, y) = EncPointer(UndoTop, x, y)
        MapX.Visible(x, y) = UndoVisible(UndoTop, x, y)
    Next y: Next x
    btnRedo.Enabled = True
    If UndoTop = UndoBottom Then
        btnUndo.Enabled = False
    End If
    DrawMap
    Screen.MousePointer = 0
End Sub

Private Sub ApplyRedo()
    Dim x As Integer, y As Integer
    Screen.MousePointer = 11
    UndoTop = LoopNumber(0, 15, UndoTop, 1)
    For x = 0 To MapX.Width: For y = 0 To MapX.Height
        MapX.TopTile(x, y) = TopTile(UndoTop, x, y)
        MapX.MiddleTile(x, y) = MiddleTile(UndoTop, x, y)
        MapX.BottomTile(x, y) = BottomTile(UndoTop, x, y)
        MapX.EncPointer(x, y) = EncPointer(UndoTop, x, y)
        MapX.Visible(x, y) = UndoVisible(UndoTop, x, y)
    Next y: Next x
    If UndoTop = RedoTop Then
        btnRedo.Enabled = False
    End If
    btnUndo.Enabled = True
    DrawMap
    Screen.MousePointer = 0
End Sub

Public Sub SetTileList()
    Dim c As Integer, i As Integer, TileX As Tile
    Dim Height As Integer
    ' Populate array of tiles which map TileSet selected
    c = -1
    For Each TileX In MapX.Tiles
        If TileX.TileSet = cmbTileSet.ItemData(cmbTileSet.ListIndex) Or cmbTileSet.ItemData(cmbTileSet.ListIndex) = 0 Then
            c = c + 1
        End If
    Next TileX
    If c < 0 Then
        vsbTiles.Max = 0
        vsbTiles.Enabled = False
        picTiles.Enabled = False
        picTiles.Cls
    Else
        vsbTiles.Max = c
        vsbTiles.Enabled = True
        picTiles.Enabled = True
        ReDim TileList(c) As TileList
        frmProject.LoadMapPic MapX, 1
        Height = (frmProject.picMap(MapX.Pic).Height / 72) / 2
        c = 0
        For Each TileX In MapX.Tiles
            If TileX.TileSet = cmbTileSet.ItemData(cmbTileSet.ListIndex) Or cmbTileSet.ItemData(cmbTileSet.ListIndex) = 0 Then
                Set TileList(c).TileX = TileX
                TileList(c).x = 96 * Int(TileX.Pic / Height)
                TileList(c).y = 72 * (TileX.Pic Mod Height)
                c = c + 1
            End If
        Next TileX
        YClick = 0
        ListTiles
    End If
End Sub

Private Sub FloodFill(AtX As Integer, AtY As Integer)
    ReDim p(MapX.Width, MapX.Height) As Integer
    ReDim px(CDbl(MapX.Width) * CDbl(MapX.Height)) As Integer
    ReDim py(CDbl(MapX.Width) * CDbl(MapX.Height)) As Integer
    Dim StackIndex As Long, OldTop As Integer, OldMiddle As Integer, OldBottom As Integer
    Dim dx As Integer, dy As Integer, c As Integer, i As Integer, x As Integer, y As Integer
    ' Capture matching Tile
    OldTop = MapX.TopTile(AtX, AtY)
    OldMiddle = MapX.MiddleTile(AtX, AtY)
    OldBottom = MapX.BottomTile(AtX, AtY)
    ' Starting at AtX, AtY, find the flood area
    StackIndex = 0
    px(StackIndex) = AtX: py(StackIndex) = AtY
    Do
        x = px(StackIndex): y = py(StackIndex)
        If ((MapX.TopTile(x, y) = OldTop And PaintLevel = bdLevelTop And MapX.TopTile(x, y) <> TileNow.Index) Or _
            (MapX.MiddleTile(x, y) = OldMiddle And PaintLevel = bdLevelMiddle And MapX.MiddleTile(x, y) <> TileNow.Index) Or _
            (MapX.BottomTile(x, y) = OldBottom And PaintLevel = bdLevelBottom And MapX.BottomTile(x, y) <> TileNow.Index)) Then
            Select Case PaintLevel
                Case bdLevelTop
                    MapX.TopTile(x, y) = TileNow.Index
                    MapX.TopFlip(x, y) = TileNow.Flip
                Case bdLevelMiddle
                    MapX.MiddleTile(x, y) = TileNow.Index
                    MapX.MiddleFlip(x, y) = TileNow.Flip
                Case bdLevelBottom
                    MapX.BottomTile(x, y) = TileNow.Index
                    MapX.BottomFlip(x, y) = TileNow.Flip
            End Select
            MapX.Hidden(x, y) = True
            ' Mark as filled
            p(x, y) = 1
            ' Que all other directions
            For c = 0 To 3
                Select Case c
                    Case 0
                        dx = 0: dy = -1
                    Case 1
                        dx = 1: dy = 0
                    Case 2
                        dx = 0: dy = 1
                    Case 3
                        dx = -1: dy = 0
                End Select
                If IsBetween(x + dx, 0, MapX.Width) And _
                    IsBetween(y + dy, 0, MapX.Height) Then
                    If p(x + dx, y + dy) < 1 Then
                        px(StackIndex) = x + dx
                        py(StackIndex) = y + dy
                        StackIndex = StackIndex + 1
                    End If
                End If
            Next c
        End If
        StackIndex = StackIndex - 1
    Loop Until StackIndex < 0
End Sub

Private Sub EditEncounter(AtX As Integer, AtY As Integer)
    Dim XMap As Integer, YMap As Integer, x As Integer, y As Integer
    SetMapCursor AtX, AtY, MapX.Left, MapX.Top, x, y, XMap, YMap
    ' If cursor is outside map boundaries, then exit
    If XMap < 0 Or XMap > MapX.Width Or YMap < 0 Or YMap > MapX.Height Then
        Exit Sub
    End If
    ' Check if Encounter exists when click
    If MapX.EncPointer(XMap, YMap) > 0 Then
        Set TreeViewX.SelectedItem = TreeViewX.Nodes("M" & MapX.Index & "EncountersE" & MapX.EncPointer(XMap, YMap))
        frmMDI.SetupMenu frmProject.AreaList, TreeViewX, "M" & MapX.Index & "EncountersE" & MapX.EncPointer(XMap, YMap)
        frmMDI.PopupMenu frmMDI.mnuEdit
    End If
End Sub

Private Sub PaintTile(AtX As Integer, AtY As Integer)
    Dim XMap As Integer, YMap As Integer, Size As Integer
    Dim x As Integer, y As Integer, c As Integer, XX As Integer, YY As Integer, Found As Integer
    SetMapCursor AtX, AtY, MapX.Left, MapX.Top, x, y, XMap, YMap
    ' If cursor is outside map boundaries, then exit
    If XMap < 0 Or XMap > MapX.Width Or YMap < 0 Or YMap > MapX.Height Then
        Exit Sub
    End If
    ' If no tiles in palette, then exit
    If vsbTiles.Enabled = False Then
        Exit Sub
    End If
    ' If Tool is flood fill, dropper, zoomin, zoomout, then here
    Select Case PaintTool
        Case bdToolFill
            If PaintLevel <> bdLevelEncounter Then
                Screen.MousePointer = 11
                FloodFill XMap, YMap
                DrawMap
                Screen.MousePointer = 0
                Exit Sub
            End If
        Case bdToolDropper
            If PaintLevel <> bdLevelEncounter Then
                Select Case PaintLevel
                    Case bdLevelTop
                        c = MapX.TopTile(XMap, YMap)
                    Case bdLevelMiddle
                        c = MapX.MiddleTile(XMap, YMap)
                    Case bdLevelBottom
                        c = MapX.BottomTile(XMap, YMap)
                End Select
                ' Find Tile in TileList
                For XX = 0 To UBound(TileList)
                    If TileList(XX).TileX.Index = c Then
                        vsbTiles.Value = XX
                        YClick = 0
                        SetSelectBox
                        Exit For
                    End If
                Next XX
                Exit Sub
            End If
        Case bdToolZoomIn
            Screen.MousePointer = 11
            If MapScale = 0.125 Then
                MapScale = 0.25
            Else
                MapScale = MapScale + 0.25
            End If
            If MapScale > 1 Then
                MapScale = 1
            End If
            SetMapScale MapScale
            frmProject.LoadMapPic MapX, MapScale
            CenterMap XMap, YMap
            DrawMap
            ListTiles
            Screen.MousePointer = 0
            Exit Sub
        Case bdToolZoomOut
            Screen.MousePointer = 11
            MapScale = MapScale - 0.25
            If MapScale < 0.25 Then
                MapScale = 0.125
            End If
            SetMapScale MapScale
            frmProject.LoadMapPic MapX, MapScale
            CenterMap XMap, YMap
            DrawMap
            ListTiles
            Screen.MousePointer = 0
            Exit Sub
    End Select
    ' If you get this far, you are painting on the map
    frmMDI.Dirty = True
    ' Set Brush Size
    Size = 0
    If optBrushSize(2).Value = True Then
        Size = 2
    ElseIf optBrushSize(1).Value = True Then
        Size = 1
    End If
    ' Paint Tile
    For XX = Greatest(XMap - Size, 0) To Least(XMap + Size, MapX.Width): For YY = Greatest(YMap - Size, 0) To Least(YMap + Size, MapX.Height)
        If PaintLevel = bdLevelEncounter Then
            Select Case PaintTool
                Case bdToolPaint
                    MapX.EncPointer(XX, YY) = EncounterX.Index
                    For c = 0 To lstEncCreatures.ListCount - 1
                        If lstEncCreatures.Selected(c) = True Then
                            EncounterX.Creatures("X" & lstEncCreatures.ItemData(c)).MapX = XX
                            EncounterX.Creatures("X" & lstEncCreatures.ItemData(c)).MapY = YY
                            PositionCreatureSpot EncounterX, EncounterX.Creatures("X" & lstEncCreatures.ItemData(c))
                        End If
                    Next c
                    For c = 0 To lstEncItems.ListCount - 1
                        If lstEncItems.Selected(c) = True Then
                            EncounterX.Items("I" & lstEncItems.ItemData(c)).MapX = XX
                            EncounterX.Items("I" & lstEncItems.ItemData(c)).MapY = YY
                            PositionItemSpot EncounterX, EncounterX.Items("I" & lstEncItems.ItemData(c))
                        End If
                    Next c
                Case bdToolErase
                    MapX.EncPointer(XX, YY) = 0
            End Select
        Else
            MapX.Hidden(XX, YY) = True
            Select Case PaintTool
                Case bdToolPaint
                    Select Case PaintLevel
                        Case bdLevelTop
                            MapX.TopTile(XX, YY) = TileNow.Index
                            MapX.TopFlip(XX, YY) = TileNow.Flip
                        Case bdLevelMiddle
                            MapX.MiddleTile(XX, YY) = TileNow.Index
                            MapX.MiddleFlip(XX, YY) = TileNow.Flip
                        Case bdLevelBottom
                            MapX.BottomTile(XX, YY) = TileNow.Index
                            MapX.BottomFlip(XX, YY) = TileNow.Flip
                    End Select
                Case bdToolFill
                Case bdToolDropper
                Case bdToolErase
                    If chkTileShow(0).Value = 1 Then
                        MapX.TopTile(XX, YY) = 0
                        MapX.TopFlip(XX, YY) = 0
                    End If
                    If chkTileShow(1).Value = 1 Then
                        MapX.MiddleTile(XX, YY) = 0
                        MapX.MiddleFlip(XX, YY) = 0
                    End If
                    If chkTileShow(2).Value = 1 Then
                        MapX.BottomTile(XX, YY) = 0
                        MapX.BottomFlip(XX, YY) = 0
                    End If
                Case bdToolEyeOpen
                    MapX.Hidden(XX, YY) = False
                Case bdToolEyeClosed
                    MapX.Hidden(XX, YY) = True
            End Select
        End If
    Next YY: Next XX
    DrawMapRegion y - (TileHeight / 3) * (Size + 3), x - 96 * Size, y + (TileHeight / 3) * (Size * 3 + 2), x + 96 * (Size + 1)
    Screen.MousePointer = 0
End Sub

Private Sub SetPaintMode()
    ' Repaint screen if needed
    If LastLevel = bdLevelEncounter And PaintLevel <> bdLevelEncounter Then
        Screen.MousePointer = 11
        picTiles.Visible = True
        vsbTiles.Visible = True
        cmbTileSet.ZOrder 0
        lstEncCreatures.Visible = False
        lstEncItems.Visible = False
        DrawMap
        Screen.MousePointer = 0
    ElseIf PaintLevel = bdLevelEncounter And LastLevel <> bdLevelEncounter Then
        Screen.MousePointer = 11
        picTiles.Visible = False
        vsbTiles.Visible = False
        cmbEncounters.ZOrder 0
        ListEncounters
        lstEncCreatures.Visible = True
        lstEncItems.Visible = True
        DrawMap
        Screen.MousePointer = 0
    ElseIf ((LastTool <> bdToolEyeClosed And LastTool <> bdToolEyeOpen) And _
        (PaintTool = bdToolEyeClosed Or PaintTool = bdToolEyeOpen)) Or _
        ((LastTool = bdToolEyeClosed Or LastTool = bdToolEyeOpen) And _
        (PaintTool <> bdToolEyeClosed And PaintTool <> bdToolEyeOpen)) Then
        Screen.MousePointer = 11
        DrawMap
        Screen.MousePointer = 0
    End If
    LastTool = PaintTool
    LastLevel = PaintLevel
    Screen.MousePointer = 0
End Sub

Private Sub SetSelectBox()
    Dim c As Integer
    ' Set select box
    If vsbTiles.Value + Int(YClick / 72) > vsbTiles.Max Then
        c = (vsbTiles.Max - vsbTiles.Value) * 72 + 1
        Set TileNow = TileList((c - 1) / 72).TileX
    Else
        c = Int(YClick / 72) * 72 + 1
        Set TileNow = TileList(vsbTiles.Value + Int(YClick / 72)).TileX
    End If
    shpSelect.Top = c
End Sub

Public Sub ListTiles()
    Dim c As Integer, rc As Integer, i As Integer
    Dim Height As Integer, x As Integer
    ' If no tiles to list, then exit
    If vsbTiles.Max = 0 Then
        Exit Sub
    End If
    picTiles.Cls
    ' List Tiles in current TileSet()
    i = 0
    frmProject.LoadMapPic MapX, 1
    For c = vsbTiles.Value To Least(vsbTiles.Value + (picTiles.Height / 72), vsbTiles.Max)
        Height = (frmProject.picMap(MapX.Pic).Height / 2)
        If TileList(c).TileX.Flip = True Then
            x = Abs((frmProject.picMap(MapX.Pic).Width - 96 * (TileList(c).x / 96) - 96) * TileList(c).TileX.Flip)
        Else
            x = TileList(c).x
        End If
        rc = BitBlt(picTiles.hdc, 3, 72 * i, 96, 72, _
            frmProject.picMap(MapX.Pic).hdc, x, Height + TileList(c).y, SRCAND)
        rc = BitBlt(picTiles.hdc, 3, 72 * i, 96, 72, _
            frmProject.picMap(MapX.Pic).hdc, x, TileList(c).y, SRCPAINT)
        i = i + 1
    Next c
    picTiles.Refresh
    SetSelectBox
End Sub

Public Sub ListEncounters()
    Dim EncounterX As Encounter
    cmbEncounters.Clear
    For Each EncounterX In MapX.Encounters
        cmbEncounters.AddItem EncounterX.Name
        cmbEncounters.ItemData(cmbEncounters.NewIndex) = EncounterX.Index
    Next EncounterX
    If cmbEncounters.ListCount > 0 And cmbEncounters.ListIndex < 0 Then
        cmbEncounters.ListIndex = 0
    End If
End Sub

Private Sub ListEncThings(InEncounter As Encounter)
    Dim c As Integer
    Dim CreatureX As Creature, ItemZ As Item
    ' Set new encounter
    Set EncounterX = InEncounter
    ' List Creatures and Load Pictures
    lstEncCreatures.Clear
    For Each CreatureX In EncounterX.Creatures
        lstEncCreatures.AddItem CreatureX.Name
        lstEncCreatures.ItemData(lstEncCreatures.NewIndex) = CreatureX.Index
        frmProject.LoadCreaturePic CreatureX
    Next CreatureX
    lstEncItems.Clear
    For Each ItemZ In EncounterX.Items
        lstEncItems.AddItem ItemZ.Name
        lstEncItems.ItemData(lstEncItems.NewIndex) = ItemZ.Index
        frmProject.LoadItemPic ItemZ
    Next ItemZ
End Sub

Public Sub ShowMap(InTree As TreeView, InMap As Map)
    Dim c As Integer, TileSetX As TileSet
    Dim x As Integer, y As Integer
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set MapX = InMap
    ' Load Map bitmap
    Me.Caption = "Map [" & MapX.Name & "]"
    frmProject.LoadMapPic MapX, 1
    ' Resize scroll bars (which will draw the map)
    hsbMap.Max = Greatest(Int((MapX.Width + MapX.Height - 4) / 2), 0)
    vsbMap.Max = Greatest(Int((MapX.Width + MapX.Height - 14) / 2), 0)
    hsbMap.Value = hsbMap.Max / 2
    vsbMap.Value = vsbMap.Max / 2
    ' Populate the TileSet list
    cmbTileSet.AddItem "<All>"
    cmbTileSet.ItemData(cmbTileSet.NewIndex) = 0
    For Each TileSetX In MapX.TileSets
        cmbTileSet.AddItem TileSetX.Name
        cmbTileSet.ItemData(cmbTileSet.NewIndex) = TileSetX.Index
    Next TileSetX
    cmbTileSet.ListIndex = 0
    cmbTileSet.ZOrder 0
    ' Set up the Undo Stack
    ReDim TopTile(15, MapX.Width, MapX.Height) As Integer
    ReDim MiddleTile(15, MapX.Width, MapX.Height) As Integer
    ReDim BottomTile(15, MapX.Width, MapX.Height) As Integer
    ReDim EncPointer(15, MapX.Width, MapX.Height) As Integer
    ReDim UndoVisible(15, MapX.Width, MapX.Height) As Integer
    UndoTop = 0: UndoBottom = 0
    ' Show the form
    Me.Top = 0
    Me.Left = 0
    Me.Height = frmMDI.ScaleHeight
    Me.Width = frmMDI.ScaleWidth - frmProject.Width
    ' Prime the Undo pump
    For x = 0 To MapX.Width: For y = 0 To MapX.Height
        TopTile(0, x, y) = MapX.TopTile(x, y)
        MiddleTile(0, x, y) = MapX.MiddleTile(x, y)
        BottomTile(0, x, y) = MapX.BottomTile(x, y)
        EncPointer(0, x, y) = MapX.EncPointer(x, y)
        UndoVisible(0, x, y) = MapX.Visible(x, y)
    Next y: Next x
    Me.Show
    frmMDI.Dirty = OldDirt
End Sub

Public Sub DrawMap()
    DrawMapRegion 0, 0, picMap.ScaleHeight, picMap.ScaleWidth
End Sub

Private Sub DrawMapRegion(Top As Integer, Left As Integer, Bottom As Integer, Right As Integer)
    ' Based on bounding coordinates in Pixels, draw the correct number
    ' of tiles the correct way. Only draw the overlaps necessary
    ' (only on the outer most region of the rectangle).
    ' Draw Bottom Layer of entire region, Items, Creatures, Party
    ' then Middle, Top.
    Dim x As Integer, y As Integer, Side As Integer, i As Integer
    Dim rc As Integer
    Dim mx As Integer, my As Integer, XMap As Integer, YMap As Integer
    Dim sx As Integer, sy As Integer
    Dim FromY As Integer, ToY As Integer
    Dim FromX As Integer, ToX As Integer
    Dim EncounterX As Encounter, CreatureX As Creature, ItemX As Item
    SetMapCursor Left, Top, MapX.Left, MapX.Top, FromX, FromY, XMap, YMap
    SetMapCursor Right, Bottom, MapX.Left, MapX.Top, ToX, ToY, XMap, YMap
    FromX = Int(FromX / TileWidth): FromY = Int(FromY / (TileHeight / 3)) + (XMap + YMap) Mod 2
    ToX = Int(ToX / TileWidth) + 1: ToY = Int(ToY / (TileHeight / 3))
    ' Ensure correct Map size is loaded
    frmProject.LoadMapPic MapX, MapScale
    ' Draw Top of Region
    y = FromY
    For x = FromX To ToX - 1
        Side = bdSideTop
        If x = FromX Then
            Side = Side Or bdSideLeft
        End If
        If x = ToX Then
            Side = Side Or bdSideRight
        End If
        DrawTile x, y, Side
    Next x
    ' Draw Middle of Region
    For y = FromY + 1 To ToY
        For x = FromX To ToX - (y Mod 2)
            Side = 0
            If x = FromX And (y Mod 2) = 0 Then
                Side = Side Or bdSideLeft
            End If
            If x = ToX And (y Mod 2) = 0 Then
                Side = Side Or bdSideRight
            End If
            DrawTile x, y, Side
        Next x
    Next y
    ' Draw Bottom of Region
    For y = ToY + 1 To ToY + 2
        For x = FromX To ToX - (y Mod 2)
            If y = ToY + 1 Then
                Side = bdSideFirstBottom
            Else
                Side = bdSideSecondBottom
            End If
            If x = FromX And (y Mod 2) = 0 Then
                Side = Side Or bdSideLeft
            End If
            If x = ToX And (y Mod 2) = 0 Then
                Side = Side Or bdSideRight
            End If
            DrawTile x, y, Side
        Next x
    Next y
    picMap.Refresh
End Sub

Private Sub SizeAndDrawMap()
    MapX.Left = Int((MapX.Width) / 2) + hsbMap.Value - vsbMap.Value - 1
    MapX.Top = -Int((MapX.Width) / 2) + hsbMap.Value + vsbMap.Value - 2
    DrawMap
End Sub

Private Sub LayerTile(Layer As Integer, XMap As Integer, YMap As Integer, AtX As Integer, AtY As Integer, _
    AtWidth As Integer, AtHeight As Integer, AtOffX As Integer, AtOffY As Integer, Gray As Integer)
    Dim c As Integer, Flip As Integer
    Select Case Layer
        Case bdMapBottom
            c = MapX.BottomTile(XMap, YMap)
            If c > 0 Then
                c = MapX.Tiles("L" & c).Pic
            Else
                c = -1
            End If
            Flip = MapX.BottomFlip(XMap, YMap)
            PlotTile c, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip, Gray
        Case bdMapMiddle
            c = MapX.MiddleTile(XMap, YMap)
            If c > 0 Then
                c = MapX.Tiles("L" & c).Pic
                Flip = MapX.MiddleFlip(XMap, YMap)
                PlotTile c, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip, Gray
            End If
        Case bdMapTop
            c = MapX.TopTile(XMap, YMap)
            If c > 0 Then
                c = MapX.Tiles("L" & c).Pic
                Flip = MapX.TopFlip(XMap, YMap)
                PlotTile c, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip, Gray
            End If
        Case bdMapEnc
            PlotTile bdTileEncYellow, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip, Gray
        Case bdMapDim
            PlotTile bdTileDarkGray, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip, Gray
    End Select
End Sub

Private Sub DrawTile(AtX As Integer, AtY As Integer, Side As Integer)
    ' AtX is a Pixel / (TileWidth / 2), AtY is Pixel / (TileHeight / 3)
    Dim c As Integer, mx As Integer, my As Integer
    Dim x As Integer, y As Integer, rc As Long
    Dim OffX As Integer, OffY As Integer
    Dim Width As Integer, Height As Integer
    Dim XMap As Integer, YMap As Integer
    ' Convert AtX and AtY to Map Coordinates
    XMap = MapX.Left + AtX - Int(AtY / 2)
    YMap = MapX.Top + AtX + Int((AtY + 1) / 2) - 1
    x = (AtX * 2 - 1 + (AtY Mod 2)) * (TileWidth / 2)
    y = (AtY - 2) * (TileHeight / 3)
    ' The calc above is spot on. I've double checked it.
    OffX = 0: OffY = 0
    Height = TileHeight: Width = TileWidth
    ' Set Offsets and Width/Height
    If (Side And bdSideTop) > 0 Then
        OffY = (TileHeight / 3) * 2: Height = (TileHeight / 3)
    End If
    If (Side And bdSideLeft) > 0 Then
        OffX = (TileWidth / 2): Width = (TileWidth / 2)
    End If
    If (Side And bdSideFirstBottom) > 0 Then
        Height = (TileHeight / 3) * 2
    End If
    If (Side And bdSideSecondBottom) > 0 Then
        Height = (TileHeight / 3)
    End If
    If (Side And bdSideRight) > 0 Then
        Width = (TileWidth / 2)
    End If
    ' LayerTile: XMap, YMap, x, y, width, height, offx, offy
    ' Plot blank tile if out of bounds
    If XMap < 0 Or YMap < 0 Or XMap > MapX.Width Or YMap > MapX.Height Then
        PlotTile bdTileFlatGray, x + OffX, y + OffY, Width, Height, OffX, OffY, 0, 0
    Else
        If chkTileShow(2).Value = 0 Or MapX.BottomTile(XMap, YMap) = 0 Then
            PlotTile -1, x + OffX, y + OffY, Width, Height, OffX, OffY, 0, 0
        Else
            LayerTile bdMapBottom, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        End If
        If (frmMDI.OptionShowEncounters = True And MapX.EncPointer(XMap, YMap) > 0) Or (PaintLevel = bdLevelEncounter And MapX.EncPointer(XMap, YMap) = EncounterX.Index And EncounterX.Index > 0) Then
            LayerTile bdMapEnc, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        End If
        If chkTileShow(1).Value = 1 Then
            LayerTile bdMapMiddle, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        End If
        If chkTileShow(0).Value = 1 Then
            LayerTile bdMapTop, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        End If
        ' Only draw map objects if scale is 100%
        If MapScale = 1 Then
            DrawTileObjects XMap, YMap
        End If
        ' If drawing Hidden tiles, then show gray layer
        If (PaintTool = bdToolEyeClosed Or PaintTool = bdToolEyeOpen) And MapX.Hidden(XMap, YMap) = True Then
            LayerTile bdMapDim, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        End If
'        LayerTile bdMapDim, XMap, YMap, X + OffX, Y + OffY, Width, Height, OffX, OffY, 0
    End If
End Sub

Private Sub DrawTileObjects(XMap As Integer, YMap As Integer)
    Dim EncounterX As Encounter, CreatureX As Creature, ItemX As Item
    Dim cx As Integer, cy As Integer, n As Integer
    Dim rc As Long
    ' Draw Encounter
    If MapX.EncPointer(XMap, YMap) > 0 Then
        Set EncounterX = MapX.Encounters("E" & MapX.EncPointer(XMap, YMap))
        ' Encounter Items
        For Each ItemX In EncounterX.Items
            If ItemX.MapX = 0 And ItemX.MapY = 0 Then
                PositionItem MapX, EncounterX, ItemX
            End If
            If ItemX.MapX = XMap And ItemX.MapY = YMap And Len(ItemX.PictureFile) > 0 Then
                frmProject.LoadItemPic ItemX
                cx = ((YMap - MapX.Top) + (XMap - MapX.Left)) * 48 + ItemX.TileSpotX
                cy = ((YMap - MapX.Top) - (XMap - MapX.Left)) * 24 - 24 + ItemX.TileSpotY - 24
                rc = BitBlt(picMap.hdc, cx, cy, frmProject.GetItemPicWidth(ItemX.Pic) / 3, frmProject.GetItemPicHeight(ItemX.Pic) / 3, _
                    frmProject.picItem.hdc, 32 * ItemX.Pic - 32, 32, SRCAND)
                rc = BitBlt(picMap.hdc, cx, cy, frmProject.GetItemPicWidth(ItemX.Pic) / 3, frmProject.GetItemPicHeight(ItemX.Pic) / 3, _
                    frmProject.picItem.hdc, 32 * ItemX.Pic - 32, 0, SRCPAINT)
            End If
        Next ItemX
        ' Encounter Creatures
        For Each CreatureX In EncounterX.Creatures
            If CreatureX.MapX = XMap And CreatureX.MapY = YMap Then
                If CreatureX.Pic = 0 Then
                    frmProject.LoadCreaturePic CreatureX
                End If
                If CreatureX.HPNow > 0 Then
                    n = CreatureX.Pic
                    cx = ((YMap - MapX.Top) + (XMap - MapX.Left)) * (TileWidth / 2) + CreatureX.TileSpotX
                    cy = ((YMap - MapX.Top) - (XMap - MapX.Left)) * (TileHeight / 3) - (TileHeight / 3) + CreatureX.TileSpotY - (frmProject.picCMap(n).Height / 2)
                    rc = BitBlt(picMap.hdc, cx, cy, _
                        frmProject.picCMap(n).Width, frmProject.picCMap(n).Height / 2, _
                        frmProject.picCMap(n).hdc, 0, frmProject.picCMap(n).Height / 2, SRCAND)
                    rc = BitBlt(picMap.hdc, cx, cy, _
                        frmProject.picCMap(n).Width, frmProject.picCMap(n).Height / 2, _
                        frmProject.picCMap(n).hdc, 0, 0, SRCPAINT)
                End If
            End If
        Next CreatureX
    End If
End Sub

Private Sub InitGame()
    Dim c As Integer, CreatureX As Creature
    ' Set default PaintMode
    OnLoad = True
    ' Load default Bones picture
    ' Load bones picture for Creature
    Set CreatureX = New Creature
    CreatureX.PictureFile = "bones.bmp"
    frmProject.LoadCreaturePic CreatureX
    ' Set up paint modes
    chkTileShow(0).Value = 1
    chkTileShow(1).Value = 1
    chkTileShow(2).Value = 1
    optTileLayer(2).Value = 1
    optBrushSize(0).Value = 1
    optTool(0).Value = 1
    PaintTool = bdToolPaint
    PaintLevel = bdLevelBottom
    SetPaintMode
    ' Set common scale
    PicSize = Screen.Width / (800 * Screen.TwipsPerPixelX) * 0.87 * 0.4
    ' Set up Default Map Scale
    MapScale = 0.25
    TileWidth = 96 * MapScale
    TileHeight = 72 * MapScale
    SetMapScale 1
    OnLoad = False
End Sub

Private Sub SetMapCursor(ByVal ScreenX As Integer, ByVal ScreenY As Integer, MapLeft As Integer, MapTop As Integer, ToScreenX As Integer, ToScreenY As Integer, ByRef ToMapX As Integer, ByRef ToMapY As Integer)
    ' Converts any ScreenX, ScreenY to true blue MapX and MapY
    Dim TileY8 As Integer, TileY24 As Integer, TileY48 As Integer
    Dim TileX24 As Integer, TileX48 As Integer
    TileY8 = TileHeight / 9: TileY24 = TileY8 * 3: TileY48 = TileY8 * 6
    TileX24 = TileWidth / 4: TileX48 = TileX24 * 2
    If Int(ScreenY / (TileY8 * 2)) Mod 3 = 1 _
        Or (Int(ScreenY / TileY8) Mod 3 = 1 And Int((ScreenX - TileX24) / TileX48) Mod 2 = 0) Then
        ToMapX = MapLeft + Int(ScreenX / TileWidth) - Int(ScreenY / TileY48)
        ToMapY = MapTop + Int(ScreenX / TileWidth) + Int(ScreenY / TileY48)
        ToScreenX = Int(ScreenX / TileWidth) * TileWidth
        ToScreenY = Int(ScreenY / TileY48) * TileY48
    Else
        ToMapX = MapLeft + Int((ScreenX - TileX48) / TileWidth) - Int((ScreenY - TileY24) / TileY48)
        ToMapY = MapTop + Int((ScreenX + TileX48) / TileWidth) + Int((ScreenY - TileY24) / TileY48)
        ToScreenX = Int((ScreenX - TileX48) / TileWidth) * TileWidth + TileX48
        ToScreenY = Int((ScreenY - TileY24) / TileY48) * TileY48 + TileY24
    End If
End Sub

Private Sub SetMapScale(ToSize As Double)
    MapScale = ToSize
    TileWidth = 96 * MapScale
    TileHeight = 72 * MapScale
End Sub

Private Sub PlotCursor()
    Dim c As Integer
    Dim XMap As Integer, YMap As Integer
    Dim x As Integer, y As Integer
    SetMapCursor XClick, YClick, MapX.Left, MapX.Top, x, y, XMap, YMap
    If PointIn(XMap, YMap, 0, 0, MapX.Width, MapX.Height) Then
        ' Draw lines
        lnCursor(0).X1 = x: lnCursor(0).X2 = x + (TileWidth / 2)
        lnCursor(0).Y1 = y + (TileHeight / 3): lnCursor(0).Y2 = y
        lnCursor(1).X1 = x + (TileWidth / 2): lnCursor(1).X2 = x + TileWidth
        lnCursor(1).Y1 = y: lnCursor(1).Y2 = y + (TileHeight / 3)
        lnCursor(2).X1 = x + TileWidth: lnCursor(2).X2 = x + (TileWidth / 2)
        lnCursor(2).Y1 = y + (TileHeight / 3): lnCursor(2).Y2 = y + (TileHeight / 3) * 2
        lnCursor(3).X1 = x + (TileWidth / 2): lnCursor(3).X2 = x
        lnCursor(3).Y1 = y + (TileHeight / 3) * 2: lnCursor(3).Y2 = y + (TileHeight / 3)
        ' Check if pointing to an encounter. If so, show it in hint box
        ' Show MapX and MapY
        If MapX.EncPointer(XMap, YMap) < 1 Then
            frmMDI.ShowMsg "X: " & Format(XMap, "000") & "   Y: " & Format(YMap, "000")
        Else
            frmMDI.ShowMsg "X: " & Format(XMap, "000") & "   Y: " & Format(YMap, "000") & "   Encounter: " & MapX.Encounters("E" & MapX.EncPointer(XMap, YMap)).Name
        End If
    End If
End Sub

Private Sub PlotTile(TileToPlot As Integer, x As Integer, y As Integer, _
    XWidth As Integer, YWidth As Integer, XSrcOff As Integer, YSrcOff As Integer, _
    XFlip As Integer, Gray As Integer)
    Dim rc As Integer
    Dim MaxHeight As Integer, MaxWidth As Integer
    Dim TileX As Integer, TileY As Integer
    ' Draw tile
    If TileToPlot < 0 Then
        Select Case TileToPlot
            Case bdTileBlack ' Pure Black
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    XSrcOff, TileHeight + YSrcOff, SRCAND)
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    XSrcOff, YSrcOff, SRCPAINT)
            Case bdTileGray ' Light Dim
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    TileWidth + XSrcOff, YSrcOff, SRCAND)
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    XSrcOff, YSrcOff, SRCPAINT)
            Case bdTileDarkGray ' Dark Dim
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    TileWidth + XSrcOff, TileHeight + YSrcOff, SRCAND)
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    XSrcOff, YSrcOff, SRCPAINT)
            Case bdTileFlatGray ' Soild Gray
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    XSrcOff, TileHeight + YSrcOff, SRCAND)
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    (TileWidth * 2) + XSrcOff, YSrcOff, SRCPAINT)
            Case bdTileEncYellow ' Map Yellow
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    TileWidth + XSrcOff, YSrcOff, SRCAND)
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picBlack.hdc, _
                    (TileWidth * 2) + XSrcOff, TileHeight + YSrcOff, SRCPAINT)
        End Select
    Else
        ' Set height, width and location of tile in bmp
        MaxHeight = (frmProject.picMap(MapX.Pic).Height / (TileHeight * 2))
        MaxWidth = (frmProject.picMap(MapX.Pic).Width / (TileWidth * 2))
        TileX = TileWidth * Int(TileToPlot / MaxHeight)
        TileY = TileHeight * (TileToPlot Mod MaxHeight)
        If XFlip = True Then
            TileX = frmProject.picMap(MapX.Pic).Width - TileWidth * (TileX / TileWidth) - TileWidth
        End If
        rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picMap(MapX.Pic).hdc, _
            TileX + XSrcOff, TileY + YSrcOff + (frmProject.picMap(MapX.Pic).Height / 2), SRCAND)
        rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, frmProject.picMap(MapX.Pic).hdc, _
            TileX + XSrcOff, TileY + YSrcOff, SRCPAINT)
    End If
End Sub

Private Sub PlotCreature(x As Integer, y As Integer, CreatureX As Creature)
    Dim rc As Integer
    y = y - frmProject.picCMap(CreatureX.Pic).Height / 3
    Select Case CreatureX.TileSpot
        Case 0
            x = x + 8: y = y + 52
        Case 1
            x = x + 32: y = y + 52
        Case 2
            x = x + 56: y = y + 52
        Case 3
            x = x + 32: y = y + 64
        Case 4
            x = x + 32: y = y + 40
    End Select
    rc = BitBlt(picMap.hdc, x, y, _
        frmProject.picCMap(CreatureX.Pic).Width, frmProject.picCMap(CreatureX.Pic).Height / 2, _
        frmProject.picCMap(CreatureX.Pic).hdc, 0, frmProject.picCMap(CreatureX.Pic).Height / 2, SRCAND)
    rc = BitBlt(picMap.hdc, x, y, _
        frmProject.picCMap(CreatureX.Pic).Width, frmProject.picCMap(CreatureX.Pic).Height / 2, _
        frmProject.picCMap(CreatureX.Pic).hdc, 0, 0, SRCPAINT)
End Sub

Private Sub ResizeForm()
    ' If now an icon, do nothing else here
    If OnLoad Or Me.ScaleHeight < 1 Then
        Exit Sub
    End If
    ' Adjust picTile
    picTiles.Height = Me.ScaleHeight - picTiles.Top
    vsbTiles.Height = picTiles.Height - 4
    ListTiles
    ' Adjust size of list boxes for Encounters
    lstEncCreatures.Height = (Me.ScaleHeight - lblEncCreatures.Top) / 2
    lblEncItems.Top = lstEncCreatures.Top + lstEncCreatures.Height
    lstEncItems.Top = lblEncItems.Top + lblEncItems.Height
    lstEncItems.Height = Me.ScaleHeight - lblEncItems.Top - lblEncItems.Height + hsbMap.Height
    ' Adjust horizontal scroll bar
    hsbMap.Top = Me.ScaleHeight - hsbMap.Height
    hsbMap.Width = Me.ScaleWidth - picBox.Left - vsbTiles.Width
    ' Adjust verticle scroll bar
    vsbMap.Left = Me.ScaleWidth - vsbMap.Width
    vsbMap.Height = hsbMap.Top - vsbMap.Top
    ' Adjust map button
    btnMap.Top = vsbMap.Top + vsbMap.Height
    btnMap.Left = vsbMap.Left
    ' Adjust size of picture box
    picBox.Width = Me.ScaleWidth - picBox.Left - vsbTiles.Width
    picBox.Height = Me.ScaleHeight - hsbMap.Height
    picMap.Width = picBox.Width + (TileWidth / 2)
    picMap.Height = picBox.Height + (TileHeight / 3)
    ' Set all controls visible
    vsbMap.Visible = True
    hsbMap.Visible = True
    btnMap.Visible = True
    DrawMap
End Sub

Private Sub btnRedo_Click()
    ApplyRedo
End Sub

Private Sub btnUndo_Click()
    ApplyUndo
End Sub

Private Sub chkTileShow_Click(Index As Integer)
    If chkTileShow(Index).Value = 0 Then
        optTileLayer(Index).Value = 0
    End If
    If OnLoad = False Then
        DrawMap
    End If
End Sub

Private Sub cmbEncounters_Click()
    If cmbEncounters.ListIndex > -1 Then
        Screen.MousePointer = 11
        ListEncThings MapX.Encounters("E" & cmbEncounters.ItemData(cmbEncounters.ListIndex))
        DrawMap
        Screen.MousePointer = 0
    End If
End Sub

Private Sub cmbTileSet_Click()
    If cmbTileSet.ListIndex > -1 Then
        SetTileList
    End If
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub Form_Resize()
    ResizeForm
End Sub

Private Sub hsbMap_Change()
    SizeAndDrawMap
End Sub

Private Sub hsbMap_Scroll()
    SizeAndDrawMap
End Sub

Private Sub optTileLayer_Click(Index As Integer)
    If optTileLayer(Index).Value = True And Index < 3 Then
        chkTileShow(Index).Value = 1
    End If
    PaintLevel = Index
    SetPaintMode
End Sub

Private Sub optTool_Click(Index As Integer)
    PaintTool = Index
    SetPaintMode
End Sub

Private Sub picMap_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    Dim w As Integer, h As Integer
    MouseButton = Button
    XClick = CInt(x)
    YClick = CInt(y)
    If MouseButton = vbLeftButton Then
        MouseDown = True
        If (PaintTool = bdToolEyeOpen Or PaintTool = bdToolEyeClosed) And Shift = 2 Then
            Screen.MousePointer = 11
            For w = 0 To MapX.Width: For h = 0 To MapX.Height
                MapX.Hidden(w, h) = (PaintTool = bdToolEyeClosed)
            Next h: Next w
            DrawMap
            Screen.MousePointer = 0
        ElseIf PaintTool = bdToolErase And Shift = 2 Then
            Screen.MousePointer = 11
            For w = 0 To MapX.Width: For h = 0 To MapX.Height
                MapX.TopTile(w, h) = 0
                MapX.TopFlip(w, h) = 0
                MapX.MiddleTile(w, h) = 0
                MapX.MiddleFlip(w, h) = 0
                MapX.BottomTile(w, h) = 0
                MapX.BottomFlip(w, h) = 0
                MapX.Hidden(w, h) = False
            Next h: Next w
            DrawMap
            Screen.MousePointer = 0
        Else
            PaintTile XClick, YClick
        End If
    Else
        EditEncounter XClick, YClick
    End If
End Sub

Private Sub picMap_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    XClick = CInt(x)
    YClick = CInt(y)
    If Button = vbLeftButton And (PaintTool = bdToolPaint Or PaintTool = bdToolErase Or _
        PaintTool = bdToolEyeOpen Or PaintTool = bdToolEyeClosed) Then
        PaintTile XClick, YClick
    End If
    PlotCursor
End Sub

Private Sub picMap_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    MouseDown = False
    AddUndo
End Sub

Private Sub picTiles_Click()
    SetSelectBox
    If MouseButton = vbRightButton Then
        Set TreeViewX.SelectedItem = TreeViewX.Nodes("M" & MapX.Index & "TilesL" & TileNow.Index)
        frmMDI.SetupMenu frmProject.AreaList, TreeViewX, "M" & MapX.Index & "TilesL" & TileNow.Index
        frmMDI.PopupMenu frmMDI.mnuEdit
    End If
End Sub

Private Sub picTiles_DblClick()
    SetSelectBox
    TileNow.Flip = (TileNow.Flip = False)
    ListTiles
End Sub

Private Sub picTiles_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    XClick = x
    YClick = y
    MouseButton = Button
End Sub

Private Sub vsbMap_Change()
    SizeAndDrawMap
End Sub


Private Sub vsbMap_Scroll()
    SizeAndDrawMap
End Sub

Private Sub vsbTiles_Change()
    ListTiles
    SetSelectBox
End Sub

Private Sub vsbTiles_Scroll()
    ListTiles
    SetSelectBox
End Sub
