VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form frmMapProp 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Map Properties"
   ClientHeight    =   4485
   ClientLeft      =   45
   ClientTop       =   360
   ClientWidth     =   6090
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MDIChild        =   -1  'True
   MinButton       =   0   'False
   ScaleHeight     =   299
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   406
   Begin VB.Frame fraMap 
      BorderStyle     =   0  'None
      Height          =   3435
      Index           =   0
      Left            =   120
      TabIndex        =   4
      Top             =   420
      Width           =   5835
      Begin VB.OptionButton optIsNoRunes 
         Caption         =   "Off"
         Height          =   195
         Index           =   1
         Left            =   4920
         TabIndex        =   90
         Top             =   0
         Width           =   555
      End
      Begin VB.OptionButton optIsNoRunes 
         Caption         =   "On"
         Height          =   195
         Index           =   0
         Left            =   4260
         TabIndex        =   89
         Top             =   0
         Width           =   555
      End
      Begin VB.Frame Frame5 
         Caption         =   "Tiles"
         Height          =   915
         Left            =   60
         TabIndex        =   76
         Top             =   2460
         Width           =   3195
         Begin VB.CheckBox chkIsNoTiles 
            Caption         =   "No Tiles?"
            Enabled         =   0   'False
            Height          =   195
            Left            =   930
            TabIndex        =   88
            Top             =   180
            Width           =   1020
         End
         Begin VB.CheckBox chkAutoGenTiles 
            Caption         =   "Make Tiles?"
            Height          =   195
            Left            =   1950
            TabIndex        =   80
            Top             =   180
            Width           =   1185
         End
         Begin VB.CommandButton btnBrowse 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Browse..."
            Height          =   315
            Left            =   1980
            TabIndex        =   78
            Top             =   480
            Width           =   1095
         End
         Begin VB.TextBox txtPictureFile 
            Height          =   285
            Left            =   120
            TabIndex        =   77
            Text            =   "Text1"
            Top             =   480
            Width           =   1755
         End
         Begin VB.Label Label1 
            Caption         =   "FileName"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   79
            Top             =   240
            Width           =   765
         End
      End
      Begin VB.Frame Frame2 
         Caption         =   "Runes"
         Height          =   3375
         Left            =   3360
         TabIndex        =   35
         Top             =   0
         Width           =   2415
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   19
            Left            =   1920
            TabIndex        =   74
            Text            =   "999"
            Top             =   3000
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   18
            Left            =   1920
            TabIndex        =   72
            Text            =   "999"
            Top             =   2700
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   17
            Left            =   1920
            TabIndex        =   70
            Text            =   "999"
            Top             =   2400
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   16
            Left            =   1920
            TabIndex        =   68
            Text            =   "999"
            Top             =   2100
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   15
            Left            =   1920
            TabIndex        =   66
            Text            =   "999"
            Top             =   1800
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   14
            Left            =   1920
            TabIndex        =   64
            Text            =   "999"
            Top             =   1500
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   13
            Left            =   1920
            TabIndex        =   62
            Text            =   "999"
            Top             =   1200
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   12
            Left            =   1920
            TabIndex        =   60
            Text            =   "999"
            Top             =   900
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   11
            Left            =   1920
            TabIndex        =   58
            Text            =   "999"
            Top             =   600
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   10
            Left            =   1920
            TabIndex        =   56
            Text            =   "999"
            Top             =   300
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   9
            Left            =   720
            TabIndex        =   54
            Text            =   "999"
            Top             =   3000
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   8
            Left            =   720
            TabIndex        =   52
            Text            =   "999"
            Top             =   2700
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   7
            Left            =   720
            TabIndex        =   50
            Text            =   "999"
            Top             =   2400
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   6
            Left            =   720
            TabIndex        =   48
            Text            =   "999"
            Top             =   2100
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   5
            Left            =   720
            TabIndex        =   46
            Text            =   "999"
            Top             =   1800
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   4
            Left            =   720
            TabIndex        =   44
            Text            =   "999"
            Top             =   1500
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   3
            Left            =   720
            TabIndex        =   42
            Text            =   "999"
            Top             =   1200
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   2
            Left            =   720
            TabIndex        =   40
            Text            =   "999"
            Top             =   900
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   1
            Left            =   720
            TabIndex        =   38
            Text            =   "999"
            Top             =   600
            Width           =   375
         End
         Begin VB.TextBox txtRune 
            Height          =   285
            Index           =   0
            Left            =   720
            MaxLength       =   3
            TabIndex        =   36
            Text            =   "999"
            Top             =   300
            Width           =   375
         End
         Begin VB.Label lblRune 
            Caption         =   "Eternium"
            Height          =   195
            Index           =   19
            Left            =   1200
            TabIndex        =   75
            Top             =   3060
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Dreams"
            Height          =   195
            Index           =   18
            Left            =   1200
            TabIndex        =   73
            Top             =   2760
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Abyss"
            Height          =   195
            Index           =   17
            Left            =   1200
            TabIndex        =   71
            Top             =   2460
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Twilight"
            Height          =   195
            Index           =   16
            Left            =   1200
            TabIndex        =   69
            Top             =   2160
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Animal"
            Height          =   195
            Index           =   15
            Left            =   1200
            TabIndex        =   67
            Top             =   1860
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Fish"
            Height          =   195
            Index           =   14
            Left            =   1200
            TabIndex        =   65
            Top             =   1560
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Man"
            Height          =   195
            Index           =   13
            Left            =   1200
            TabIndex        =   63
            Top             =   1260
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Insect"
            Height          =   195
            Index           =   12
            Left            =   1200
            TabIndex        =   61
            Top             =   960
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Space"
            Height          =   195
            Index           =   11
            Left            =   1200
            TabIndex        =   59
            Top             =   660
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Suns"
            Height          =   195
            Index           =   10
            Left            =   1200
            TabIndex        =   57
            Top             =   360
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Moons"
            Height          =   195
            Index           =   9
            Left            =   120
            TabIndex        =   55
            Top             =   3060
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Time"
            Height          =   195
            Index           =   8
            Left            =   120
            TabIndex        =   53
            Top             =   2760
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Air"
            Height          =   195
            Index           =   7
            Left            =   120
            TabIndex        =   51
            Top             =   2460
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Water"
            Height          =   195
            Index           =   6
            Left            =   120
            TabIndex        =   49
            Top             =   2160
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Earth"
            Height          =   195
            Index           =   5
            Left            =   120
            TabIndex        =   47
            Top             =   1860
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Fire"
            Height          =   195
            Index           =   4
            Left            =   120
            TabIndex        =   45
            Top             =   1560
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Nectar"
            Height          =   195
            Index           =   3
            Left            =   120
            TabIndex        =   43
            Top             =   1260
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Oil"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   41
            Top             =   960
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Bile"
            Height          =   195
            Index           =   1
            Left            =   120
            TabIndex        =   39
            Top             =   660
            Width           =   675
         End
         Begin VB.Label lblRune 
            Caption         =   "Blood"
            Height          =   195
            Index           =   0
            Left            =   120
            TabIndex        =   37
            Top             =   360
            Width           =   675
         End
      End
      Begin VB.Frame Frame1 
         Caption         =   "Description"
         Height          =   2415
         Left            =   60
         TabIndex        =   5
         Top             =   0
         Width           =   3195
         Begin VB.ComboBox cmbMapStyle 
            Height          =   315
            Left            =   1080
            Style           =   2  'Dropdown List
            TabIndex        =   81
            Top             =   1980
            Width           =   1620
         End
         Begin VB.TextBox txtWidth 
            Height          =   285
            Left            =   2160
            TabIndex        =   32
            Text            =   "999"
            Top             =   480
            Width           =   375
         End
         Begin VB.TextBox txtHeight 
            Height          =   285
            Left            =   2700
            TabIndex        =   31
            Text            =   "999"
            Top             =   480
            Width           =   375
         End
         Begin VB.TextBox txtComments 
            Height          =   870
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   9
            Text            =   "Am_MapProp.frx":0000
            Top             =   1035
            Width           =   2955
         End
         Begin VB.TextBox txtName 
            Height          =   285
            Left            =   120
            TabIndex        =   8
            Text            =   "123456789012345678901234567890"
            Top             =   480
            Width           =   1935
         End
         Begin VB.Label Label1 
            Caption         =   "Map Style"
            Height          =   195
            Index           =   3
            Left            =   240
            TabIndex        =   82
            Top             =   2040
            Width           =   795
         End
         Begin VB.Label Label1 
            Caption         =   "Width"
            Height          =   195
            Index           =   0
            Left            =   2040
            TabIndex        =   34
            Top             =   240
            Width           =   555
         End
         Begin VB.Label Label1 
            Caption         =   "Height"
            Height          =   195
            Index           =   1
            Left            =   2580
            TabIndex        =   33
            Top             =   240
            Width           =   555
         End
         Begin VB.Label Label1 
            Caption         =   "Comments"
            Height          =   195
            Index           =   7
            Left            =   120
            TabIndex        =   7
            Top             =   810
            Width           =   1215
         End
         Begin VB.Label lblName 
            Caption         =   "Name"
            Height          =   195
            Index           =   2
            Left            =   120
            TabIndex        =   6
            Top             =   240
            Width           =   615
         End
      End
   End
   Begin VB.Frame fraMap 
      BorderStyle     =   0  'None
      Height          =   3435
      Index           =   2
      Left            =   120
      TabIndex        =   16
      Top             =   420
      Width           =   5835
      Begin VB.Frame Frame4 
         Caption         =   "Settings"
         Height          =   3375
         Left            =   3180
         TabIndex        =   20
         Top             =   0
         Width           =   2595
         Begin VB.CheckBox chkReGenAppend 
            Caption         =   "Append to Existing Map?"
            Height          =   255
            Left            =   300
            TabIndex        =   87
            Top             =   540
            Width           =   2115
         End
         Begin VB.TextBox txtDefaultEncounters 
            Height          =   285
            Left            =   1560
            TabIndex        =   25
            Text            =   "Text1"
            Top             =   2400
            Width           =   615
         End
         Begin VB.TextBox txtDefaultHeight 
            Height          =   285
            Left            =   1560
            TabIndex        =   24
            Text            =   "Text1"
            Top             =   1665
            Width           =   615
         End
         Begin VB.TextBox txtDefaultWidth 
            Height          =   285
            Left            =   1560
            TabIndex        =   22
            Text            =   "Text1"
            Top             =   1245
            Width           =   615
         End
         Begin VB.Label Label3 
            Alignment       =   1  'Right Justify
            Caption         =   "Total Encounters"
            Height          =   195
            Left            =   240
            TabIndex        =   26
            Top             =   2460
            Width           =   1215
         End
         Begin VB.Label Label6 
            Alignment       =   1  'Right Justify
            Caption         =   "Approx. Height"
            Height          =   195
            Left            =   300
            TabIndex        =   23
            Top             =   1725
            Width           =   1155
         End
         Begin VB.Label Label5 
            Alignment       =   1  'Right Justify
            Caption         =   "Approx. Width"
            Height          =   195
            Left            =   300
            TabIndex        =   21
            Top             =   1305
            Width           =   1155
         End
      End
      Begin VB.Frame Frame3 
         Caption         =   "ReGenerate Map"
         Height          =   3375
         Left            =   60
         TabIndex        =   17
         Top             =   0
         Width           =   3015
         Begin VB.ComboBox cmbPartySize 
            Height          =   315
            Left            =   600
            Style           =   2  'Dropdown List
            TabIndex        =   84
            Top             =   540
            Width           =   1620
         End
         Begin VB.ComboBox cmbPartyAvgLevel 
            Height          =   315
            Left            =   600
            Style           =   2  'Dropdown List
            TabIndex        =   83
            Top             =   1140
            Width           =   1620
         End
         Begin VB.ComboBox cmbDefaultStyle 
            Height          =   315
            Left            =   600
            Style           =   2  'Dropdown List
            TabIndex        =   27
            Top             =   1860
            Width           =   1575
         End
         Begin VB.CheckBox chkReGen 
            Caption         =   "ReGenerate upon first entry?"
            Height          =   255
            Left            =   420
            TabIndex        =   19
            Top             =   2400
            Width           =   2475
         End
         Begin VB.CommandButton btnReGen 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "ReGen Now"
            Height          =   315
            Left            =   900
            TabIndex        =   18
            Top             =   2880
            Width           =   1095
         End
         Begin VB.Label Label7 
            Caption         =   "Party Size"
            Height          =   195
            Left            =   600
            TabIndex        =   86
            Top             =   300
            Width           =   1395
         End
         Begin VB.Label Label4 
            Caption         =   "Party Avg Level"
            Height          =   195
            Left            =   600
            TabIndex        =   85
            Top             =   900
            Width           =   1395
         End
         Begin VB.Label Label2 
            Caption         =   "Generate Style"
            Height          =   195
            Left            =   600
            TabIndex        =   28
            Top             =   1620
            Width           =   1575
         End
      End
   End
   Begin VB.Frame fraMap 
      BorderStyle     =   0  'None
      Height          =   3435
      Index           =   1
      Left            =   180
      TabIndex        =   10
      Top             =   420
      Width           =   5775
      Begin VB.CommandButton btnPaste 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Paste"
         Height          =   315
         Left            =   4620
         TabIndex        =   30
         Top             =   1800
         Width           =   1095
      End
      Begin VB.CommandButton btnCopy 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Copy"
         Height          =   315
         Left            =   4620
         TabIndex        =   29
         Top             =   1380
         Width           =   1095
      End
      Begin VB.ListBox lstThings 
         Height          =   2985
         Left            =   0
         TabIndex        =   14
         Top             =   360
         Width           =   4515
      End
      Begin VB.CommandButton btnEdit 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Edit..."
         Height          =   315
         Left            =   4620
         TabIndex        =   13
         Top             =   2400
         Width           =   1095
      End
      Begin VB.CommandButton btnInsert 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "New"
         Height          =   315
         Left            =   4620
         TabIndex        =   12
         Top             =   360
         Width           =   1095
      End
      Begin VB.CommandButton btnCut 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Cut"
         Height          =   315
         Left            =   4620
         TabIndex        =   11
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label lblAttached 
         Caption         =   "Themes Attached to Map"
         Height          =   195
         Left            =   0
         TabIndex        =   15
         Top             =   60
         Width           =   4335
      End
   End
   Begin MSComDlg.CommonDialog dlgFile 
      Left            =   60
      Top             =   3900
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.CommandButton btnApply 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Apply"
      Enabled         =   0   'False
      Height          =   315
      Left            =   4905
      TabIndex        =   2
      Top             =   4080
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2505
      TabIndex        =   1
      Top             =   4080
      Width           =   1095
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3705
      TabIndex        =   0
      Top             =   4080
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabMapProp 
      Height          =   3915
      Left            =   60
      TabIndex        =   3
      Top             =   60
      Width           =   5955
      _ExtentX        =   10504
      _ExtentY        =   6906
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   6
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab2 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Encounters"
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab3 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "TileSets"
            Object.Tag             =   "3"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab4 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Tiles"
            Object.Tag             =   "4"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab5 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Themes"
            Object.Tag             =   "7"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab6 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "ReGen"
            Object.Tag             =   "6"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "frmMapProp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim MapX As Map
Dim Dirty As Integer
' Height and Width of Picture in Tile Units (96x72)
Dim PicHeight As Integer, PicWidth As Integer

Const bdGeneral As Integer = 1
Const bdEncounters As Integer = 2
Const bdTileSets As Integer = 3
Const bdTiles As Integer = 4
Const bdEntryPoints = 5
Const bdReGen = 6
Const bdThemes = 7

Private Sub InitGame()
    ' ReGen Map Style
    cmbDefaultStyle.AddItem "Tetris Spin"
    cmbDefaultStyle.ItemData(cmbDefaultStyle.NewIndex) = 0
    cmbDefaultStyle.AddItem "Cavern Sprawl"
    cmbDefaultStyle.ItemData(cmbDefaultStyle.NewIndex) = 1
    cmbDefaultStyle.AddItem "Bubble Tubes"
    cmbDefaultStyle.ItemData(cmbDefaultStyle.NewIndex) = 2
    cmbDefaultStyle.AddItem "Rectangles"
    cmbDefaultStyle.ItemData(cmbDefaultStyle.NewIndex) = 3
    cmbDefaultStyle.AddItem "Huge Cavern"
    cmbDefaultStyle.ItemData(cmbDefaultStyle.NewIndex) = 4
    cmbDefaultStyle.AddItem "<None>"
    cmbDefaultStyle.ItemData(cmbDefaultStyle.NewIndex) = 5
    ' Map Style
    cmbMapStyle.AddItem "Town"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 0
    cmbMapStyle.AddItem "Wilderness"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 1
    cmbMapStyle.AddItem "Building"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 2
    cmbMapStyle.AddItem "Dungeon"
    cmbMapStyle.ItemData(cmbMapStyle.NewIndex) = 3
    ' Party Size
    cmbPartySize.AddItem "Solo"
    cmbPartySize.ItemData(cmbPartySize.NewIndex) = 0
    cmbPartySize.AddItem "1-3"
    cmbPartySize.ItemData(cmbPartySize.NewIndex) = 1
    cmbPartySize.AddItem "4-6"
    cmbPartySize.ItemData(cmbPartySize.NewIndex) = 2
    cmbPartySize.AddItem "7-9"
    cmbPartySize.ItemData(cmbPartySize.NewIndex) = 3
    ' Party Avg Level
    cmbPartyAvgLevel.AddItem "1-3"
    cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.NewIndex) = 0
    cmbPartyAvgLevel.AddItem "4-6"
    cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.NewIndex) = 1
    cmbPartyAvgLevel.AddItem "7-10"
    cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.NewIndex) = 2
    cmbPartyAvgLevel.AddItem "10+"
    cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.NewIndex) = 3
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Private Sub SetPictureFile()
    Dim bmTiles As BITMAPINFO, hMemTiles As Long, TransparentRGB As Long
    On Error Resume Next
    dlgFile.FileName = App.Path & "\Data\Graphics\Tiles\*.bmp"
    dlgFile.CancelError = True
    dlgFile.Filter = "Bitmaps (*.bmp)|*.bmp|All Files (*.*)|*.*"
    dlgFile.FilterIndex = 1
    dlgFile.Flags = &H2000&
    dlgFile.ShowOpen
    If Err.Number = cdlCancel Then
        Exit Sub
    End If
    ' Depending on file chosen, get other files
    txtPictureFile.Text = dlgFile.FileTitle
    frmMDI.ShowMsg "Loading TileSet " & txtPictureFile.Text & "..."
    ' Load TileSet bitmap
    ReadBitmapFile txtPictureFile.Text, bmTiles, hMemTiles, TransparentRGB
    ' Set Height and Width defaults
    PicHeight = Int(bmTiles.bmiHeader.biHeight / 72)
    PicWidth = Int(bmTiles.bmiHeader.biWidth / 96)
End Sub

Private Sub GenerateMap()
    Dim c As Integer, Found As Integer
    Screen.MousePointer = 11
    If UpdateMap Then
        modDungeonMaker.MakeMap MapX, True
        ShowMap frmProject.tvwProject, MapX
        frmMDI.OpenArea frmMDI.Area
        ' If MapX.Graphic is open, repaint it.
        For c = 0 To Forms.Count - 1
            If Forms(c).Tag = Me.Tag & "Graphic" Then
                If Forms(c).WindowState <> 1 Then
                    Forms(c).ShowMap TreeViewX, MapX
                    Forms(c).DrawMap
                End If
                Exit For
            End If
        Next c
        Screen.MousePointer = 0
    End If
End Sub

Private Function UpdateMap() As Integer
    Dim c As Integer, TileX As Tile, FileName As String
    ' Validate the Picture File
    FileName = Dir(frmMDI.Tome.FullPath & "\" & txtPictureFile.Text)
    If FileName = "" Or frmMDI.Tome.FullPath = "" Then
        FileName = Dir(App.Path & "\data\graphics\tiles\" & txtPictureFile.Text)
    Else
        FileName = Dir(frmMDI.Tome.FullPath & "\" & txtPictureFile.Text)
    End If
    If FileName = "" Then
        frmMDI.ShowMsg "Invalid Picture File Name " & txtPictureFile.Text
        UpdateMap = False
        Exit Function
    End If
    ' Update other properties
    MapX.Name = txtName.Text
    MapX.Width = Greatest(Val(txtWidth.Text) - 1, 0)
    MapX.Height = Greatest(Val(txtHeight.Text) - 1, 0)
    MapX.PictureFile = txtPictureFile.Text
    MapX.Comments = txtComments.Text
    MapX.MapStyle = cmbMapStyle.ItemData(cmbMapStyle.ListIndex)
    MapX.PartySize = cmbPartySize.ItemData(cmbPartySize.ListIndex)
    MapX.PartyAvgLevel = cmbPartyAvgLevel.ItemData(cmbPartyAvgLevel.ListIndex)
    For c = 0 To 19
        MapX.Runes(c) = CInt(txtRune(c).Text)
    Next c
    MapX.DefaultStyle = cmbDefaultStyle.ListIndex
    MapX.IsNoTiles = chkIsNoTiles.Value * CInt(True)
    If optIsNoRunes(0).Value = True Then
        MapX.IsNoRunes = False
    Else
        MapX.IsNoRunes = True
    End If
    MapX.GenerateUponEntry = chkReGen.Value * CInt(True)
    MapX.GenerateAppend = chkReGenAppend.Value * CInt(True)
    MapX.DefaultWidth = Greatest(Val(txtDefaultWidth.Text) - 1, 0)
    MapX.DefaultHeight = Greatest(Val(txtDefaultHeight.Text) - 1, 0)
    MapX.DefaultEncounters = Greatest(Val(txtDefaultEncounters.Text), 1)
    ' If Auto-Generating a list of tiles, do that now.
    If chkAutoGenTiles.Value = 1 Then
        Screen.MousePointer = 11
        frmProject.LoadMapPic MapX, 1
        ' Delete old tiles
        For Each TileX In MapX.Tiles
            MapX.RemoveTile "L" & TileX.Index
        Next TileX
        For c = 0 To (frmProject.picMap(MapX.Pic).Height / 72) / 2 * (frmProject.picMap(MapX.Pic).Width / 96) / 2
            Set TileX = MapX.AddTile
            TileX.Pic = c
        Next c
        chkAutoGenTiles.Value = 0
        frmMDI.OpenArea frmMDI.Area
        Screen.MousePointer = 0
    End If
    ' Update name in project list
    TreeViewX.Nodes(Me.Tag).Text = MapX.Name
    SetDirty False
    UpdateMap = True
End Function

Public Sub ShowMap(InTree As TreeView, InMap As Map)
    Dim c As Integer
    Dim OldDirt As Integer
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set MapX = InMap
    Me.Caption = "Map [" & MapX.Name & "]"
    txtName.Text = MapX.Name
    txtWidth.Text = Format(MapX.Width + 1)
    txtHeight.Text = Format(MapX.Height + 1)
    txtPictureFile.Text = MapX.PictureFile
    cmbPartySize.ListIndex = MapX.PartySize
    cmbPartyAvgLevel.ListIndex = MapX.PartyAvgLevel
    cmbMapStyle.ListIndex = MapX.MapStyle
    txtComments.Text = MapX.Comments
    For c = 0 To 19
        txtRune(c).Text = Format(MapX.Runes(c))
    Next c
    cmbDefaultStyle.ListIndex = 0
    For c = 0 To cmbDefaultStyle.ListCount - 1
        If cmbDefaultStyle.ItemData(c) = MapX.DefaultStyle Then
            cmbDefaultStyle.ListIndex = c
            Exit For
        End If
    Next c
    chkIsNoTiles.Value = MapX.IsNoTiles * CInt(True)
    chkReGen.Value = MapX.GenerateUponEntry * CInt(True)
    chkReGenAppend.Value = MapX.GenerateAppend * CInt(True)
    txtDefaultWidth.Text = Format(MapX.DefaultWidth + 1)
    txtDefaultHeight.Text = Format(MapX.DefaultHeight + 1)
    txtDefaultEncounters.Text = Format(MapX.DefaultEncounters)
    If MapX.IsNoRunes = False Then
        optIsNoRunes(0).Value = True
    Else
        optIsNoRunes(1).Value = True
    End If
    For c = 0 To 19
        txtRune(c).Enabled = optIsNoRunes(0).Value
        lblRune(c).Enabled = optIsNoRunes(0).Value
    Next c
    chkAutoGenTiles.Value = 0
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub


Public Sub ListThemes()
    Dim c As Integer
    If tabMapProp.SelectedItem.Tag = bdThemes Then
        lblAttached.Caption = "Themes Attached to Map"
        lstThings.Clear
        For c = 1 To MapX.Themes.Count
            lstThings.AddItem MapX.Themes(c).Name
            lstThings.ItemData(lstThings.NewIndex) = MapX.Themes(c).Index
        Next c
    End If
End Sub

Public Sub ListTiles()
    Dim c As Integer
    If tabMapProp.SelectedItem.Tag = bdTiles Then
        lblAttached.Caption = "Tiles Attached to Map"
        lstThings.Clear
        For c = 1 To MapX.Tiles.Count
            lstThings.AddItem "Tile #" & MapX.Tiles(c).Index
            lstThings.ItemData(lstThings.NewIndex) = MapX.Tiles(c).Index
        Next c
    End If
End Sub

Public Sub ListEncounters()
    Dim c As Integer
    If tabMapProp.SelectedItem.Tag = bdEncounters Then
        lblAttached.Caption = "Encounters Attached to Theme"
        lstThings.Clear
        For c = 1 To MapX.Encounters.Count
            lstThings.AddItem MapX.Encounters(c).Name
            lstThings.ItemData(lstThings.NewIndex) = MapX.Encounters(c).Index
        Next c
    End If
End Sub

Public Sub ListTileSets()
    Dim c As Integer
    If tabMapProp.SelectedItem.Tag = bdTileSets Then
        lblAttached.Caption = "TileSets Attached to Map"
        lstThings.Clear
        For c = 1 To MapX.TileSets.Count
            lstThings.AddItem MapX.TileSets(c).Name
            lstThings.ItemData(lstThings.NewIndex) = MapX.TileSets(c).Index
        Next c
    End If
End Sub

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabMapProp.SelectedItem.Tag
            Case bdEncounters
                frmMDI.EditProperties Me.Tag & "EncountersE" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTileSets
                frmMDI.EditProperties Me.Tag & "TileSetsW" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTiles
                frmMDI.EditProperties Me.Tag & "TilesL" & lstThings.ItemData(lstThings.ListIndex)
            Case bdThemes
                frmMDI.EditProperties Me.Tag & "ThemesR" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub InsertThing()
    Select Case tabMapProp.SelectedItem.Tag
        Case bdEncounters
            frmMDI.EditAdd Me.Tag & "Encounters", bdEditEncounter
        Case bdTileSets
            frmMDI.EditAdd Me.Tag & "TileSets", bdEditTileSet
        Case bdTiles
            frmMDI.EditAdd Me.Tag & "Tiles", bdEditTile
        Case bdThemes
            frmMDI.EditAdd Me.Tag & "Themes", bdEditTheme
    End Select
End Sub

Private Sub CutThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabMapProp.SelectedItem.Tag
            Case bdEncounters
                frmMDI.EditCut Me.Tag & "EncountersE" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTileSets
                frmMDI.EditCut Me.Tag & "TileSetsW" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTiles
                frmMDI.EditCut Me.Tag & "TilesL" & lstThings.ItemData(lstThings.ListIndex)
            Case bdThemes
                frmMDI.EditCut Me.Tag & "ThemesR" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub CopyThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabMapProp.SelectedItem.Tag
            Case bdEncounters
                frmMDI.EditCopy Me.Tag & "EncountersE" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTileSets
                frmMDI.EditCopy Me.Tag & "TileSetsW" & lstThings.ItemData(lstThings.ListIndex)
            Case bdTiles
                frmMDI.EditCopy Me.Tag & "TilesL" & lstThings.ItemData(lstThings.ListIndex)
            Case bdThemes
                frmMDI.EditCopy Me.Tag & "ThemesR" & lstThings.ItemData(lstThings.ListIndex)
            Case bdEntryPoints
                frmMDI.EditCopy Me.Tag & "EntryPointsP" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub PasteThing()
    Select Case tabMapProp.SelectedItem.Tag
        Case bdEncounters
            If frmMDI.BufferType = bdEditEncounter Then
                frmMDI.EditPaste Me.Tag & "Encounters"
            End If
        Case bdTileSets
            If frmMDI.BufferType = bdEditTileSet Then
                frmMDI.EditPaste Me.Tag & "TileSets"
            End If
        Case bdTiles
            If frmMDI.BufferType = bdEditTile Then
                frmMDI.EditPaste Me.Tag & "Tiles"
            End If
        Case bdThemes
            If frmMDI.BufferType = bdEditTheme Then
                frmMDI.EditPaste Me.Tag & "Themes"
            End If
     End Select
End Sub


Private Sub btnApply_Click()
    If UpdateMap Then
        ShowMap TreeViewX, MapX
    End If
End Sub

Private Sub btnBrowse_Click()
    SetPictureFile
End Sub

Private Sub btnCopy_Click()
    CopyThing
End Sub

Private Sub btnCut_Click()
    CutThing
End Sub

Private Sub btnEdit_Click()
    EditThing
End Sub

Private Sub btnInsert_Click()
    InsertThing
End Sub

Private Sub btnOk_Click()
    If UpdateMap Then
        Unload Me
    End If
End Sub

Private Sub btnCancel_Click()
    Unload Me
End Sub

Private Sub btnPaste_Click()
    PasteThing
End Sub

Private Sub btnReGen_Click()
    GenerateMap
End Sub

Private Sub chkAutoGenTiles_Click()
    SetDirty True
End Sub

Private Sub chkIsNoTiles_Click()
    SetDirty True
End Sub

Private Sub chkReGen_Click()
    SetDirty True
End Sub

Private Sub chkReGenAppend_Click()
    SetDirty True
End Sub

Private Sub cmbDefaultStyle_Click()
    SetDirty True
End Sub

Private Sub cmbMapStyle_Click()
    SetDirty True
End Sub

Private Sub cmbPartyAvgLevel_Click()
    SetDirty True
End Sub

Private Sub cmbPartySize_Click()
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub optIsNoRunes_Click(Index As Integer)
    Dim c As Integer
    For c = 0 To 19
        txtRune(c).Enabled = optIsNoRunes(0).Value
        lblRune(c).Enabled = optIsNoRunes(0).Value
    Next c
    SetDirty True
End Sub

Private Sub tabMapProp_Click()
    Select Case tabMapProp.SelectedItem.Tag
        Case bdGeneral
            fraMap(0).ZOrder 0
        Case bdEncounters
            fraMap(1).ZOrder 0
            ListEncounters
        Case bdTileSets
            fraMap(1).ZOrder 0
            ListTileSets
        Case bdTiles
            fraMap(1).ZOrder 0
            ListTiles
        Case bdThemes
            fraMap(1).ZOrder 0
            ListThemes
        Case bdReGen
            fraMap(2).ZOrder 0
    End Select
End Sub

Private Sub txtComments_Change()
    SetDirty True
End Sub

Private Sub txtDefaultEncounters_Change()
    Limit Me.ActiveControl, 0, bdInt
    SetDirty True
End Sub

Private Sub txtDefaultEncounters_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdInt)
End Sub

Private Sub txtDefaultHeight_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtDefaultHeight_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtDefaultWidth_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtDefaultWidth_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtHeight_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtHeight_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub

Private Sub txtPictureFile_Change()
    SetDirty True
    chkAutoGenTiles.Value = 1
End Sub

Private Sub txtRune_Change(Index As Integer)
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtRune_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub

Private Sub txtWidth_Change()
    Limit Me.ActiveControl, 0, bdByte
    SetDirty True
End Sub

Private Sub txtWidth_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(Me.ActiveControl, KeyAscii, bdByte)
End Sub
