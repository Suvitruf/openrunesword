VERSION 5.00
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form frmEncProp 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Encounter Properties"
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
   Begin VB.Frame fraEncounter 
      BorderStyle     =   0  'None
      Height          =   3015
      Index           =   0
      Left            =   120
      TabIndex        =   3
      Top             =   420
      Width           =   5655
      Begin VB.Frame Frame1 
         Caption         =   "Description"
         Height          =   2895
         Left            =   60
         TabIndex        =   11
         Top             =   0
         Width           =   5475
         Begin VB.CheckBox chkIsActive 
            Caption         =   "Is Active?"
            Height          =   195
            Left            =   1740
            TabIndex        =   52
            Top             =   240
            Width           =   1035
         End
         Begin VB.CheckBox chkIsDark 
            Caption         =   "Is Dark?"
            Enabled         =   0   'False
            Height          =   195
            Left            =   2880
            TabIndex        =   37
            Top             =   240
            Width           =   915
         End
         Begin VB.CheckBox chkCanTalk 
            Caption         =   "Can Talk?"
            Height          =   195
            Left            =   4260
            TabIndex        =   22
            Top             =   840
            Width           =   1035
         End
         Begin VB.CheckBox chkEntered 
            Caption         =   "Have entered?"
            Height          =   195
            Left            =   3900
            TabIndex        =   21
            Top             =   1860
            Width           =   1395
         End
         Begin VB.CheckBox chkHint 
            Caption         =   "Display Name?"
            Height          =   195
            Left            =   3900
            TabIndex        =   18
            Top             =   240
            Width           =   1395
         End
         Begin VB.TextBox txtSecondEntry 
            Height          =   675
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   16
            Text            =   "Am_EncProp.frx":0000
            Top             =   2100
            Width           =   5175
         End
         Begin VB.TextBox txtName 
            Height          =   285
            Left            =   120
            TabIndex        =   13
            Text            =   "123456789012345678901234567890"
            Top             =   480
            Width           =   5175
         End
         Begin VB.TextBox txtFirstEntry 
            Height          =   675
            Left            =   120
            MultiLine       =   -1  'True
            ScrollBars      =   2  'Vertical
            TabIndex        =   12
            Text            =   "Am_EncProp.frx":0006
            Top             =   1080
            Width           =   5175
         End
         Begin VB.Label Label1 
            Caption         =   "Additional Entries"
            Height          =   195
            Index           =   4
            Left            =   120
            TabIndex        =   17
            Top             =   1815
            Width           =   1395
         End
         Begin VB.Label lblName 
            Caption         =   "Name:"
            Height          =   195
            Index           =   1
            Left            =   120
            TabIndex        =   15
            Top             =   240
            Width           =   615
         End
         Begin VB.Label Label1 
            Caption         =   "Upon First Entry"
            Height          =   195
            Index           =   0
            Left            =   120
            TabIndex        =   14
            Top             =   840
            Width           =   1575
         End
      End
   End
   Begin VB.PictureBox picGridBlocks 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00FFFF00&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   480
      Left            =   600
      Picture         =   "Am_EncProp.frx":000C
      ScaleHeight     =   32
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   16
      TabIndex        =   51
      Top             =   3540
      Visible         =   0   'False
      Width           =   240
   End
   Begin VB.Frame fraEncounter 
      BorderStyle     =   0  'None
      Height          =   2955
      Index           =   3
      Left            =   120
      TabIndex        =   38
      Top             =   420
      Width           =   5595
      Begin VB.Frame Frame6 
         Caption         =   "Background Settings"
         Height          =   1515
         Left            =   60
         TabIndex        =   47
         Top             =   1380
         Width           =   1995
         Begin VB.OptionButton optCombatSettings 
            Caption         =   "Set Creatures"
            Height          =   195
            Index           =   2
            Left            =   240
            TabIndex        =   50
            Top             =   1020
            Width           =   1455
         End
         Begin VB.OptionButton optCombatSettings 
            Caption         =   "Set  Party"
            Height          =   195
            Index           =   1
            Left            =   240
            TabIndex        =   49
            Top             =   720
            Width           =   1455
         End
         Begin VB.OptionButton optCombatSettings 
            Caption         =   "Set Blocked"
            Height          =   195
            Index           =   0
            Left            =   240
            TabIndex        =   48
            Top             =   420
            Value           =   -1  'True
            Width           =   1455
         End
      End
      Begin VB.Frame Frame5 
         Caption         =   "Background"
         Height          =   2895
         Left            =   2160
         TabIndex        =   44
         Top             =   0
         Width           =   3375
         Begin VB.CommandButton btnBrowse 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "Browse..."
            Height          =   315
            Left            =   1140
            TabIndex        =   46
            Top             =   2460
            Width           =   1095
         End
         Begin VB.PictureBox picCombatWallpaper 
            AutoRedraw      =   -1  'True
            BackColor       =   &H8000000C&
            Height          =   1935
            Left            =   120
            ScaleHeight     =   125
            ScaleMode       =   3  'Pixel
            ScaleWidth      =   205
            TabIndex        =   45
            Top             =   360
            Width           =   3135
         End
      End
      Begin VB.Frame Frame4 
         Caption         =   "Combat Settings"
         Height          =   1335
         Left            =   60
         TabIndex        =   39
         Top             =   0
         Width           =   1995
         Begin VB.CheckBox chkCanFlee 
            Caption         =   "Can Flee?"
            Height          =   195
            Left            =   480
            TabIndex        =   42
            Top             =   600
            Width           =   1035
         End
         Begin VB.CheckBox chkCanFight 
            Caption         =   "Can Fight?"
            Height          =   195
            Left            =   480
            TabIndex        =   41
            Top             =   300
            Width           =   1095
         End
         Begin VB.TextBox txtChanceToFlee 
            Height          =   285
            Left            =   1380
            TabIndex        =   40
            Text            =   "100"
            Top             =   900
            Width           =   375
         End
         Begin VB.Label Label3 
            Caption         =   "Chance to Flee"
            Height          =   195
            Left            =   180
            TabIndex        =   43
            Top             =   960
            Width           =   1155
         End
      End
   End
   Begin VB.Frame fraEncounter 
      BorderStyle     =   0  'None
      Height          =   2895
      Index           =   1
      Left            =   180
      TabIndex        =   5
      Top             =   420
      Width           =   5595
      Begin VB.CommandButton btnPaste 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Paste"
         Height          =   315
         Left            =   4380
         TabIndex        =   20
         Top             =   1800
         Width           =   1095
      End
      Begin VB.CommandButton btnCopy 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Copy"
         Height          =   315
         Left            =   4380
         TabIndex        =   19
         Top             =   1380
         Width           =   1095
      End
      Begin VB.CommandButton btnCut 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Cut"
         Height          =   315
         Left            =   4380
         TabIndex        =   10
         Top             =   960
         Width           =   1095
      End
      Begin VB.CommandButton btnInsert 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "New"
         Height          =   315
         Left            =   4380
         TabIndex        =   9
         Top             =   360
         Width           =   1095
      End
      Begin VB.CommandButton btnEdit 
         Appearance      =   0  'Flat
         BackColor       =   &H80000005&
         Caption         =   "Edit..."
         Height          =   315
         Left            =   4380
         TabIndex        =   8
         Top             =   2400
         Width           =   1095
      End
      Begin VB.ListBox lstThings 
         Height          =   2400
         Left            =   0
         TabIndex        =   6
         Top             =   360
         Width           =   4275
      End
      Begin VB.Label lblAttached 
         Caption         =   "Events Attached to Encounter"
         Height          =   195
         Left            =   0
         TabIndex        =   7
         Top             =   60
         Width           =   4335
      End
   End
   Begin VB.Frame fraEncounter 
      BorderStyle     =   0  'None
      Height          =   3015
      Index           =   2
      Left            =   120
      TabIndex        =   23
      Top             =   420
      Width           =   5655
      Begin VB.Frame Frame2 
         Caption         =   "Options:"
         Height          =   2895
         Left            =   2940
         TabIndex        =   31
         Top             =   0
         Width           =   2595
         Begin VB.CheckBox chkReGenFlag 
            Caption         =   "Tiles Locked?"
            Height          =   255
            Index           =   4
            Left            =   420
            TabIndex        =   36
            Top             =   2280
            Width           =   1575
         End
         Begin VB.CheckBox chkReGenFlag 
            Caption         =   "ReGen Triggers?"
            Height          =   255
            Index           =   2
            Left            =   420
            TabIndex        =   35
            Top             =   1320
            Width           =   2055
         End
         Begin VB.CheckBox chkReGenFlag 
            Caption         =   "ReGen Description?"
            Height          =   255
            Index           =   3
            Left            =   420
            TabIndex        =   34
            Top             =   1800
            Width           =   1935
         End
         Begin VB.CheckBox chkReGenFlag 
            Caption         =   "ReGen Items?"
            Height          =   255
            Index           =   1
            Left            =   420
            TabIndex        =   33
            Top             =   900
            Width           =   2055
         End
         Begin VB.CheckBox chkReGenFlag 
            Caption         =   "ReGen Creatures?"
            Height          =   255
            Index           =   0
            Left            =   420
            TabIndex        =   32
            Top             =   480
            Width           =   2115
         End
      End
      Begin VB.Frame Frame3 
         Caption         =   "ReGenerate Encounter"
         Height          =   2895
         Left            =   60
         TabIndex        =   24
         Top             =   0
         Width           =   2715
         Begin VB.CommandButton btnReGen 
            Appearance      =   0  'Flat
            BackColor       =   &H80000005&
            Caption         =   "ReGen Now"
            Height          =   315
            Left            =   720
            TabIndex        =   28
            Top             =   2220
            Width           =   1095
         End
         Begin VB.CheckBox chkReGen 
            Caption         =   "ReGenerate upon first entry?"
            Height          =   255
            Left            =   180
            TabIndex        =   27
            Top             =   1860
            Width           =   2415
         End
         Begin VB.ComboBox cmbParentTheme 
            Height          =   315
            Left            =   180
            Style           =   2  'Dropdown List
            TabIndex        =   26
            Top             =   1320
            Width           =   2355
         End
         Begin VB.ComboBox cmbClassification 
            Height          =   315
            Left            =   180
            Style           =   2  'Dropdown List
            TabIndex        =   25
            Top             =   600
            Width           =   2355
         End
         Begin VB.Label Label2 
            Caption         =   "Parent Theme:"
            Height          =   195
            Left            =   180
            TabIndex        =   30
            Top             =   1080
            Width           =   1575
         End
         Begin VB.Label Label7 
            Caption         =   "Classification"
            Height          =   195
            Left            =   180
            TabIndex        =   29
            Top             =   360
            Width           =   1575
         End
      End
   End
   Begin VB.CommandButton btnCancel 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "Cancel"
      Height          =   315
      Left            =   3540
      TabIndex        =   2
      Top             =   3600
      Width           =   1095
   End
   Begin VB.CommandButton btnOk 
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      Caption         =   "OK"
      Height          =   315
      Left            =   2340
      TabIndex        =   1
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
      TabIndex        =   0
      Top             =   3600
      Width           =   1095
   End
   Begin ComctlLib.TabStrip tabEncProp 
      Height          =   3435
      Left            =   60
      TabIndex        =   4
      Top             =   60
      Width           =   5775
      _ExtentX        =   10186
      _ExtentY        =   6059
      _Version        =   327682
      BeginProperty Tabs {0713E432-850A-101B-AFC0-4210102A8DA7} 
         NumTabs         =   6
         BeginProperty Tab1 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "General"
            Key             =   ""
            Object.Tag             =   "1"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab2 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Combat"
            Key             =   ""
            Object.Tag             =   "6"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab3 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Creatures"
            Key             =   ""
            Object.Tag             =   "3"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab4 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Items"
            Key             =   ""
            Object.Tag             =   "4"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab5 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "Triggers"
            Key             =   ""
            Object.Tag             =   "2"
            ImageVarType    =   2
         EndProperty
         BeginProperty Tab6 {0713F341-850A-101B-AFC0-4210102A8DA7} 
            Caption         =   "ReGen"
            Key             =   ""
            Object.Tag             =   "5"
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
   Begin MSComDlg.CommonDialog dlgFile 
      Left            =   60
      Top             =   3540
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
End
Attribute VB_Name = "frmEncProp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim TreeViewX As TreeView
Dim MapX As Map
Dim EncounterX As Encounter
Dim WallPaperFile As String
Dim Dirty As Integer
Dim View As Integer
Dim GridStyle As Integer
Dim IsMouseDown As Integer

Const bdGeneral = 1
Const bdTriggers = 2
Const bdCreatures = 3
Const bdItems = 4
Const bdReGen = 5
Const bdWallpaper = 6

Const bdCombatGridWidth As Integer = 13
Const bdCombatGridHeight As Integer = 7
Const bdCombatTop As Integer = 28
Const bdCombatLeft As Integer = 2

Private Sub InitGame()
    Dim c As Integer
    c = 0
    Do Until SetUpEncClass(c) = ""
        cmbClassification.AddItem SetUpEncClass(c)
        cmbClassification.ItemData(cmbClassification.NewIndex) = c
        c = c + 1
    Loop
End Sub

Private Sub EditThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabEncProp.SelectedItem.Tag
            Case bdTriggers
                frmMDI.EditProperties Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditProperties Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditProperties Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub InsertThing()
    Select Case tabEncProp.SelectedItem.Tag
        Case bdTriggers
            frmMDI.EditAdd Me.Tag, bdEditTrigger
        Case bdCreatures
            frmMDI.EditAdd Me.Tag, bdEditCreature
        Case bdItems
            frmMDI.EditAdd Me.Tag, bdEditItem
    End Select
End Sub

Private Sub CutThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabEncProp.SelectedItem.Tag
            Case bdTriggers
                frmMDI.EditCut Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditCut Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditCut Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
         End Select
    End If
End Sub

Private Sub CopyThing()
    If lstThings.ListIndex > -1 Then
        Select Case tabEncProp.SelectedItem.Tag
            Case bdTriggers
                frmMDI.EditCopy Me.Tag & "T" & lstThings.ItemData(lstThings.ListIndex)
            Case bdCreatures
                frmMDI.EditCopy Me.Tag & "X" & lstThings.ItemData(lstThings.ListIndex)
            Case bdItems
                frmMDI.EditCopy Me.Tag & "I" & lstThings.ItemData(lstThings.ListIndex)
        End Select
        btnPaste.Enabled = True
    End If
End Sub

Private Sub PasteThing()
    Select Case tabEncProp.SelectedItem.Tag
        Case bdTriggers
            If frmMDI.BufferType = bdEditTrigger Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdCreatures
            If frmMDI.BufferType = bdEditCreature Then
                frmMDI.EditPaste Me.Tag
            End If
        Case bdItems
            If frmMDI.BufferType = bdEditItem Then
                frmMDI.EditPaste Me.Tag
            End If
    End Select
End Sub

Public Sub ShowEncounter(InTree As TreeView, InMap As Map, InEnc As Encounter)
    Dim OldDirt As Integer
    Dim ThemeX As Theme
    OldDirt = frmMDI.Dirty
    Set TreeViewX = InTree
    Set MapX = InMap
    Set EncounterX = InEnc
    Me.Caption = "Encounter [" & EncounterX.Name & "]"
    ' Populate drop down list of Themes
    cmbParentTheme.AddItem "<None>"
    cmbParentTheme.ItemData(cmbParentTheme.NewIndex) = 0
    cmbParentTheme.ListIndex = 0
    For Each ThemeX In MapX.Themes
        cmbParentTheme.AddItem ThemeX.Name
        cmbParentTheme.ItemData(cmbParentTheme.NewIndex) = ThemeX.Index
        If EncounterX.ParentTheme = ThemeX.Index Then
            cmbParentTheme.ListIndex = cmbParentTheme.NewIndex
        End If
    Next ThemeX
    txtName.Text = EncounterX.Name
    txtFirstEntry.Text = EncounterX.FirstEntry
    txtSecondEntry.Text = EncounterX.SecondEntry
    chkIsActive.Value = EncounterX.IsActive * CInt(True)
    chkIsDark.Value = EncounterX.IsDark * CInt(True)
    chkHint.Value = EncounterX.UseHint * CInt(True)
    chkEntered.Value = EncounterX.HaveEntered * CInt(True)
    chkCanFight.Value = EncounterX.CanFight * CInt(True)
    chkCanTalk.Value = EncounterX.CanTalk * CInt(True)
    chkCanFlee.Value = EncounterX.CanFlee * CInt(True)
    txtChanceToFlee.Text = Format(EncounterX.ChanceToFlee)
    cmbClassification.ListIndex = EncounterX.Classification
    chkReGen.Value = EncounterX.GenerateUponEntry * CInt(True)
    chkReGenFlag(0).Value = EncounterX.ReGenCreatures * CInt(True)
    chkReGenFlag(1).Value = EncounterX.ReGenItems * CInt(True)
    chkReGenFlag(2).Value = EncounterX.ReGenTriggers * CInt(True)
    chkReGenFlag(3).Value = EncounterX.ReGenDescription * CInt(True)
    chkReGenFlag(4).Value = EncounterX.ReGenLocked * CInt(True)
    ' Show Wallpaper File
    WallPaperFile = EncounterX.Wallpaper
    ShowCombatPic WallPaperFile
    ' Show Encounter Tile
    SetDirty False
    frmMDI.Dirty = OldDirt
End Sub

Private Sub SetCombatPic()
    On Error Resume Next
    dlgFile.FileName = App.Path & "\Data\Graphics\Wallpapers\*.bmp"
    dlgFile.CancelError = True
    dlgFile.Filter = "Bitmaps (*.bmp)|*.bmp|All Files (*.*)|*.*"
    dlgFile.FilterIndex = 1
    dlgFile.Flags = &H2000&
    dlgFile.ShowOpen
    If Err.Number = cdlCancel Then
        Exit Sub
    End If
    ' Depending on file chosen, get other files
    WallPaperFile = dlgFile.FileTitle
    Screen.MousePointer = 11
    frmMDI.ShowMsg "Loading Wallpaper " & WallPaperFile & "..."
    ShowCombatPic WallPaperFile
    Screen.MousePointer = 0
    SetDirty True
End Sub

Private Sub SetCombatGrid(Button As Integer, x As Single, y As Single)
    Dim c As Integer, Col As Integer, Row As Integer
    If Button = vbLeftButton Then
        c = GridStyle + 1
    Else
        c = 0
    End If
    Row = Least(Greatest(bdCombatHeight - Int((y - bdCombatTop) / bdCombatGridHeight), 0), bdCombatHeight)
    Col = Least(Greatest(Int((x - bdCombatLeft - (bdCombatGridWidth / 2) * (Row Mod 2)) / bdCombatGridWidth), 0), bdCombatWidth)
    EncounterX.CombatGrid(Col, Row) = c
    ShowCombatPic WallPaperFile
End Sub

Private Sub ShowCombatPic(PictureFile As String)
    Dim bmPic As BITMAPINFO, hMemPic As Long, FileName As String
    Dim lpMem As Long, rc As Long, TransparentRGB As Long
    Dim x As Integer, y As Integer
    FileName = Dir(frmMDI.Tome.LoadPath & "\" & PictureFile)
    If FileName = "" Then
        FileName = App.Path & "\data\graphics\wallpapers\" & PictureFile
    Else
        FileName = frmMDI.Tome.LoadPath & "\" & PictureFile
    End If
    frmMDI.ShowMsg "Loading Picture " & PictureFile & "..."
    ' Load TileSet bitmap
    ReadBitmapFile FileName, bmPic, hMemPic, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemPic)
    rc = SetStretchBltMode(picCombatWallpaper.hdc, 3)
    rc = StretchDIBits(picCombatWallpaper.hdc, _
        0, 0, picCombatWallpaper.ScaleWidth, picCombatWallpaper.ScaleHeight, _
        0, 0, bmPic.bmiHeader.biWidth, bmPic.bmiHeader.biHeight, _
        ByVal lpMem, bmPic, DIB_RGB_COLORS, SRCCOPY)
    ' Release memory
    rc = GlobalUnlock(hMemPic)
    rc = GlobalFree(hMemPic)
    ' Show Grid
    ' Each square is bdCombatGridWidth X bdCombatGridHeight with a 1 pixel boarder right and bottom
    '    GridWidth = 16: GridAdjust = 4 + 8 * (Row Mod 2)
    ' Do final adjustments to CursorAtX and CursorAtY (bound to grid)
    '    CursorAtY = (Int((7 - Row) * 8) + 66) * CommonScale
    '    CursorAtX = (Int(Col * GridWidth + GridAdjust)) * CommonScale
    ' Use different color globe dots for each mark: Yellow Party, Red Enemy, Blue open.
    ' The dots are globes with grey scale box.
    For x = 0 To bdCombatWidth: For y = 0 To bdCombatHeight
        If EncounterX.CombatGrid(x, y) > 0 Then
            rc = BitBlt(picCombatWallpaper.hdc, _
                Int(x * bdCombatGridWidth + (bdCombatLeft + (bdCombatGridWidth / 2) * (y Mod 2))), _
                Int((bdCombatHeight - y) * bdCombatGridHeight) + bdCombatTop, _
                bdCombatGridWidth - 1, bdCombatGridHeight - 1, _
                picGridBlocks.hdc, 0, 8 * (EncounterX.CombatGrid(x, y) - 1), SRCCOPY)
        End If
    Next y: Next x
    picCombatWallpaper.Refresh
End Sub

Private Sub SetDirty(Flag As Integer)
    btnApply.Enabled = Flag
    Dirty = Flag
    If Dirty = True Then
        frmMDI.Dirty = True
    End If
End Sub

Public Sub ListTriggers()
    Dim c As Integer
    If tabEncProp.SelectedItem.Tag = bdTriggers Then
        lblAttached.Caption = "Triggers Attached to Encounter"
        lstThings.Clear
        For c = 1 To EncounterX.Triggers.Count
            lstThings.AddItem TriggerName(EncounterX.Triggers(c).TriggerType) & " " & EncounterX.Triggers(c).Name
            lstThings.ItemData(lstThings.NewIndex) = EncounterX.Triggers(c).Index
        Next c
    End If
End Sub

Public Sub ListCreatures()
    Dim c As Integer
    If tabEncProp.SelectedItem.Tag = bdCreatures Then
        lblAttached.Caption = "Creatures Attached to Encounter"
        lstThings.Clear
        For c = 1 To EncounterX.Creatures.Count
            lstThings.AddItem EncounterX.Creatures(c).Name
            lstThings.ItemData(lstThings.NewIndex) = EncounterX.Creatures(c).Index
        Next c
    End If
End Sub

Public Sub ListItems()
    Dim c As Integer
    If tabEncProp.SelectedItem.Tag = bdItems Then
        lblAttached.Caption = "Items Attached to Encounter"
        lstThings.Clear
        For c = 1 To EncounterX.Items.Count
            lstThings.AddItem EncounterX.Items(c).Name
            lstThings.ItemData(lstThings.NewIndex) = EncounterX.Items(c).Index
        Next c
    End If
End Sub

Private Sub btnApply_Click()
    UpdateEncounter
    ShowEncounter TreeViewX, MapX, EncounterX
End Sub

Private Sub btnBrowse_Click()
    SetCombatPic
End Sub

Private Sub btnCancel_Click()
    Unload Me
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
    UpdateEncounter
    Unload Me
End Sub

Private Sub UpdateEncounter()
    Dim c As Integer, i As Integer
    EncounterX.Name = txtName.Text
    EncounterX.FirstEntry = txtFirstEntry.Text
    EncounterX.SecondEntry = txtSecondEntry.Text
    EncounterX.Wallpaper = WallPaperFile
    EncounterX.UseHint = chkHint.Value * CInt(True)
    EncounterX.HaveEntered = chkEntered.Value * CInt(True)
    EncounterX.CanFight = chkCanFight.Value * CInt(True)
    EncounterX.CanTalk = chkCanTalk.Value * CInt(True)
    EncounterX.CanFlee = chkCanFlee.Value * CInt(True)
    EncounterX.ChanceToFlee = Val(txtChanceToFlee.Text)
    EncounterX.Classification = cmbClassification.ItemData(cmbClassification.ListIndex)
    EncounterX.ParentTheme = cmbParentTheme.ItemData(cmbParentTheme.ListIndex)
    EncounterX.GenerateUponEntry = chkReGen.Value * CInt(True)
    EncounterX.ReGenCreatures = chkReGenFlag(0).Value * CInt(True)
    EncounterX.ReGenItems = chkReGenFlag(1).Value * CInt(True)
    EncounterX.ReGenTriggers = chkReGenFlag(2).Value * CInt(True)
    EncounterX.ReGenDescription = chkReGenFlag(3).Value * CInt(True)
    EncounterX.ReGenLocked = chkReGenFlag(4).Value * CInt(True)
    EncounterX.IsActive = chkIsActive.Value * CInt(True)
    ' Save Name
    TreeViewX.Nodes(Me.Tag).Text = EncounterX.Name
    SetDirty False
End Sub

Private Sub btnPaste_Click()
    PasteThing
End Sub

Private Sub btnReGen_Click()
    Dim ItemX As Item, CreatureX As Creature, TriggerX As Trigger
    UpdateEncounter
    ' Remove Creatures
    If EncounterX.ReGenCreatures = True And EncounterX.Creatures.Count > 0 Then
        For Each CreatureX In EncounterX.Creatures
            frmMDI.EditDelete Me.Tag & "X" & CreatureX.Index
        Next CreatureX
    End If
    ' Remove Items
    If EncounterX.ReGenItems = True And EncounterX.Items.Count > 0 Then
        For Each ItemX In EncounterX.Items
            frmMDI.EditDelete Me.Tag & "I" & ItemX.Index
        Next ItemX
    End If
    ' Remove Triggers
    If EncounterX.ReGenTriggers = True And EncounterX.Triggers.Count > 0 Then
        For Each TriggerX In EncounterX.Triggers
            frmMDI.EditDelete Me.Tag & "T" & TriggerX.Index
        Next TriggerX
    End If
    modDungeonMaker.MakeEncounter MapX, EncounterX
    ShowEncounter TreeViewX, MapX, EncounterX
    ' Redisplay Creatures
    If EncounterX.ReGenCreatures = True And EncounterX.Creatures.Count > 0 Then
        For Each CreatureX In EncounterX.Creatures
            frmMDI.ShowCreature frmMDI.ObjectListX, TreeViewX, Me.Tag, CreatureX
        Next CreatureX
    End If
    ' Redisplay Items
    If EncounterX.ReGenItems = True And EncounterX.Items.Count > 0 Then
        For Each ItemX In EncounterX.Items
            frmMDI.ShowItem frmMDI.ObjectListX, TreeViewX, Me.Tag, ItemX
        Next ItemX
    End If
    ' Redisplay Triggers
    If EncounterX.ReGenTriggers = True And EncounterX.Triggers.Count > 0 Then
        For Each TriggerX In EncounterX.Triggers
            frmMDI.ShowTrigger frmMDI.ObjectListX, TreeViewX, Me.Tag, TriggerX
        Next TriggerX
    End If
    UpdateEncounter
End Sub

Private Sub chkCanFight_Click()
    SetDirty True
End Sub

Private Sub chkCanFlee_Click()
    SetDirty True
End Sub

Private Sub chkCanTalk_Click()
    SetDirty True
End Sub

Private Sub chkEntered_Click()
    SetDirty True
End Sub

Private Sub chkHint_Click()
    SetDirty True
End Sub

Private Sub chkIsActive_Click()
    SetDirty True
End Sub

Private Sub chkReGen_Click()
    SetDirty True
End Sub

Private Sub chkReGenFlag_Click(Index As Integer)
    SetDirty True
End Sub

Private Sub cmbClassification_Click()
    SetDirty True
End Sub

Private Sub cmbParentTheme_Click()
    SetDirty True
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lstThings_DblClick()
    EditThing
End Sub

Private Sub optCombatSettings_Click(Index As Integer)
    GridStyle = Index
End Sub

Private Sub picCombatWallpaper_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    If GridStyle < 3 And y > bdCombatTop Then
        IsMouseDown = True
    End If
End Sub

Private Sub picCombatWallpaper_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If IsMouseDown = True Then
        SetCombatGrid Button, x, y
    End If
End Sub

Private Sub picCombatWallpaper_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    If IsMouseDown = True Then
        SetCombatGrid Button, x, y
        IsMouseDown = False
    End If
End Sub

Private Sub tabEncProp_Click()
    Select Case tabEncProp.SelectedItem.Tag
        Case bdGeneral
            fraEncounter(0).ZOrder 0
        Case bdTriggers
            fraEncounter(1).ZOrder 0
            ListTriggers
        Case bdCreatures
            fraEncounter(1).ZOrder 0
            ListCreatures
        Case bdItems
            fraEncounter(1).ZOrder 0
            ListItems
        Case bdReGen
            fraEncounter(2).ZOrder 0
        Case bdWallpaper
            fraEncounter(3).ZOrder 0
    End Select
End Sub

Private Sub txtChanceToFlee_Change()
    Limit txtChanceToFlee, 0, bdByte
    SetDirty True
End Sub

Private Sub txtChanceToFlee_KeyPress(KeyAscii As Integer)
    KeyAscii = Limit(txtChanceToFlee, KeyAscii, bdByte)
End Sub

Private Sub txtFirstEntry_Change()
    SetDirty True
End Sub

Private Sub txtName_Change()
    SetDirty True
End Sub

Private Sub txtSecondEntry_Change()
    SetDirty True
End Sub
