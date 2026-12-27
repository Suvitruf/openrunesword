VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Begin VB.Form frmTileProp 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Tile Properties"
   ClientHeight    =   4410
   ClientLeft      =   2820
   ClientTop       =   4005
   ClientWidth     =   6030
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   4410
   ScaleWidth      =   6030
   Begin VB.Frame fraTileProp 
      BorderStyle     =   0  'None
      Caption         =   "Frame5"
      Height          =   3375
      Index           =   0
      Left            =   120
      TabIndex        =   4
      Top             =   420
      Width           =   5775
      Begin VB.TextBox txtName 
         Height          =   285
         Left            =   120
         TabIndex        =   33
         Text            =   "123456789012345678901234567890"
         Top             =   300
         Width           =   5595
      End
      Begin VB.Frame Frame3 
         Caption         =   "Description"
         Height          =   2655
         Left            =   60
         TabIndex        =   18
         Top             =   660
         Width           =   1935
         Begin VB.PictureBox picTiles 
            AutoRedraw      =   -1  'True
            Height          =   1245
            Index           =   0
            Left            =   120
            ScaleHeight     =   79
            ScaleMode       =   3  'Pixel
            ScaleWidth      =   96
            TabIndex        =   21
            Top             =   1260
            Width           =   1500
            Begin VB.Label lblSee 
               Appearance      =   0  'Flat
               BackColor       =   &H80000005&
               BackStyle       =   0  'Transparent
               ForeColor       =   &H80000008&
               Height          =   195
               Index           =   2
               Left            =   150
               TabIndex        =   23
               Top             =   930
               Width           =   195
            End
            Begin VB.Label lblSee 
               Appearance      =   0  'Flat
               BackColor       =   &H80000005&
               BackStyle       =   0  'Transparent
               ForeColor       =   &H80000008&
               Height          =   195
               Index           =   3
               Left            =   1110
               TabIndex        =   22
               Top             =   930
               Width           =   195
            End
            Begin VB.Shape shpSee 
               FillColor       =   &H00FF0000&
               FillStyle       =   0  'Solid
               Height          =   135
               Index           =   3
               Left            =   1140
               Shape           =   3  'Circle
               Top             =   960
               Width           =   135
            End
            Begin VB.Shape shpSee 
               FillColor       =   &H00FF0000&
               FillStyle       =   0  'Solid
               Height          =   135
               Index           =   0
               Left            =   180
               Shape           =   3  'Circle
               Top             =   360
               Width           =   135
            End
            Begin VB.Shape shpSee 
               FillColor       =   &H00FF0000&
               FillStyle       =   0  'Solid
               Height          =   135
               Index           =   2
               Left            =   180
               Shape           =   3  'Circle
               Top             =   960
               Width           =   135
            End
            Begin VB.Shape shpSee 
               FillColor       =   &H00FF0000&
               FillStyle       =   0  'Solid
               Height          =   135
               Index           =   1
               Left            =   1140
               Shape           =   3  'Circle
               Top             =   360
               Width           =   135
            End
            Begin VB.Line lnSide 
               BorderColor     =   &H0000FFFF&
               BorderWidth     =   2
               Index           =   1
               X1              =   48
               X2              =   96
               Y1              =   24
               Y2              =   48
            End
            Begin VB.Line lnSide 
               BorderColor     =   &H0000FFFF&
               BorderWidth     =   2
               Index           =   3
               X1              =   48
               X2              =   96
               Y1              =   72
               Y2              =   48
            End
            Begin VB.Line lnSide 
               BorderColor     =   &H0000FFFF&
               BorderWidth     =   2
               Index           =   2
               X1              =   0
               X2              =   48
               Y1              =   48
               Y2              =   72
            End
            Begin VB.Line lnSide 
               BorderColor     =   &H0000FFFF&
               BorderWidth     =   2
               Index           =   0
               X1              =   0
               X2              =   48
               Y1              =   48
               Y2              =   24
            End
            Begin VB.Label lblBlocked 
               Appearance      =   0  'Flat
               BackColor       =   &H80000005&
               BackStyle       =   0  'Transparent
               ForeColor       =   &H80000008&
               Height          =   375
               Index           =   2
               Left            =   30
               TabIndex        =   27
               Top             =   750
               Width           =   675
            End
            Begin VB.Label lblBlocked 
               Appearance      =   0  'Flat
               BackColor       =   &H80000005&
               BackStyle       =   0  'Transparent
               ForeColor       =   &H80000008&
               Height          =   375
               Index           =   3
               Left            =   750
               TabIndex        =   26
               Top             =   750
               Width           =   675
            End
            Begin VB.Label lblSee 
               Appearance      =   0  'Flat
               BackColor       =   &H80000005&
               BackStyle       =   0  'Transparent
               ForeColor       =   &H80000008&
               Height          =   195
               Index           =   0
               Left            =   150
               TabIndex        =   25
               Top             =   330
               Width           =   195
            End
            Begin VB.Label lblSee 
               Appearance      =   0  'Flat
               BackColor       =   &H80000005&
               BackStyle       =   0  'Transparent
               ForeColor       =   &H80000008&
               Height          =   195
               Index           =   1
               Left            =   1110
               TabIndex        =   24
               Top             =   330
               Width           =   195
            End
            Begin VB.Label lblBlocked 
               Appearance      =   0  'Flat
               BackColor       =   &H80000005&
               BackStyle       =   0  'Transparent
               ForeColor       =   &H80000008&
               Height          =   375
               Index           =   1
               Left            =   750
               TabIndex        =   28
               Top             =   330
               Width           =   675
            End
            Begin VB.Label lblBlocked 
               Appearance      =   0  'Flat
               BackColor       =   &H80000005&
               BackStyle       =   0  'Transparent
               ForeColor       =   &H80000008&
               Height          =   375
               Index           =   0
               Left            =   30
               TabIndex        =   29
               Top             =   330
               Width           =   675
            End
         End
         Begin VB.ComboBox cmbTileSet 
            Height          =   315
            Left            =   120
            Sorted          =   -1  'True
            Style           =   2  'Dropdown List
            TabIndex        =   20
            Top             =   480
            Width           =   1725
         End
         Begin VB.VScrollBar vsbTilePic 
            Height          =   1245
            Left            =   1620
            TabIndex        =   19
            Top             =   1260
            Width           =   195
         End
         Begin VB.Label Label2 
            Caption         =   "Blocked and Visible"
            Height          =   195
            Left            =   120
            TabIndex        =   31
            Top             =   1020
            Width           =   1455
         End
         Begin VB.Label Label1 
            Caption         =   "Uses Wallpaper"
            Height          =   195
            Left            =   120
            TabIndex        =   30
            Top             =   240
            Width           =   1455
         End
      End
      Begin VB.Frame Frame1 
         Caption         =   "Door Tile"
         Height          =   2655
         Left            =   2100
         TabIndex        =   8
         Top             =   660
         Width           =   1755
         Begin VB.ComboBox cmbSwapTile 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   32
            Top             =   900
            Width           =   1500
         End
         Begin VB.PictureBox picTiles 
            AutoRedraw      =   -1  'True
            Height          =   1245
            Index           =   1
            Left            =   120
            ScaleHeight     =   79
            ScaleMode       =   3  'Pixel
            ScaleWidth      =   96
            TabIndex        =   15
            Top             =   1260
            Width           =   1500
         End
         Begin VB.TextBox txtChance 
            Height          =   285
            Left            =   180
            TabIndex        =   14
            Text            =   "0"
            Top             =   480
            Width           =   375
         End
         Begin VB.CheckBox chkKey 
            Height          =   195
            Index           =   3
            Left            =   720
            TabIndex        =   13
            Top             =   540
            Width           =   195
         End
         Begin VB.CheckBox chkKey 
            Height          =   195
            Index           =   4
            Left            =   900
            TabIndex        =   12
            Top             =   540
            Width           =   195
         End
         Begin VB.CheckBox chkKey 
            Height          =   195
            Index           =   5
            Left            =   1080
            TabIndex        =   11
            Top             =   540
            Width           =   195
         End
         Begin VB.CheckBox chkKey 
            Height          =   195
            Index           =   6
            Left            =   1260
            TabIndex        =   10
            Top             =   540
            Width           =   195
         End
         Begin VB.CheckBox chkKey 
            Height          =   195
            Index           =   7
            Left            =   1440
            TabIndex        =   9
            Top             =   540
            Width           =   195
         End
         Begin VB.Label Label5 
            Caption         =   "% ToOpen"
            Height          =   195
            Left            =   60
            TabIndex        =   17
            Top             =   240
            Width           =   795
         End
         Begin VB.Label Label6 
            Caption         =   "Key Mask"
            Height          =   195
            Left            =   900
            TabIndex        =   16
            Top             =   240
            Width           =   795
         End
      End
      Begin VB.Frame Frame2 
         Caption         =   "Attributes"
         Height          =   2655
         Left            =   3960
         TabIndex        =   5
         Top             =   660
         Width           =   1755
         Begin VB.ComboBox cmbMovementCost 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   38
            Top             =   1980
            Width           =   1500
         End
         Begin VB.ComboBox cmbTerrainType 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   35
            Top             =   1200
            Width           =   1500
         End
         Begin VB.ComboBox cmbStyle 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   6
            Top             =   480
            Width           =   1500
         End
         Begin VB.Label Label7 
            Caption         =   "Movement Cost"
            Height          =   195
            Left            =   120
            TabIndex        =   37
            Top             =   1740
            Width           =   1455
         End
         Begin VB.Label Label4 
            Caption         =   "Terrain Type"
            Height          =   195
            Left            =   120
            TabIndex        =   36
            Top             =   960
            Width           =   1455
         End
         Begin VB.Label Label3 
            Caption         =   "Style"
            Height          =   195
            Left            =   120
            TabIndex        =   7
            Top             =   240
            Width           =   1455
         End
      End
      Begin VB.Label lblName 
         Caption         =   "Name"
         Height          =   195
         Index           =   1
         Left            =   120
         TabIndex        =   34
         Top             =   60
         Width           =   615
      End
   End
   Begin VB.CommandButton btnApply 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Apply"
      Enabled         =   0   'False
      Height          =   315
      Left            =   4860
      TabIndex        =   2
      Top             =   4020
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2460
      TabIndex        =   1
      Top             =   4020
      Width           =   1095
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3660
      TabIndex        =   0
      Top             =   4020
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabTileProp 
      Height          =   3855
      Left            =   60
      TabIndex        =   3
      Top             =   60
      Width           =   5895
      _ExtentX        =   10398
      _ExtentY        =   6800
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   1
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Key             =   ""
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "frmTileProp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim TileX As Tile
Dim Dirty As Integer
Dim MapX As Map

Const bdGeneral As Integer = 1
Const bdTriggers As Integer = 2

Private Sub InitGame()
    Dim c As Integer
    ' Load relative style constants
    c = 0
    Do Until modBD.SetUpTileStyle(c) = ""
        cmbStyle.AddItem modBD.SetUpTileStyle(c)
        cmbStyle.ItemData(cmbStyle.NewIndex) = c
        c = c + 1
    Loop
    ' Load Terrain Types
    c = 0
    Do Until modBD.SetUpTileTerrain(c) = ""
        cmbTerrainType.AddItem modBD.SetUpTileTerrain(c)
        cmbTerrainType.ItemData(cmbTerrainType.NewIndex) = c
        c = c + 1
    Loop
    ' Load Movement Cost
    cmbMovementCost.AddItem "1/10 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 0
    cmbMovementCost.AddItem "2/10 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 1
    cmbMovementCost.AddItem "3/10 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 2
    cmbMovementCost.AddItem "4/10 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 3
    cmbMovementCost.AddItem "1/2 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 4
    cmbMovementCost.AddItem "6/10 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 5
    cmbMovementCost.AddItem "7/10 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 6
    cmbMovementCost.AddItem "8/10 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 7
    cmbMovementCost.AddItem "9/10 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 8
    cmbMovementCost.AddItem "1 Turn"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 9
    cmbMovementCost.AddItem "2 Turns"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 10
    cmbMovementCost.AddItem "3 Turns"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 11
    cmbMovementCost.AddItem "4 Turns"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 12
    cmbMovementCost.AddItem "5 Turns"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 13
    cmbMovementCost.AddItem "10 Turns"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 14
    cmbMovementCost.AddItem "20 Turns"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 15
    cmbMovementCost.AddItem "30 Turns"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 16
    cmbMovementCost.AddItem "40 Turns"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 17
    cmbMovementCost.AddItem "50 Turns"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 18
    cmbMovementCost.AddItem "1/2 Day"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 19
    cmbMovementCost.AddItem "1 Day"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 20
    cmbMovementCost.AddItem "2 Days"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 21
    cmbMovementCost.AddItem "3 Days"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 22
    cmbMovementCost.AddItem "4 Days"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 23
    cmbMovementCost.AddItem "5 Days"
    cmbMovementCost.ItemData(cmbMovementCost.NewIndex) = 24
End Sub

Public Sub ShowTile(InTree As TreeView, InMap As Map, InTile As Tile)
    Dim c As Integer, TileSetX As TileSet, TileZ As Tile
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set TileX = InTile
    Set MapX = InMap
    ' Show General
    Me.Caption = "Tile [" & TileX.Name & "]"
    txtName.Text = TileX.Name
    cmbTileSet.AddItem "<None>"
    cmbTileSet.ItemData(cmbTileSet.NewIndex) = 0
    cmbTileSet.ListIndex = 0
    For Each TileSetX In MapX.TileSets
        cmbTileSet.AddItem TileSetX.Name
        cmbTileSet.ItemData(cmbTileSet.NewIndex) = TileSetX.Index
        If TileX.TileSet = TileSetX.Index Then
            cmbTileSet.ListIndex = cmbTileSet.NewIndex
        End If
    Next TileSetX
    For c = 0 To 3
        shpSee(c).FillStyle = 1 + TileX.See(c)
        lnSide(c).Visible = TileX.Blocked(c)
    Next c
    ' Show SwapTile
    txtChance.Text = TileX.Chance
    For c = 3 To 7
        chkKey(c).Value = TileX.KeyBit(c) * CInt(True)
    Next c
    cmbSwapTile.AddItem "<None>"
    cmbSwapTile.ItemData(cmbSwapTile.NewIndex) = 0
    cmbSwapTile.ListIndex = 0
    For Each TileZ In MapX.Tiles
        If TileX.Index <> TileZ.Index Then
            cmbSwapTile.AddItem TileZ.Name
            cmbSwapTile.ItemData(cmbSwapTile.NewIndex) = TileZ.Index
            If TileX.SwapTile = TileZ.Index Then
                cmbSwapTile.ListIndex = cmbSwapTile.NewIndex
            End If
        End If
    Next TileZ
    ' Show Magic Paint
    cmbStyle.ListIndex = 0
    For c = 0 To cmbStyle.ListCount - 1
        If TileX.Style = cmbStyle.ItemData(c) Then
            cmbStyle.ListIndex = c
        End If
    Next c
    ' Show Terrain Type
    cmbTerrainType.ListIndex = 0
    For c = 0 To cmbTerrainType.ListCount - 1
        If TileX.TerrainType = cmbTerrainType.ItemData(c) Then
            cmbTerrainType.ListIndex = c
        End If
    Next c
    ' Show Movement Cost
    cmbMovementCost.ListIndex = 0
    For c = 0 To cmbMovementCost.ListCount - 1
        If TileX.MovementCost = cmbMovementCost.ItemData(c) Then
            cmbMovementCost.ListIndex = c
        End If
    Next c
    ' List Tile Pictures
    frmProject.LoadMapPic MapX, 1
    vsbTilePic.Max = (frmProject.picMap(MapX.Pic).Height / 72) / 2 * (frmProject.picMap(MapX.Pic).Width / 96) / 2
    vsbTilePic.Value = TileX.Pic
    ShowTilePic 0, vsbTilePic.Value
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub

Private Sub ShowTilePic(Index As Integer, PicToShow As Integer)
    Dim rc As Integer, MaxHeight As Integer, MaxWidth As Integer
    Dim x As Integer, y As Integer
    MaxHeight = (frmProject.picMap(MapX.Pic).Height / 72) / 2
    MaxWidth = (frmProject.picMap(MapX.Pic).Width / 96) / 2
    x = 96 * Int(PicToShow / MaxHeight)
    y = 72 * (PicToShow Mod MaxHeight)
    picTiles(Index).Cls
    rc = BitBlt(picTiles(Index).hdc, 0, 0, 96, 72, _
        frmProject.picMap(MapX.Pic).hdc, x, (frmProject.picMap(MapX.Pic).Height) / 2 + y, SRCAND)
    rc = BitBlt(picTiles(Index).hdc, 0, 0, 96, 72, _
        frmProject.picMap(MapX.Pic).hdc, x, y, SRCPAINT)
    picTiles(Index).Refresh
End Sub

Private Sub UpdateTile()
    Dim c As Integer
    ' General
    TileX.Name = txtName.Text
    TileX.TileSet = cmbTileSet.ItemData(cmbTileSet.ListIndex)
    TileX.Pic = vsbTilePic.Value
    For c = 0 To 3
        TileX.See(c) = shpSee(c).FillStyle - 1
        TileX.Blocked(c) = lnSide(c).Visible
    Next c
    ' SwapTile
    TileX.Chance = Val(txtChance.Text)
    For c = 3 To 7
        TileX.KeyBit(c) = chkKey(c).Value * CInt(True)
    Next c
    TileX.SwapTile = cmbSwapTile.ItemData(cmbSwapTile.ListIndex)
    ' Magic Paint
    TileX.Style = cmbStyle.ItemData(cmbStyle.ListIndex)
    ' Terrain Type
    TileX.TerrainType = cmbTerrainType.ItemData(cmbTerrainType.ListIndex)
    ' Movement Cost
    TileX.MovementCost = cmbMovementCost.ItemData(cmbMovementCost.ListIndex)
    ' Update Project
    TreeViewX.Nodes(Me.Tag).Text = TileX.Name
    ShowTile TreeViewX, MapX, TileX
    SetDirty False
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Private Sub btnApply_Click()
    UpdateTile
    ShowTile TreeViewX, MapX, TileX
End Sub

Private Sub btnCancel_Click()
    Unload Me
End Sub

Private Sub btnOk_Click()
    UpdateTile
    Unload Me
End Sub

Private Sub cmbMovementCost_Click()
    SetDirty True
End Sub

Private Sub cmbStyle_Click()
    SetDirty True
End Sub

Private Sub cmbSwapTile_Click()
    If cmbSwapTile.ListIndex > 0 Then
        ShowTilePic 1, MapX.Tiles("L" & cmbSwapTile.ItemData(cmbSwapTile.ListIndex)).Pic
    Else
        picTiles(1).Cls
    End If
End Sub

Private Sub cmbTerrainType_Click()
    SetDirty True
End Sub

Private Sub cmbTileSet_Click()
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lblBlocked_Click(Index As Integer)
    lnSide(Index).Visible = Not lnSide(Index).Visible
    SetDirty True
End Sub

Private Sub lblSee_Click(Index As Integer)
    shpSee(Index).FillStyle = Abs(shpSee(Index).FillStyle - 1)
    SetDirty True
End Sub

Private Sub tabTileProp_Click()
    Select Case tabTileProp.SelectedItem.Tag
        Case bdGeneral
            fraTileProp(0).ZOrder 0
    End Select
End Sub

Private Sub txtChance_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtChance_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub

Private Sub vsbTilePic_Change()
    ShowTilePic 0, vsbTilePic.Value
    SetDirty True
End Sub
