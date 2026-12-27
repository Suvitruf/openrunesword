VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Begin VB.Form frmEntryPoint 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Entry Point Properties"
   ClientHeight    =   4005
   ClientLeft      =   45
   ClientTop       =   360
   ClientWidth     =   5925
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   ScaleHeight     =   4005
   ScaleWidth      =   5925
   Begin VB.Frame fraItemProp 
      BorderStyle     =   0  'None
      Height          =   2955
      Index           =   0
      Left            =   120
      TabIndex        =   4
      Top             =   420
      Width           =   5655
      Begin VB.Frame Frame3 
         Caption         =   "Location on Map"
         Height          =   735
         Left            =   3660
         TabIndex        =   19
         Top             =   0
         Width           =   1935
         Begin VB.TextBox txtMapY 
            Height          =   285
            Left            =   1440
            MaxLength       =   5
            TabIndex        =   23
            Text            =   "999"
            Top             =   300
            Width           =   375
         End
         Begin VB.TextBox txtMapX 
            Height          =   285
            Left            =   540
            MaxLength       =   5
            TabIndex        =   22
            Text            =   "999"
            Top             =   300
            Width           =   375
         End
         Begin VB.Label Label1 
            Caption         =   "At X:"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   21
            Top             =   360
            Width           =   375
         End
         Begin VB.Label Label1 
            Caption         =   "At Y:"
            Height          =   195
            Index           =   1
            Left            =   1020
            TabIndex        =   20
            Top             =   360
            Width           =   375
         End
      End
      Begin VB.Frame Frame2 
         Caption         =   "Links To"
         Height          =   2115
         Left            =   3660
         TabIndex        =   10
         Top             =   780
         Width           =   1935
         Begin VB.ComboBox cmbAreas 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   15
            Top             =   480
            Width           =   1695
         End
         Begin VB.ComboBox cmbMaps 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   14
            Top             =   1080
            Width           =   1695
         End
         Begin VB.ComboBox cmbEntryPoints 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   13
            Top             =   1680
            Width           =   1695
         End
         Begin VB.Label lblName 
            Caption         =   "Area"
            Height          =   195
            Index           =   0
            Left            =   120
            TabIndex        =   18
            Top             =   240
            Width           =   615
         End
         Begin VB.Label lblName 
            Caption         =   "Map in Area"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   17
            Top             =   840
            Width           =   1695
         End
         Begin VB.Label lblName 
            Caption         =   "EntryPoint on Map"
            Height          =   195
            Index           =   3
            Left            =   120
            TabIndex        =   16
            Top             =   1440
            Width           =   1695
         End
      End
      Begin VB.Frame Frame1 
         Caption         =   "Description"
         Height          =   2895
         Left            =   60
         TabIndex        =   5
         Top             =   0
         Width           =   3495
         Begin VB.CheckBox chkIsNoExitSign 
            Caption         =   "Hide Exit Sign?"
            Height          =   195
            Left            =   1920
            TabIndex        =   25
            Top             =   240
            Width           =   1395
         End
         Begin VB.ComboBox cmbMapStyle 
            Height          =   315
            Left            =   1755
            Style           =   2  'Dropdown List
            TabIndex        =   24
            Top             =   2460
            Width           =   1620
         End
         Begin VB.TextBox txtDescription 
            Height          =   1155
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   11
            Text            =   "AM_EntryPoint.frx":0000
            Top             =   1020
            Width           =   3255
         End
         Begin VB.ComboBox cmbStyle 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   8
            Top             =   2460
            Width           =   1545
         End
         Begin VB.TextBox txtName 
            Height          =   285
            Left            =   120
            TabIndex        =   6
            Text            =   "123456789012345678901234567890"
            Top             =   480
            Width           =   3225
         End
         Begin VB.Label Label1 
            Caption         =   "Description when enter/exit"
            Height          =   195
            Index           =   21
            Left            =   120
            TabIndex        =   12
            Top             =   780
            Width           =   3135
         End
         Begin VB.Label Label1 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            BackStyle       =   0  'Transparent
            Caption         =   "Style"
            ForeColor       =   &H80000008&
            Height          =   195
            Index           =   0
            Left            =   120
            TabIndex        =   9
            Top             =   2220
            Width           =   675
         End
         Begin VB.Label lblName 
            Caption         =   "Name"
            Height          =   195
            Index           =   1
            Left            =   120
            TabIndex        =   7
            Top             =   240
            Width           =   615
         End
      End
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3540
      TabIndex        =   3
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2340
      TabIndex        =   2
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnApply 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Apply"
      Enabled         =   0   'False
      Height          =   315
      Left            =   4740
      TabIndex        =   1
      Top             =   3600
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabItemProp 
      Height          =   3435
      Left            =   60
      TabIndex        =   0
      Top             =   60
      Width           =   5775
      _ExtentX        =   10186
      _ExtentY        =   6059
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
Attribute VB_Name = "frmEntryPoint"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TileX As Tile
Dim Dirty As Integer
Dim TomeX As Tome
Dim MapX As Map
Dim EntryPointX As EntryPoint

Private Sub InitGame()
    cmbStyle.AddItem "Exit"
    cmbStyle.ItemData(cmbStyle.NewIndex) = 0
    cmbStyle.AddItem "Exit Up"
    cmbStyle.ItemData(cmbStyle.NewIndex) = 1
    cmbStyle.AddItem "Exit Down"
    cmbStyle.ItemData(cmbStyle.NewIndex) = 2
    cmbMapStyle.AddItem "To Town"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 0
    cmbMapStyle.AddItem "To Wilderness"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 1
    cmbMapStyle.AddItem "To Building"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 2
    cmbMapStyle.AddItem "To Dungeon"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 3
End Sub

Public Sub ShowEntryPoint(InTome As Tome, InMap As Map, InEntryPoint As EntryPoint)
    Dim c As Integer, i As Integer, Found As Integer
    Dim MapZ As Map, EntryPointZ As EntryPoint, AreaX As Area
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TomeX = InTome
    Set MapX = InMap
    Set EntryPointX = InEntryPoint
    Me.Caption = "EntryPoint [" & EntryPointX.Name & "]"
    txtName.Text = EntryPointX.Name
    txtDescription.Text = EntryPointX.Description
    For c = 0 To 2
        If cmbStyle.ItemData(c) = EntryPointX.Style Then
            cmbStyle.ListIndex = EntryPointX.Style
        End If
    Next c
    If cmbStyle.ListIndex < 0 Then
        cmbStyle.ListIndex = 0
    End If
    For c = 0 To 3
        If cmbMapStyle.ItemData(c) = EntryPointX.MapStyle Then
            cmbMapStyle.ListIndex = EntryPointX.MapStyle
        End If
    Next c
    If cmbMapStyle.ListIndex < 0 Then
        cmbMapStyle.ListIndex = 0
    End If
    txtMapX.Text = Format(EntryPointX.MapX)
    txtMapY.Text = Format(EntryPointX.MapY)
    chkIsNoExitSign.Value = EntryPointX.IsNoExitSign * CInt(True)
    ' Populate the Area list box
    cmbAreas.Clear
    cmbAreas.AddItem "[Main Menu]"
    cmbAreas.ItemData(cmbAreas.NewIndex) = 0
    cmbAreas.AddItem "[Random]"
    cmbAreas.ItemData(cmbAreas.NewIndex) = -1
    For Each AreaX In frmMDI.Tome.Areas
        cmbAreas.AddItem AreaX.Name
        cmbAreas.ItemData(cmbAreas.NewIndex) = AreaX.Index
    Next AreaX
    ' Find matching Area
    cmbAreas.ListIndex = 0
    For c = 0 To cmbAreas.ListCount - 1
        If EntryPointX.AreaIndex = cmbAreas.ItemData(c) Then
            cmbAreas.ListIndex = c
            If cmbAreas.ItemData(c) < 1 Then
                cmbMaps.Enabled = False
                cmbEntryPoints.Enabled = False
            Else
                cmbAreas_Click
            End If
            Exit For
        End If
    Next c
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub

Private Sub UpdateEntryPoint()
    EntryPointX.Name = txtName.Text
    EntryPointX.Description = txtDescription.Text
    EntryPointX.Style = cmbStyle.ItemData(cmbStyle.ListIndex)
    EntryPointX.MapStyle = cmbMapStyle.ItemData(cmbMapStyle.ListIndex)
    EntryPointX.MapX = Val(txtMapX.Text)
    EntryPointX.MapY = Val(txtMapY.Text)
    EntryPointX.IsNoExitSign = chkIsNoExitSign.Value * CInt(True)
    If cmbAreas.ListIndex > -1 Then
        EntryPointX.AreaIndex = cmbAreas.ItemData(cmbAreas.ListIndex)
    End If
    If cmbMaps.ListIndex > -1 Then
        EntryPointX.MapIndex = cmbMaps.ItemData(cmbMaps.ListIndex)
    End If
    If cmbEntryPoints.ListIndex > -1 Then
        EntryPointX.EntryIndex = cmbEntryPoints.ItemData(cmbEntryPoints.ListIndex)
    End If
    ' Update name in project list
    frmProject.tvwProject.Nodes(Me.Tag).Text = EntryPointX.Name & "(" & EntryPointX.MapX & "," & EntryPointX.MapY & ")"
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
    UpdateEntryPoint
    ShowEntryPoint TomeX, MapX, EntryPointX
End Sub

Private Sub btnCancel_Click()
    Unload Me
End Sub

Private Sub btnOk_Click()
    UpdateEntryPoint
    Unload Me
End Sub

Private Sub chkIsNoExitSign_Click()
    SetDirty True
End Sub

Private Sub cmbAreas_Click()
    Dim c As Integer, i As Integer, Found As Integer, MapZ As Map
    If cmbAreas.ListIndex > -1 Then
        If cmbAreas.ItemData(cmbAreas.ListIndex) < 1 Then
            cmbMaps.Enabled = False
            cmbMaps.ListIndex = -1
            cmbEntryPoints.Enabled = False
            cmbEntryPoints.ListIndex = -1
        Else
            cmbMaps.Enabled = True
            cmbEntryPoints.Enabled = True
            cmbMaps.Clear
            For Each MapZ In TomeX.Areas("A" & cmbAreas.ItemData(cmbAreas.ListIndex)).Plot.Maps
                cmbMaps.AddItem MapZ.Name
                cmbMaps.ItemData(cmbMaps.NewIndex) = MapZ.Index
                If EntryPointX.MapIndex = MapZ.Index Then
                    cmbMaps.ListIndex = cmbMaps.NewIndex
                End If
            Next MapZ
            cmbMaps_Click
        End If
        SetDirty True
    End If
End Sub

Private Sub cmbEntryPoints_Click()
    SetDirty True
End Sub

Private Sub cmbMaps_Click()
    Dim c As Integer, EntryPointZ As EntryPoint
    If cmbMaps.ListIndex > -1 Then
        cmbEntryPoints.Clear
        For Each EntryPointZ In TomeX.Areas("A" & cmbAreas.ItemData(cmbAreas.ListIndex)).Plot.Maps("M" & cmbMaps.ItemData(cmbMaps.ListIndex)).EntryPoints
            cmbEntryPoints.AddItem EntryPointZ.Name
            cmbEntryPoints.ItemData(cmbEntryPoints.NewIndex) = EntryPointZ.Index
            If EntryPointX.EntryIndex = EntryPointZ.Index Then
                cmbEntryPoints.ListIndex = cmbEntryPoints.NewIndex
            End If
        Next EntryPointZ
        SetDirty True
    End If
End Sub

Private Sub cmbMapStyle_Click()
    SetDirty True
End Sub

Private Sub cmbStyle_Click()
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub txtDescription_Change()
    SetDirty True
End Sub

Private Sub txtMapX_Change()
    Limit Me.ActiveControl, 0, bdByte
    If Val(txtMapX.Text) > MapX.Width Then
        txtMapX.Text = Format(MapX.Width)
    End If
    SetDirty True
End Sub

Private Sub txtMapX_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtMapY_Change()
    Limit Me.ActiveControl, 0, bdByte
    If Val(txtMapY.Text) > MapX.Height Then
        txtMapX.Text = Format(MapX.Height)
    End If
    SetDirty True
End Sub

Private Sub txtMapY_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub
