VERSION 5.00
Object = "{22D6F304-B0F6-11D0-94AB-0080C74C7E95}#1.0#0"; "MSDXM.OCX"
Begin VB.Form frmMain 
   AutoRedraw      =   -1  'True
   BackColor       =   &H00000000&
   BorderStyle     =   0  'None
   ClientHeight    =   9090
   ClientLeft      =   105
   ClientTop       =   105
   ClientWidth     =   11715
   ControlBox      =   0   'False
   Icon            =   "Dt_Main.frx":0000
   LinkTopic       =   "Form1"
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   606
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   781
   ShowInTaskbar   =   0   'False
   StartUpPosition =   3  'Windows Default
   WindowState     =   2  'Maximized
   Begin VB.Timer tmrOnRealTime 
      Interval        =   100
      Left            =   135
      Top             =   1845
   End
   Begin VB.PictureBox picFaces 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      BackColor       =   &H0080FFFF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   1080
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   10
      Top             =   6240
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picSteps 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00404000&
      BorderStyle     =   0  'None
      FillColor       =   &H00FFFFFF&
      ForeColor       =   &H80000005&
      Height          =   825
      Left            =   1080
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   41
      Top             =   1440
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picDice 
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H0000C0C0&
      BorderStyle     =   0  'None
      Height          =   825
      Left            =   120
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   4
      Top             =   8160
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picDialogBrief 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00004040&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   2040
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   40
      Top             =   2400
      Visible         =   0   'False
      Width           =   825
      Begin VB.Timer tmrDialogBrief 
         Enabled         =   0   'False
         Interval        =   1
         Left            =   7365
         Top             =   60
      End
   End
   Begin VB.PictureBox picJournal 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   5700
      Left            =   5880
      ScaleHeight     =   380
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   370
      TabIndex        =   20
      Top             =   8400
      Visible         =   0   'False
      Width           =   5550
      Begin VB.PictureBox picMicroBox 
         Appearance      =   0  'Flat
         AutoSize        =   -1  'True
         BackColor       =   &H00000000&
         BorderStyle     =   0  'None
         ForeColor       =   &H80000008&
         Height          =   3435
         Left            =   480
         ScaleHeight     =   229
         ScaleMode       =   3  'Pixel
         ScaleWidth      =   306
         TabIndex        =   21
         Top             =   1140
         Visible         =   0   'False
         Width           =   4590
         Begin VB.PictureBox picMicroMap 
            Appearance      =   0  'Flat
            AutoRedraw      =   -1  'True
            AutoSize        =   -1  'True
            BackColor       =   &H00000000&
            BorderStyle     =   0  'None
            ForeColor       =   &H80000008&
            Height          =   9060
            Left            =   -45
            ScaleHeight     =   225
            ScaleMode       =   0  'User
            ScaleWidth      =   309
            TabIndex        =   22
            Top             =   -30
            Width           =   4635
         End
      End
   End
   Begin VB.PictureBox picContainer 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00C0FFFF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   3000
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   23
      Top             =   3360
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picTalk 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00800080&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   120
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   27
      Top             =   3360
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picSearch 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00800080&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   3000
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   25
      Top             =   4320
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picBuySell 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00C00000&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   3000
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   28
      Top             =   2400
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picMenu 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00808080&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   2040
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   3
      Top             =   7200
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picConvoBottom 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00E0E0E0&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   2040
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   39
      Top             =   4320
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picBlack 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H008080FF&
      BorderStyle     =   0  'None
      FillColor       =   &H00FFFFFF&
      ForeColor       =   &H80000005&
      Height          =   825
      Left            =   120
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   5
      Top             =   2400
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picInventoryStatus 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H0000FFFF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   3000
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   38
      Top             =   8160
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picItem 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H0000C0C0&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   3000
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   12
      Top             =   7200
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picInventory 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H0000FFFF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   3000
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   37
      Top             =   6240
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picConvo 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H0080C0FF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   7470
      Left            =   4260
      ScaleHeight     =   498
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   452
      TabIndex        =   19
      Top             =   540
      Visible         =   0   'False
      Width           =   6780
      Begin VB.PictureBox picConvoEnter 
         Appearance      =   0  'Flat
         AutoRedraw      =   -1  'True
         AutoSize        =   -1  'True
         BackColor       =   &H000080FF&
         BorderStyle     =   0  'None
         ForeColor       =   &H80000008&
         Height          =   420
         Left            =   1350
         ScaleHeight     =   28
         ScaleMode       =   3  'Pixel
         ScaleWidth      =   334
         TabIndex        =   26
         Top             =   4710
         Visible         =   0   'False
         Width           =   5010
      End
      Begin VB.PictureBox picConvoList 
         Appearance      =   0  'Flat
         AutoRedraw      =   -1  'True
         AutoSize        =   -1  'True
         BackColor       =   &H00008080&
         BorderStyle     =   0  'None
         ForeColor       =   &H80000008&
         Height          =   4110
         Left            =   1350
         ScaleHeight     =   274
         ScaleMode       =   3  'Pixel
         ScaleWidth      =   351
         TabIndex        =   24
         Top             =   510
         Visible         =   0   'False
         Width           =   5265
      End
      Begin VB.Label lblHyperLink 
         Alignment       =   2  'Center
         BackStyle       =   0  'Transparent
         Caption         =   "Label1"
         BeginProperty Font 
            Name            =   "MS Sans Serif"
            Size            =   9.75
            Charset         =   0
            Weight          =   700
            Underline       =   -1  'True
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         ForeColor       =   &H8000000E&
         Height          =   240
         Left            =   2940
         TabIndex        =   42
         Top             =   5760
         Visible         =   0   'False
         Width           =   735
      End
   End
   Begin VB.PictureBox picTPic 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00000000&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   2040
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   0
      Top             =   1440
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picTomeNew 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00FF80FF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   3000
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   18
      Top             =   5280
      Visible         =   0   'False
      Width           =   825
      Begin VB.PictureBox picCreateName 
         Appearance      =   0  'Flat
         AutoRedraw      =   -1  'True
         AutoSize        =   -1  'True
         BackColor       =   &H00808000&
         BorderStyle     =   0  'None
         ForeColor       =   &H80000008&
         Height          =   420
         Left            =   240
         ScaleHeight     =   28
         ScaleMode       =   3  'Pixel
         ScaleWidth      =   256
         TabIndex        =   29
         Top             =   5280
         Visible         =   0   'False
         Width           =   3840
      End
   End
   Begin VB.PictureBox picMainMenu 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   2040
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   15
      Top             =   5280
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picCMap 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00FFFF00&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Index           =   0
      Left            =   2040
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   11
      Top             =   8160
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picCPic 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00C0FFC0&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Index           =   0
      Left            =   1080
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   7
      Top             =   8160
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picRuneSet 
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00FFC0FF&
      BorderStyle     =   0  'None
      Height          =   825
      Left            =   120
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   36
      Top             =   7200
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picFonts 
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BorderStyle     =   0  'None
      Height          =   825
      Left            =   120
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   35
      Top             =   6240
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picMisc 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H000000C0&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   120
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   34
      Top             =   5280
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picToHit 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00800080&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   2040
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   14
      Top             =   6240
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picInvDrag 
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00FFFFFF&
      BorderStyle     =   0  'None
      Height          =   825
      Left            =   1080
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   17
      Top             =   7200
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picTmp 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H008080FF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   2040
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   9
      Top             =   3360
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.Timer tmrEncounterName 
      Interval        =   400
      Left            =   120
      Top             =   1320
   End
   Begin VB.Timer tmrMoveParty 
      Enabled         =   0   'False
      Interval        =   1
      Left            =   120
      Top             =   240
   End
   Begin VB.Timer tmrMoveMap 
      Interval        =   1
      Left            =   120
      Top             =   780
   End
   Begin VB.PictureBox picSFXPic 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H0080C0FF&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Index           =   0
      Left            =   1080
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   8
      Top             =   4320
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.PictureBox picTSmall 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00E0E0E0&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   825
      Left            =   1080
      ScaleHeight     =   55
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   55
      TabIndex        =   16
      Top             =   5280
      Visible         =   0   'False
      Width           =   825
   End
   Begin VB.Frame fraMediaPlayerMusic 
      BackColor       =   &H00FF0000&
      BorderStyle     =   0  'None
      Caption         =   "Frame1"
      Height          =   825
      Left            =   120
      TabIndex        =   30
      Top             =   4320
      Visible         =   0   'False
      Width           =   825
      Begin MediaPlayerCtl.MediaPlayer MediaPlayerMusic 
         Height          =   420
         Left            =   120
         TabIndex        =   31
         Top             =   60
         Visible         =   0   'False
         Width           =   4260
         AudioStream     =   -1
         AutoSize        =   0   'False
         AutoStart       =   -1  'True
         AnimationAtStart=   -1  'True
         AllowScan       =   -1  'True
         AllowChangeDisplaySize=   -1  'True
         AutoRewind      =   0   'False
         Balance         =   0
         BaseURL         =   ""
         BufferingTime   =   5
         CaptioningID    =   ""
         ClickToPlay     =   -1  'True
         CursorType      =   0
         CurrentPosition =   -1
         CurrentMarker   =   0
         DefaultFrame    =   ""
         DisplayBackColor=   0
         DisplayForeColor=   16777215
         DisplayMode     =   0
         DisplaySize     =   4
         Enabled         =   -1  'True
         EnableContextMenu=   -1  'True
         EnablePositionControls=   -1  'True
         EnableFullScreenControls=   0   'False
         EnableTracker   =   -1  'True
         Filename        =   ""
         InvokeURLs      =   -1  'True
         Language        =   -1
         Mute            =   0   'False
         PlayCount       =   1
         PreviewMode     =   0   'False
         Rate            =   1
         SAMILang        =   ""
         SAMIStyle       =   ""
         SAMIFileName    =   ""
         SelectionStart  =   -1
         SelectionEnd    =   -1
         SendOpenStateChangeEvents=   -1  'True
         SendWarningEvents=   -1  'True
         SendErrorEvents =   -1  'True
         SendKeyboardEvents=   0   'False
         SendMouseClickEvents=   0   'False
         SendMouseMoveEvents=   0   'False
         SendPlayStateChangeEvents=   -1  'True
         ShowCaptioning  =   0   'False
         ShowControls    =   -1  'True
         ShowAudioControls=   -1  'True
         ShowDisplay     =   0   'False
         ShowGotoBar     =   0   'False
         ShowPositionControls=   -1  'True
         ShowStatusBar   =   0   'False
         ShowTracker     =   -1  'True
         TransparentAtStart=   0   'False
         VideoBorderWidth=   0
         VideoBorderColor=   0
         VideoBorder3D   =   0   'False
         Volume          =   -410
         WindowlessVideo =   0   'False
      End
   End
   Begin VB.PictureBox picBox 
      Appearance      =   0  'Flat
      AutoSize        =   -1  'True
      BackColor       =   &H80000005&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   6870
      Left            =   960
      ScaleHeight     =   458
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   692
      TabIndex        =   1
      Top             =   120
      Width           =   10380
      Begin VB.PictureBox picMap 
         Appearance      =   0  'Flat
         AutoRedraw      =   -1  'True
         BackColor       =   &H00000000&
         BorderStyle     =   0  'None
         ForeColor       =   &H80000008&
         Height          =   8220
         Left            =   -15
         ScaleHeight     =   548
         ScaleMode       =   3  'Pixel
         ScaleWidth      =   724
         TabIndex        =   2
         Top             =   0
         Width           =   10860
         Begin VB.PictureBox picWallPaper 
            Appearance      =   0  'Flat
            AutoRedraw      =   -1  'True
            AutoSize        =   -1  'True
            BackColor       =   &H00FF8080&
            BorderStyle     =   0  'None
            ForeColor       =   &H80000008&
            Height          =   825
            Left            =   120
            ScaleHeight     =   55
            ScaleMode       =   3  'Pixel
            ScaleWidth      =   55
            TabIndex        =   13
            Top             =   2280
            Visible         =   0   'False
            Width           =   825
         End
         Begin VB.PictureBox picGrid 
            Appearance      =   0  'Flat
            AutoRedraw      =   -1  'True
            BackColor       =   &H00808080&
            BorderStyle     =   0  'None
            ForeColor       =   &H80000008&
            Height          =   825
            Left            =   120
            MousePointer    =   99  'Custom
            ScaleHeight     =   55
            ScaleMode       =   3  'Pixel
            ScaleWidth      =   55
            TabIndex        =   6
            Top             =   3240
            Visible         =   0   'False
            Width           =   825
         End
         Begin VB.Frame fraMediaPlayerAVI 
            BackColor       =   &H00000000&
            BorderStyle     =   0  'None
            Height          =   6255
            Left            =   1320
            TabIndex        =   32
            Top             =   600
            Visible         =   0   'False
            Width           =   9015
            Begin MediaPlayerCtl.MediaPlayer MediaPlayerAVI 
               Height          =   4605
               Left            =   840
               TabIndex        =   33
               Top             =   600
               Visible         =   0   'False
               Width           =   7305
               AudioStream     =   -1
               AutoSize        =   -1  'True
               AutoStart       =   0   'False
               AnimationAtStart=   0   'False
               AllowScan       =   0   'False
               AllowChangeDisplaySize=   -1  'True
               AutoRewind      =   0   'False
               Balance         =   0
               BaseURL         =   ""
               BufferingTime   =   5
               CaptioningID    =   ""
               ClickToPlay     =   0   'False
               CursorType      =   0
               CurrentPosition =   -1
               CurrentMarker   =   0
               DefaultFrame    =   ""
               DisplayBackColor=   0
               DisplayForeColor=   16777215
               DisplayMode     =   0
               DisplaySize     =   4
               Enabled         =   -1  'True
               EnableContextMenu=   -1  'True
               EnablePositionControls=   0   'False
               EnableFullScreenControls=   0   'False
               EnableTracker   =   0   'False
               Filename        =   ""
               InvokeURLs      =   0   'False
               Language        =   -1
               Mute            =   0   'False
               PlayCount       =   1
               PreviewMode     =   0   'False
               Rate            =   1
               SAMILang        =   ""
               SAMIStyle       =   ""
               SAMIFileName    =   ""
               SelectionStart  =   -1
               SelectionEnd    =   -1
               SendOpenStateChangeEvents=   0   'False
               SendWarningEvents=   0   'False
               SendErrorEvents =   0   'False
               SendKeyboardEvents=   0   'False
               SendMouseClickEvents=   -1  'True
               SendMouseMoveEvents=   0   'False
               SendPlayStateChangeEvents=   -1  'True
               ShowCaptioning  =   0   'False
               ShowControls    =   0   'False
               ShowAudioControls=   0   'False
               ShowDisplay     =   0   'False
               ShowGotoBar     =   0   'False
               ShowPositionControls=   0   'False
               ShowStatusBar   =   0   'False
               ShowTracker     =   0   'False
               TransparentAtStart=   0   'False
               VideoBorderWidth=   0
               VideoBorderColor=   0
               VideoBorder3D   =   0   'False
               Volume          =   -410
               WindowlessVideo =   0   'False
            End
         End
      End
   End
End
Attribute VB_Name = "frmMain"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

' Reference to current Tome
Public Tome As New Tome
' Reference to current Plot
Public Area As New Area
' Reference to current Map in Plot
Public Map As New Map

' Reference to current Encounter in Map
Public EncounterNow As New Encounter
' Always points to the current Creature taking a turn
Public CreatureWithTurn As New Creature
' Points to Creature Selling objects
Dim CreatureSelling As Creature
' Below are all used by Triggers ONLY
Public CreatureNow As New Creature
Public CreatureTarget As New Creature
Public ItemNow As New Item
Public ItemTarget As New Item

' Creatures now in Menu
Dim MenuParty(4) As Creature
Dim MenuPartyIndex As Integer
' Stack of Text for DialogBrief
Dim DialogBriefSet As New Collection

' Global Variables (accessible via Triggers)
Public GlobalAttackRoll As Integer
Public GlobalArmorRoll As Integer
Public GlobalHitLocation As String
Public GlobalDamageRoll As Integer
Public GlobalDieTypeRoll As Integer
Public GlobalDieCountRoll As Integer
Public GlobalOffer As Integer
Public GlobalSkillLevel As Integer
Public GlobalDamageStyle As Integer
Public GlobalPickLockChance As Integer
Public GlobalRemoveTrapChance As Integer
Public GlobalIntegerA As Integer
Public GlobalIntegerB As Integer
Public GlobalIntegerC As Integer
Public GlobalTextA As String
Public GlobalTextB As String
Public GlobalTextC As String
Public GlobalDayName As String
Public GlobalMoonName As String
Public GlobalYearName As String
Public GlobalTurnName As String
Public GlobalMusicName As String
Public GlobalSpellFizzleChance As Integer
Public GlobalTicks As Integer

' Game Options
Const bdOptionsCount As Integer = 12
Dim GlobalInterfaceList As Collection
Dim GlobalInterfaceIndex As Integer
Dim GlobalDiceList As Collection
Dim GlobalDiceIndex As Integer

' Debug Variables
Public DebugQue As New Collection
Public DebugHeader As String
Dim DebugTop As Integer
Dim DebugThumbY As Integer

' Constants for Misc Interface Pieces
Const bdIntWidth As Integer = 90
Const bdIntHeight As Integer = 16

' Variables for Tome Wizard
Dim TomeWizardParty As Integer
Dim TomeWizardLevel As Integer
Dim TomeWizardStory As Integer
Dim TomeWizardSize As Integer
Dim UberWizMaps As UberWizard
Dim BuildMessage As String

' Scratch variables
Dim Darker As Integer
Dim DarkDir As Integer

' Scroll Box Variables
Dim ScrollThumbY As Integer
Dim ScrollTop As Integer
Dim ScrollSelect As Integer
Dim ScrollList As Collection
Dim ScrollList2 As Collection
Dim JournalThumbY As Integer
Dim JournalTop As Integer
Dim JournalList As Collection

' Sorcery variables
Public GlobalSaveStyle As Integer

' Create Character variables
Const bdCPCShowStats As Integer = 0
Const bdCPCShowSkills As Integer = 1
Const bdCPCShowNoName As Integer = 2
Const bdFaceDM As Integer = 198
Const bdFaceBlank As Integer = 132
Const bdFaceScroll As Integer = 264
Const bdFaceSelect As Integer = 330
Const bdFaceMin As Integer = 462

' Inventory variables
Dim InvX(128) As Integer
Dim InvY(128) As Integer
Dim InvZ(128) As Integer
Dim InvC(80) As Integer
Dim InvDragMode As Integer
Dim InvDragItem As New Item
Dim InvDragPos As Integer
Dim InvDragIndex As Integer
Dim InvContainer As Item
Dim InvNowShow As Integer
Dim InvTopIndex As Integer
Dim InvTooMany As Integer
Const bdInvItems As Integer = 0
Const bdInvStatus As Integer = 1
Const bdInvObjects As Integer = 0
Const bdInvWear As Integer = 1
Const bdInvContainer As Integer = 2
Const bdInvEncounter As Integer = 3
Const bdInvParty As Integer = 4

' Font related variables
Dim aX(3, 89) As Integer, aY(3, 89) As Integer, aW(3, 89) As Integer
Const bdFontSmallWhite As Integer = 0
Const bdFontNoxiousWhite As Integer = 1
Const bdFontNoxiousGold As Integer = 2
Const bdFontNoxiousGrey As Integer = 3
Const bdFontNoxiousBlack As Integer = 4
Const bdFontElixirWhite As Integer = 5
Const bdFontElixirGold As Integer = 6
Const bdFontElixirGrey As Integer = 7
Const bdFontElixirBlack As Integer = 8
Const bdFontLargeWhite As Integer = 9

'*************************************************************************
' Combat related variables
'*************************************************************************
Dim Turns(48) As Grid
Dim Paint(48) As Integer
Dim CombatTurn As Integer
Dim TurnNow As Integer
Dim Target As Integer
Dim CombatMouseX As Integer, CombatMouseY As Integer
Dim LastTarget As Integer
Dim TargetCreatureRange As Integer
Dim CombatStepRow(50) As Integer
Dim CombatStepCol(50) As Integer
Dim CombatStepTop As Integer
Dim Combat20 As Integer, Combat20Bonus As Integer, CombatDmgBonus As Integer
Dim CombatDiceType(5) As Integer, CombatDiceValue(5) As Integer

Const bdCombatGridWidth As Integer = 48
Const bdCombatGridHeight As Integer = 24
Const bdCombatTop As Integer = 135
Const bdCombatLeft As Integer = 12
Const bdMoveToward As Integer = 0
Const bdMoveAway As Integer = 1
Const bdMoveClick As Integer = 2
Const bdMoveFlee As Integer = 3
Const bdMoveClosest As Integer = 0
Const bdMoveFarthest As Integer = 1
Const bdMoveStrongest As Integer = 2
Const bdMoveWeakest As Integer = 3
Const bdMoveRandom As Integer = 4
Const bdMoveTarget As Integer = 5
Const bdSFXFromHead As Integer = 0
Const bdSFXFromCenter As Integer = 1
Const bdSFXFling As Integer = 0
Const bdSFXStream As Integer = 1
Const bdSFXBurstHere As Integer = 2
Const bdSFXBurstThere As Integer = 3
Const bdSFXDown As Integer = 4
Const bdSFXAround As Integer = 5
Const bdSFXArch As Integer = 6
Const bdSFXSlow As Integer = 0
Const bdSFXMedium As Integer = 1
Const bdSFXFast As Integer = 2
Const bdContextDice As Integer = 31
Const bdCombatAttitudeWait As Integer = 1
Const bdCombatAttitudeWait2 As Integer = 2
Const bdCombatAttitudeDefend As Integer = 3

' Variables to store picture file names and info
Dim TileSetLoaded As String
Dim SFXFile() As String
Dim MaxSFX As Integer
Dim CommonScale As Double
Dim PicSize As Double
Dim LosDir(5, 5) As Integer
Dim MicroMapLeft As Integer, MicroMapTop As Integer
Dim picBlackHeightSmall As Integer
Const bdBlackWidth As Integer = 288
Dim MicroMapScale As Double
Const bdMaxItemPics As Integer = 48
Dim ItemPicFile(bdMaxItemPics) As String
Dim ItemPicTime(bdMaxItemPics) As Double
Dim ItemPicWidth(bdMaxItemPics) As Byte
Dim ItemPicHeight(bdMaxItemPics) As Byte
Const bdMaxMonsPics As Integer = 12
Dim PicFile(bdMaxMonsPics) As String
Dim PicPortrait(bdMaxMonsPics) As String
Dim PicFileTime(bdMaxMonsPics) As Double
Const bdMicroSize As Double = 0.25
Const bdMicroSizeX As Integer = 52
Const bdMicroSizeY As Integer = 76
Const bdMicroSizeWidth As Integer = 295
Const bdMicroSizeHeight As Integer = 228
Const bdTileWidth As Integer = 24
Const bdTileHeight As Integer = 18
Const bdTileBlack As Integer = -1
Const bdTileGrey As Integer = -2
Const bdTileDark As Integer = -3
Const bdMapPartySize As Double = 0.3

' Variables to store Create Character information
Dim TomeList As Collection
Dim TomeRoster As Collection
Dim TomeRosterSelect As Integer
Dim TomeMenu As Integer
Dim TomeAction As Integer
Dim TomeIndex As Integer
Dim TomeRosterTop As Integer
Dim TomeRosterDrag As Integer, TomeRosterDragX As Integer, TomeRosterDragY As Integer
Dim TomeListTop As Integer
Dim Worlds As Collection
Dim WorldNow As World
Dim KingdomNow As Kingdom
Dim KingdomIndex As Integer
Dim KingdomNames(11) As String
Dim CreateNameNew As String
Dim CreateSkillsIndex As Integer
Dim CreateNameIndex As Integer
Dim CreatePictureIndex As Integer
Dim CreatePCReturn As Integer
Dim TomeSavePos As Integer
Dim TomeSavePathName As String
Dim CombatAction1 As Integer, CombatAction2 As Integer
Const bdTomeNew As Integer = 0
Const bdTomeGather As Integer = 1
Const bdCreatePCKingdom As Integer = 2
Const bdCreatePCPicture As Integer = 3
Const bdCreatePCSkills As Integer = 4
Const bdCreatePCName As Integer = 5
Const bdTomeSaves As Integer = 6
Const bdTomeOptions As Integer = 7
Const bdTomeSaveAs As Integer = 8
Const bdMenuSkill As Integer = 9

' Variables for in game Menus
Dim Frozen As Integer
Dim JournalDragDrop As Integer, JournalX As Integer, JournalY As Integer
Public JournalMode As Integer
Dim PartyLeft As Integer
Dim SplashNow As Integer, KillSplash As Integer
Dim CutSceneNow As Integer
Dim ActionNow As Integer
Dim MenuNow As Integer
Dim ClickX As Integer, ClickY As Integer
Dim HintX As Integer, HintY As Integer
Dim RuneMenuX(19) As Integer, RuneMenuY(19) As Integer
Dim BtnClick As Integer
Dim TargetAllowDead As Integer
Const bdMenuActionDefault As Integer = -1
Const bdMenuDefault As Integer = 0
Const bdMenuOptions As Integer = 1
Const bdMenuInventory As Integer = 3
Const bdMenuSearch As Integer = 4
Const bdMenuTalkWith As Integer = 7
Const bdMenuEncounter As Integer = 9
Const bdMenuMapParty As Integer = 10
Const bdCombatMenuPC As Integer = 13
Const bdMenuTargetCreature As Integer = 15
Const bdMenuTargetItem As Integer = 16
Const bdMenuTargetAny As Integer = 17
Const bdMenuTargetParty As Integer = 18

' Variables for dialog box
Dim ConvoAction As Integer
Dim SorceryAction As Integer
Dim ReplyIndex(16) As Integer
Dim ReplyHeight(16) As Integer
Dim ReplySelect As Integer
Dim ReplyTop As Integer
Dim ReplyList(16) As String
Dim ButtonList(4) As String
Dim DialogStyle As Integer
Public DialogText As String
Dim DialogReplySelect As Integer
Dim DialogReplyTop As Integer
Dim DialogReplyList(16) As String
Dim DialogReplyHeight(16) As Integer

' List Box for Buy/Sell
Dim SellThumbY As Integer
Dim SellTop As Integer
Dim SellSelect As Integer
Dim BuyRate As Double
Dim BuyStyle As Integer
Dim BuyFrom As Object
Dim BuyThumbY As Integer
Dim BuyTop As Integer
Dim BuySelect As Integer
' NPC is always SellList, PC is always BuyList
Dim SellList As Collection
Dim SellList2Index As Collection
Dim BuyList As Collection
Dim BuyList2Index As Collection

' Variables for find path routine
Dim DirX(7) As Integer, DirY(7) As Integer
Dim TotalStepsTaken As Integer

' Constants for drawing the map
Const bdMapBottom As Integer = 0
Const bdMapMiddle As Integer = 1
Const bdMapItems As Integer = 2
Const bdMapMonsters As Integer = 3
Const bdMapParty As Integer = 4
Const bdMapDoors As Integer = 5
Const bdMapTop As Integer = 6
Const bdMapDim As Integer = 7
Const bdSideLeft As Integer = 1
Const bdSideTop As Integer = 2
Const bdSideRight As Integer = 4
Const bdSideFirstBottom As Integer = 8
Const bdSideSecondBottom As Integer = 16

Public Sub DebugAdd(TrigX As Trigger, StmtX As Statement)
    Dim c As Integer, FactoidX As Factoid, Text As String, Text2 As String
    ' Add Statement to Que
    c = 1
    For Each FactoidX In DebugQue
        If FactoidX.Index >= c Then
            c = FactoidX.Index + 1
        End If
    Next FactoidX
    ' Set the index and add the door. Return the new door's index.
    Set FactoidX = New Factoid
    FactoidX.Index = c
    DebugQue.Add Item:=FactoidX, Key:="F" & FactoidX.Index
    ' Show Statement
    modBD.StatementToText Tome, Area, TrigX, StmtX, Text
    FactoidX.Text = Text
    ' Decrypt Statement
'    Select Case StmtX.Statement
'        Case 0, 3, 7, 10, 23 ' <None>, Else, EndIf, Next, Runes
'        Case 1, 11, 14, 15 ' Label, Branch, Select
'            Text = GetVarContext(StmtX.B(0), StmtX.B(1))
'        Case 2, 4, 5, 6, 8, 12 ' If, ElseIf, And, Or, While, Put
'            Select Case StmtX.B(2)
'                Case 0
'                    Text = "Equals"
'                Case 1
'                    Text = "+"
'                Case 2
'                    Text = "-"
'                Case 3
'                    Text = "*"
'                Case 4
'                    Text = "Divided By"
'                Case 5
'                    Text = ">"
'                Case 6
'                    Text = "<"
'                Case 7
'                    Text = "> Or Equal"
'                Case 8
'                    Text = "< Or Equal"
'                Case 9
'                    Text = "Or"
'                Case 10
'                    Text = "And"
'                Case 11
'                    Text = "Xor"
'                Case 12
'                    Text = "Like"
'            End Select
'            Text = GetVarContext(StmtX.B(0), StmtX.B(1)) & " " & Text & " " & GetVarContext(StmtX.B(3), StmtX.B(4))
'            If StmtX.Statement = 12 Then
'                Text = Text & " Into " & ContextToText(StmtX.B(5)) & "." & VarToText(StmtX.B(5), StmtX.B(6))
'            End If
End Sub

Public Sub DebugShow()
    Dim Found As Integer, OldMouse As Integer
    If GlobalDebugMode = 1 Then
        ' Setup with List
        DialogSetUp bdDlgDebug
        DialogSetButton 1, "Done"
        DialogSetButton 2, "Halt"
        DebugTop = 1
        DebugList
        DialogShow "DM", ""
        DialogHide
        If ConvoAction = 0 Then ' Halt, Turn Off Debug
            GlobalDebugMode = 0
        End If
        Set DebugQue = New Collection
    End If
End Sub

Public Sub DebugList()
    Dim n As Integer, c As Integer, rc As Long
    Dim FactoidX As Factoid
    n = 0: picConvoList.Cls
    For c = 0 To Least(18, DebugQue.Count - DebugTop)
        ' Show Description
        ShowText picConvoList, 8, 6 + 14 * n, 354, 10, bdFontSmallWhite, DebugQue(DebugTop + c).Text, False, False
        n = n + 1
    Next c
    ScrollBarShow picConvoList, 331, 2, 269, DebugTop, DebugQue.Count - 18, 0
End Sub

Private Sub DebugClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer, rc As Long
    If PointIn(AtX, AtY, 331, 2, 18, 269) Then
        ' ScrollBar Click
        If ScrollBarClick(AtX, AtY, ButtonDown, picConvoList, 331, 2, 269, DebugTop, DebugQue.Count, 18) = True Then
            DebugList
        End If
    End If
End Sub

Public Function GetRunePool(Index As Integer) As Integer
    GetRunePool = Map.Runes(Index)
End Function

Public Sub LetRunePool(Index As Integer, NewValue As Integer)
    Map.Runes(Index) = NewValue
End Sub


Public Sub CutSceneVideo(VideoFile As String, Optional AlternatePath As Variant)
    Dim FileName As String, PosY As Integer
    Dim OldFrozen As Integer, OldInventory As Integer, OldConvo As Integer, OldTalk As Integer, OldGrid As Integer
    ' CutScene trumps everything else
    OldFrozen = Frozen
    OldInventory = picInventory.Visible
    OldConvo = picConvo.Visible
    OldTalk = picTalk.Visible
    OldGrid = picGrid.Visible
    Frozen = True
    picInventory.Visible = False
    picConvo.Visible = False
    picTalk.Visible = False
    picGrid.Visible = False
    Screen.MousePointer = 11
    picMap.Cls
    ' Find location of video
    FileName = Dir(App.Path & "\data\video\" & VideoFile)
    If FileName = "" And IsMissing(AlternatePath) = False Then
        FileName = Dir(AlternatePath & "\" & VideoFile)
        If FileName = "" Then
            Exit Sub
        Else
            ChDir AlternatePath
        End If
    Else
        ChDir App.Path & "\data\video"
    End If
    ' Center Video display and play
    fraMediaPlayerAVI.Left = 0: fraMediaPlayerAVI.Top = 0
    fraMediaPlayerAVI.Width = picBox.Width: fraMediaPlayerAVI.Height = picBox.Height
    MediaPlayerAVI.FileName = VideoFile
'    MediaPlayerAVI.Left = ((picBox.Width - MediaPlayerAVI.Width / Screen.TwipsPerPixelX) / 2) * Screen.TwipsPerPixelX
'    MediaPlayerAVI.Top = ((picBox.Height - MediaPlayerAVI.Height / Screen.TwipsPerPixelY) / 2) * Screen.TwipsPerPixelY
    MediaPlayerAVI.Left = 0
    MediaPlayerAVI.Top = 0
    MediaPlayerAVI.Height = fraMediaPlayerAVI.Height * Screen.TwipsPerPixelY
    MediaPlayerAVI.Width = fraMediaPlayerAVI.Width * Screen.TwipsPerPixelX
    MediaPlayerAVI.Play
    fraMediaPlayerAVI.Visible = True
    picMap.Refresh
    MessageShow "Click to Continue", 0
    Screen.MousePointer = 0
    CutSceneNow = True
    Do Until CutSceneNow = False
        DoEvents
    Loop
    fraMediaPlayerAVI.Visible = False
    ' Put everything back
    Frozen = OldFrozen
    picInventory.Visible = OldInventory
    picConvo.Visible = OldConvo
    picTalk.Visible = OldTalk
    picGrid.Visible = OldGrid
    If picGrid.Visible = True Then
        CombatWallpaper
        CombatDraw
    Else
        DrawMapAll
    End If
End Sub

Public Sub CutScene(Style As Integer, Text As String, PictureFile As String)
    Dim FileName As String, PosY As Integer
    Dim OldFrozen As Integer, OldInventory As Integer, OldConvo As Integer, OldTalk As Integer, OldGrid As Integer
    ' CutScene trumps everything else
    OldFrozen = Frozen
    OldInventory = picInventory.Visible
    OldConvo = picConvo.Visible
    OldTalk = picTalk.Visible
    OldGrid = picGrid.Visible
    Frozen = True
    picInventory.Visible = False
    picConvo.Visible = False
    picTalk.Visible = False
    picGrid.Visible = False
    Screen.MousePointer = 11
    picMap.Cls: picWallPaper.Cls
    If PictureFile <> "" And Style < 5 Then
        FileName = Dir(Tome.FullPath & "\" & PictureFile)
        If FileName <> "" Then
            picWallPaper.Picture = LoadPicture(Tome.FullPath & "\" & FileName)
        Else
            Style = 5   ' Couldn't load picture, so default to no picture
        End If
    End If
    Select Case Style
        Case 0  ' Picture Left, Text Right
            PosY = ShowText(picMap, picWallPaper.Width + 12 + (picBox.Width - 608) / 2, 0, _
                Greatest(608 - picWallPaper.Width - 18, 1), _
                picBox.Height, bdFontNoxiousWhite, Text, False, True)
            picMap.Cls
            picWallPaper.Top = (picBox.Height - Greatest(PosY, picWallPaper.Height)) / 2
            picWallPaper.Left = 6 + (picBox.Width - 608) / 2
            picWallPaper.Visible = True
            ShowText picMap, picWallPaper.Width + 12 + (picBox.Width - 608) / 2, _
                (picBox.Height - Greatest(PosY, picWallPaper.Height)) / 2, _
                Greatest(608 - picWallPaper.Width - 18, 1), _
                picBox.Height, bdFontNoxiousWhite, Text, False, False
        Case 1  ' Picture Right, Text Left
            PosY = ShowText(picMap, 6 + (picBox.Width - 608) / 2, 0, _
                Greatest(608 - picWallPaper.Width - 18, 1), _
                picBox.Height, bdFontNoxiousWhite, Text, False, True)
            picMap.Cls
            picWallPaper.Top = (picBox.Height - Greatest(PosY, picWallPaper.Height)) / 2
            picWallPaper.Left = (picBox.Width - 608) / 2 + 12 + Greatest(608 - picWallPaper.Width - 18, 1)
            picWallPaper.Visible = True
            ShowText picMap, 6 + (picBox.Width - 608) / 2, _
                (picBox.Height - Greatest(PosY, picWallPaper.Height)) / 2, _
                Greatest(608 - picWallPaper.Width - 18, 1), _
                picBox.Height, bdFontNoxiousWhite, Text, False, False
        Case 2  ' Picture Top, Text Bottom
            PosY = ShowText(picMap, (picBox.Width - 608) / 2, 0, _
                608, picBox.Height, bdFontNoxiousWhite, Text, True, True)
            picMap.Cls
            picWallPaper.Top = (picBox.Height - PosY - picWallPaper.Height - 6) / 2
            picWallPaper.Left = (picBox.Width - picWallPaper.Width) / 2
            picWallPaper.Visible = True
            ShowText picMap, (picBox.Width - 608) / 2, _
                picWallPaper.Top + picWallPaper.Height + 6, _
                608, picBox.Height, bdFontNoxiousWhite, Text, False, True
        Case 3  ' Picture Bottom, Text Top
            PosY = ShowText(picMap, (picBox.Width - 608) / 2, 0, _
                608, picBox.Height, bdFontNoxiousWhite, Text, True, True)
            picMap.Cls
            picWallPaper.Top = (picBox.Height - PosY - picWallPaper.Height - 6) / 2 + PosY + 6
            picWallPaper.Left = (picBox.Width - picWallPaper.Width) / 2
            picWallPaper.Visible = True
            ShowText picMap, (picBox.Width - 608) / 2, _
                (picBox.Height - PosY - picWallPaper.Height - 6) / 2, _
                608, picBox.Height, bdFontNoxiousWhite, Text, False, True
        Case 4  ' Picture Center
            picWallPaper.Left = (picBox.Width - picWallPaper.Width) / 2
            picWallPaper.Top = (picBox.Height - picWallPaper.Height) / 2
            picWallPaper.Visible = True
        Case 5  ' Text Center
            PosY = ShowText(picMap, (picBox.Width - 608) / 2, 0, _
                608, picBox.Height, bdFontNoxiousWhite, Text, True, True)
            picMap.Cls
            ShowText picMap, (picBox.Width - 608) / 2, _
                (picBox.Height - PosY) / 2, _
                608, picBox.Height, bdFontNoxiousWhite, Text, False, True
    End Select
    picMap.Refresh
    MessageShow "Click to Continue", 0
    Screen.MousePointer = 0
    CutSceneNow = True
    Do Until CutSceneNow = False
        DoEvents
    Loop
    picWallPaper.Visible = False
    ' Put everything back
    Frozen = OldFrozen
    picInventory.Visible = OldInventory
    picConvo.Visible = OldConvo
    picTalk.Visible = OldTalk
    picGrid.Visible = OldGrid
    If picGrid.Visible = True Then
        CombatWallpaper
        CombatDraw
    End If
End Sub

Public Sub CutSceneHide()
    picWallPaper.Visible = False
    MessageClear
    ' Redraw Map
    DrawMapAll
    MoveParty
    picMap.Refresh
    frmMain.Refresh
    ActionNow = 0
End Sub

Private Sub MapCenter(XMap As Integer, YMap As Integer)
    Map.Left = XMap + 2
    Map.Top = YMap - Int(Sqr((picMap.ScaleWidth ^ 2) + (picMap.ScaleHeight ^ 2)) / 108) + 1
End Sub

Private Sub MovePartySet(AtClickX As Integer, AtClickY As Integer, _
    Optional AtMapX As Variant, Optional AtMapY As Variant)
    Dim x As Integer, y As Integer, c As Integer
    Dim MoveToX As Integer, MoveToY As Integer
    Dim CreatureX As Creature
    If IsMissing(AtMapX) Or IsMissing(AtMapY) Then
        If Int(AtClickY / 16) Mod 3 = 1 _
            Or (Int(AtClickY / 8) Mod 3 = 1 And Int((AtClickX - 24) / 48) Mod 2 = 0) Then
            MoveToX = Map.Left + Int(AtClickX / 96) - Int(AtClickY / 48)
            MoveToY = Map.Top + Int(AtClickX / 96) + Int(AtClickY / 48)
        Else
            MoveToX = Map.Left + Int((AtClickX - 48) / 96) - Int((AtClickY - 24) / 48)
            MoveToY = Map.Top + Int((AtClickX + 48) / 96) + Int((AtClickY - 24) / 48)
        End If
    Else
        MoveToX = CInt(AtMapX): MoveToY = CInt(AtMapY)
    End If
    Tome.MoveToX = MoveToX: Tome.MoveToY = MoveToY
    FindPath Tome
    ' Play a sound (maybe)
    If GlobalWAVState = 1 Then
'        PlaySound "step" & Int(Rnd * 4) + 1, False
    End If
    c = -1
    For Each CreatureX In Tome.Creatures
        c = LoopNumber(0, 8, c, 1)
        CreatureX.TileSpot = c
    Next CreatureX
    tmrMoveParty.Enabled = True
End Sub

Public Function CombatApplyDamage(Target As Creature, Damage As Integer) As Integer
    Dim c As Integer, NoFail As Integer, ItemX As Item, CreatureX As Creature
    ' If already dead, this does nothing more
    If Target.HPNow < 1 Then
        CombatApplyDamage = 0
        Exit Function
    End If
    ' Fire Pre-ApplyDamage
    GlobalDamageRoll = Damage
    Set CreatureNow = Target
    Set ItemNow = Target.ItemInHand
    NoFail = FireTriggers(Target, bdPreApplyDamage)
    For Each ItemNow In Target.Items
        If ItemNow.IsReady = True Then
            Set CreatureNow = Target
            NoFail = FireTriggers(ItemNow, bdPreApplyDamage)
        End If
    Next ItemNow
    ' Apply Damage
    Target.HPNow = Target.HPNow - GlobalDamageRoll
    ' Fire Post-ApplyDamage
    Set CreatureNow = Target
    Set ItemNow = Target.ItemInHand
    NoFail = FireTriggers(Tome, bdPostApplyDamage)
    Set CreatureNow = Target
    Set ItemNow = Target.ItemInHand
    NoFail = FireTriggers(Target, bdPostApplyDamage)
    For Each ItemNow In Target.Items
        If ItemNow.IsReady = True Then
            Set CreatureNow = Target
            NoFail = FireTriggers(ItemNow, bdPostApplyDamage)
        End If
    Next ItemNow
    ' Determine if killed
    If Target.HPNow < 1 Then
        ' Fire Pre-Death
        Set CreatureNow = Target
        Set ItemNow = Target.ItemInHand
        NoFail = FireTriggers(Target, bdPreDeath)
        For Each ItemNow In Target.Items
            If ItemNow.IsReady = True Then
                Set CreatureNow = Target
                NoFail = FireTriggers(ItemNow, bdPreDeath)
            End If
        Next ItemNow
    End If
    ' If still dead, then play dead sound
    If Target.HPNow < 1 Then
        If Target.DieWAV = "" Then
            If Target.Friendly = False Then
                PlaySound "MonsDie", True
            Else
                If Target.Male = True Then
                    PlaySound "PCDie", True
                Else
                    PlaySound "PCDie2", True
                End If
            End If
        Else
            PlaySound Target.DieWAV, False
            If Target.DieWAVOneTime = True Then
                Target.DieWAV = ""
                Target.DieWAVOneTime = False
            End If
        End If
        ' Fire Post-Death
        Set CreatureNow = Target
        Set ItemNow = Target.ItemInHand
        NoFail = FireTriggers(Target, bdPostDeath)
        For Each ItemNow In Target.Items
            If ItemNow.IsReady = True Then
                Set CreatureNow = Target
                NoFail = FireTriggers(ItemNow, bdPostDeath)
            End If
        Next ItemNow
        ' Redraw Combat screen (if necessary)
        If picGrid.Visible = True Then
            CombatDraw
        Else
            MenuDrawParty
        End If
    Else
        If picGrid.Visible = True Then
            CombatDrawAttack CreatureWithTurn, CreatureTarget, True
            picToHit.Refresh
            BorderDrawButtons 0
            frmMain.Refresh
        Else
            MenuDrawParty
        End If
    End If
End Function

Private Sub CombatDrawAttack(FromCreature As Creature, ToCreature As Creature, ShowDice As Integer)
    Dim c As Integer, rc As Long, HasRunes As Integer
    Dim x As Integer, y As Integer, Width As Integer
    ' Redraw Bottom
    picToHit.Cls
    BorderDrawBottom
    ' Location of Text
    y = frmMain.ScaleHeight - 14: x = picToHit.Left: Width = picToHit.ScaleWidth
    ' Draw the appropriate text
    If FromCreature.Friendly = True Then
        MenuDrawFace FromCreature, 5
        If FromCreature.ItemInHand.Name <> "Hand" Then
            ShowText frmMain, x, y, Width, 14, bdFontNoxiousWhite, FromCreature.Name & " * " & FromCreature.ItemInHand.Name, False, False
        Else
            ShowText frmMain, x, y, Width, 14, bdFontNoxiousWhite, FromCreature.Name, False, False
        End If
    Else
        MenuDrawFace FromCreature, 6
        If FromCreature.ItemInHand.Name <> "Hand" Then
            ShowText frmMain, x, y, Width, 14, bdFontNoxiousWhite, FromCreature.Name & " * " & FromCreature.ItemInHand.Name, 1, False
        Else
            ShowText frmMain, x, y, Width, 14, bdFontNoxiousWhite, FromCreature.Name, 1, False
        End If
    End If
    If FromCreature.Name <> ToCreature.Name Or FromCreature.Index <> ToCreature.Index Then
        ' Show Defense Number
        ShowText picToHit, 128, 8, 46, 28, bdFontLargeWhite, Format(ToCreature.Defense, "##0"), True, False
        ' Show Creature Face and ItemInHand
        If FromCreature.Friendly = True Then
            MenuDrawFace ToCreature, 6
            If ToCreature.ItemInHand.Name <> "Hand" Then
                ShowText frmMain, x, y, Width, 14, bdFontNoxiousWhite, ToCreature.Name & " * " & ToCreature.ItemInHand.Name, 1, False
            Else
                ShowText frmMain, x, y, Width, 14, bdFontNoxiousWhite, ToCreature.Name, 1, False
            End If
        Else
            MenuDrawFace ToCreature, 5
            If ToCreature.ItemInHand.Name <> "Hand" Then
                ShowText frmMain, x, y, Width, 14, bdFontNoxiousWhite, ToCreature.Name & " * " & ToCreature.ItemInHand.Name, False, False
            Else
                ShowText frmMain, x, y, Width, 14, bdFontNoxiousWhite, ToCreature.Name, False, False
            End If
        End If
        ' ShowDice (if needed)
        If ShowDice = True Then
            For c = 0 To 5
                If CombatDiceType(c) <> 0 Then
                    DiceDraw c, CombatDiceType(c), CombatDiceValue(c), True
                End If
            Next c
            If Combat20Bonus < 0 Then
                ShowText picToHit, 132, 40, 40, 10, bdFontSmallWhite, Format(Combat20Bonus), 1, False
            ElseIf Combat20Bonus > 0 Then
                ShowText picToHit, 132, 40, 40, 10, bdFontSmallWhite, "+" & Format(Combat20Bonus), 1, False
            End If
            If CombatDmgBonus < 0 Then
                ShowText picToHit, 136 + 1 * 46, 40, 40, 10, bdFontSmallWhite, Format(CombatDmgBonus), 1, False
            ElseIf CombatDmgBonus > 0 Then
                ShowText picToHit, 136 + 1 * 46, 40, 40, 10, bdFontSmallWhite, "+" & Format(CombatDmgBonus), 1, False
            End If
            ' Show Hit Location
        End If
        ' Show current Armor Chits
        c = CombatRollArmor(ToCreature, False, 0)
    End If
    picToHit.Refresh
    BorderDrawButtons 0
    frmMain.Refresh
End Sub

Public Sub MenuDrawParty()
    Dim c As Integer, i As Integer, rc As Long
    ' Clear the faces
    For c = 0 To 5
        rc = BitBlt(picMenu.hdc, c * 122, 0, 32, 84, picMisc.hdc, 139, 89, SRCCOPY)
        If c < 5 Then
            rc = BitBlt(picMenu.hdc, 32 + c * 122, 0, 90, 84, picMisc.hdc, 0, 36, SRCCOPY)
        End If
    Next c
    ' Draw faces
    For c = 0 To 4
        If PartyLeft + c < Tome.Creatures.Count Then
            Set MenuParty(c) = Tome.Creatures(PartyLeft + c + 1)
            If picGrid.Visible = False Then
                MenuDrawFace MenuParty(c), c
            End If
        Else
            rc = BitBlt(picMenu.hdc, 36 + c * 122, 4, 66, 76, picFaces.hdc, 66, 0, SRCAND)
            rc = BitBlt(picMenu.hdc, 36 + c * 122, 4, 66, 76, picFaces.hdc, 0, 0, SRCPAINT)
        End If
    Next c
    ' Draw Scroll Arrows
    If PartyLeft > 0 Then
        ' Left Arrow
        rc = BitBlt(picMenu.hdc, 8, 32, 18, 18, picMisc.hdc, 144, 18, SRCCOPY)
    End If
    If PartyLeft + 5 < Tome.Creatures.Count Then
        ' Right Arrow
        rc = BitBlt(picMenu.hdc, 618, 32, 18, 18, picMisc.hdc, 108, 18, SRCCOPY)
    End If
    ' Draw select box
    rc = BitBlt(picMenu.hdc, 36 + MenuPartyIndex * 122, 4, 66, 76, picFaces.hdc, bdFaceSelect + 66, 0, SRCAND)
    rc = BitBlt(picMenu.hdc, 36 + MenuPartyIndex * 122, 4, 66, 76, picFaces.hdc, bdFaceSelect, 0, SRCPAINT)
    ' Redraw buttons
    BorderDrawButtons 0
    frmMain.Refresh
    picMenu.Refresh
End Sub

Private Sub MenuDrawFace(CreatureX As Creature, Loc As Integer)
    Dim rc As Integer
    Dim TriggerX As Trigger
    ' Draw face
    LoadCreaturePic CreatureX
    If picGrid.Visible = True Then
        ' In combat
        rc = BitBlt(picToHit.hdc, 36 + 388 * Abs(Loc = 6), 4, 66, 76, picFaces.hdc, bdFaceMin + CreatureX.Pic * 66, 0, SRCCOPY)
        MenuDrawStats CreatureX, Loc
    Else
        ' On Menu
        rc = BitBlt(picMenu.hdc, 36 + Loc * 122, 4, 66, 76, picFaces.hdc, bdFaceMin + CreatureX.Pic * 66, 0, SRCCOPY)
        If CreatureX.AllowedTurn = False Then
            rc = BitBlt(picMenu.hdc, 36 + Loc * 122, 4, 66, 76, picFaces.hdc, 66, 0, SRCAND)
            rc = BitBlt(picMenu.hdc, 36 + Loc * 122, 4, 66, 76, picFaces.hdc, 0, 0, SRCPAINT)
        End If
        MenuDrawStats CreatureX, Loc
    End If
End Sub

Private Sub MenuDrawStats(CreatureX As Creature, Loc As Integer)
    Dim c As Integer, rc As Long
    Dim PicX As PictureBox, PosX As Integer, Height As Integer
    If picGrid.Visible = True Then
        Set PicX = picToHit
        PosX = 106 + 388 * Abs(Loc = 6)
    Else
        Set PicX = picMenu
        PosX = 106 + Loc * 122
    End If
    ' HitPoints
    If CreatureX.HPMax > 0 And CreatureX.HPNow > 0 Then
        Height = 84 * (CreatureX.HPNow / CreatureX.HPMax)
        Select Case (CreatureX.HPNow / CreatureX.HPMax) * 100
            Case 0 To 50
                c = 32
            Case Else
                c = 16
        End Select
    Else
        c = 0
        Height = 0
    End If
    rc = BitBlt(PicX.hdc, PosX, 0, 16, 84 - Height, picMisc.hdc, 90, 36, SRCCOPY)
    rc = BitBlt(PicX.hdc, PosX, 0 + 84 - Height, 16, Height, picMisc.hdc, 90 + c, 36 + (84 - Height), SRCCOPY)
End Sub

Private Sub InventoryContainerClose()
    Dim c As Integer, rc As Long
    ' Close Container
    picContainer.Visible = False
    InvContainer.Selected = False
    ' If Inventory open, then redraw
    If picSearch.Visible = True Then
        SearchShow
    ElseIf picInventory.Visible = True Then
        InventoryShow bdInvItems
    End If
End Sub

Private Sub InventoryContainerDrag(AtX As Integer, AtY As Integer)
    Dim c As Integer, Found As Integer, i As Integer, x As Integer, y As Integer
    ' No matter what, shut off dragging Item
    InvDragItem.Selected = False
    InvDragMode = False
    picInvDrag.Visible = False
    If PointIn(AtX, AtY, picContainer.Left, picContainer.Top, picContainer.ScaleWidth, picContainer.ScaleHeight) = True Then
        ' Drop back into Container
        For c = 1 To 80
            x = picContainer.Left + 23 + ((c - 1) Mod 8) * 34
            y = picContainer.Top + 45 + Int((c - 1) / 8) * 34
            If PointIn(AtX, AtY, x, y, 34, 34) Then
                TradeItem CreatureWithTurn, CreatureWithTurn, bdInvContainer, bdInvContainer, InvC(c), c, InvDragItem
                InventoryContainerShow InvContainer
                Exit For
            End If
        Next c
    ElseIf picInventory.Visible = True And PointIn(AtX, AtY, picInventory.Left, picInventory.Top, picInventory.ScaleWidth, picInventory.ScaleHeight) = True Then
        ' Drop onto same creature
        TradeItem CreatureWithTurn, CreatureWithTurn, bdInvContainer, bdInvObjects, 0, 0, InvDragItem
        InventoryShow bdInvItems
    ElseIf AtY > picMenu.Top Then
        ' Drop to Party member
        c = Greatest(0, Least(Int((AtX - picMenu.Left) / 122), 4))
        If IsBetween(c, 0, Tome.Creatures.Count - 1) Then
            TradeItem CreatureWithTurn, MenuParty(c), bdInvContainer, bdInvObjects, 0, 0, InvDragItem
        End If
    Else
        TradeItem CreatureWithTurn, CreatureWithTurn, bdInvContainer, bdInvEncounter, 0, 0, InvDragItem
    End If
End Sub

Private Sub InventoryContainerClick(AtX As Integer, AtY As Integer, ButtonDown As Integer, Button As Integer)
    Dim c As Integer, i As Integer, rc As Long, ItemX As Item
    Dim Width As Integer, Height As Integer
    If PointIn(AtX, AtY, picContainer.ScaleWidth - 198, picContainer.ScaleHeight - 30, 90, 18) Then
        ' Empty
        ShowButton picContainer, picContainer.ScaleWidth - 198, picContainer.ScaleHeight - 30, "Empty", ButtonDown
        picContainer.Refresh
        If ButtonDown = False Then
            PlayClick
            If picSearch.Visible = True Then
                For Each ItemX In InvContainer.Items
                    TradeItem CreatureWithTurn, CreatureWithTurn, bdInvContainer, bdInvEncounter, 0, 0, ItemX
                Next ItemX
            ElseIf picInventory.Visible = True Then
                For Each ItemX In InvContainer.Items
                    TradeItem CreatureWithTurn, CreatureWithTurn, bdInvContainer, bdInvObjects, 0, 0, ItemX
                Next ItemX
            End If
            InventoryContainerShow InvContainer
            If InvContainer.Items.Count < 1 Then
                InventoryContainerClose
            End If
        End If
    ElseIf PointIn(AtX, AtY, picContainer.ScaleWidth - 102, picContainer.ScaleHeight - 30, 90, 18) Then
        ' Done
        ShowButton picContainer, picContainer.ScaleWidth - 102, picContainer.ScaleHeight - 30, "Done", ButtonDown
        picContainer.Refresh
        If ButtonDown = False Then
            PlayClick
            InventoryContainerClose
        End If
    ElseIf PointIn(AtX, AtY, picSearch.ScaleWidth - 294, picSearch.ScaleHeight - 30, 90, 18) And InvTooMany = True Then
        ' More
        ShowButton picSearch, picSearch.ScaleWidth - 294, picSearch.ScaleHeight - 30, "More", ButtonDown
        picSearch.Refresh
        If ButtonDown = False Then
            PlayClick
            ' Shuffle the Items
            For Each ItemX In InvContainer.Items
                If ItemX.InvSpot > 0 Then
                    InvContainer.RemoveItem "I" & ItemX.Index
                    ItemX.InvSpot = 0
                    InvContainer.AddItem.Copy ItemX
                End If
            Next ItemX
            InventoryContainerShow InvContainer
        End If
    ElseIf ButtonDown Then
        For c = 1 To 80
            If PointIn(AtX, AtY, 23 + ((c - 1) Mod 8) * 34, 45 + Int((c - 1) / 8) * 34, 34, 34) And InvC(c) > 0 Then
                Set ItemX = InvContainer.Items("I" & InvC(c))
                If Button = vbRightButton Then
                    PlayClick
                    ExamineItem ItemX
                    InventoryContainerShow InvContainer
                Else
                    picInvDrag.Cls
                    LoadItemPic ItemX
                    Select Case ItemPicWidth(ItemX.Pic)
                        Case 32: Width = 34
                        Case 64: Width = 68
                    End Select
                    Select Case ItemPicHeight(ItemX.Pic)
                        Case 32: Height = 34
                        Case 64: Height = 68
                        Case 96: Height = 102
                    End Select
                    For i = 1 To 80
                        If InvC(i) = ItemX.InvSpot Then InvC(i) = 0
                    Next i
                    picInvDrag.Width = Width: picInvDrag.Height = Height
                    rc = BitBlt(picInvDrag.hdc, 0, 0, Width, Height, picContainer.hdc, 22 + ((ItemX.InvSpot - 1) Mod 8) * 34, 44 + Int((ItemX.InvSpot - 1) / 8) * 34, SRCCOPY)
                    picInvDrag.Refresh
                    ' Ready for Drag/Drop
                    JournalX = AtX - 23 - ((ItemX.InvSpot - 1) Mod 8) * 34: JournalY = AtY - 45 - Int((ItemX.InvSpot - 1) / 8) * 34
                    Set InvDragItem = ItemX
                    InvDragPos = c
                    InvDragIndex = 0
                    InvDragMode = True
                    InvDragItem.Selected = True
                End If
                Exit For
            End If
        Next c
    End If
End Sub

Private Sub InventoryDragItem(AtX As Integer, AtY As Integer)
    Dim c As Integer, Found As Integer, FromList As Integer, ToList As Integer, i As Integer
    ' No matter what, shut off dragging Item
    InvDragItem.Selected = False
    InvDragItem.InvSpot = 0
    InvDragMode = False
    picInvDrag.Visible = False
    ' Drop where appropriate
    If PointIn(AtX, AtY, picContainer.Left, picContainer.Top, picContainer.Width, picContainer.Height) And picContainer.Visible = True Then
        ' Drop on Container
        TradeItem CreatureWithTurn, CreatureWithTurn, bdInvObjects, bdInvContainer, 0, 0, InvDragItem
        InventoryContainerShow InvContainer
    ElseIf PointIn(AtX, AtY, picInventory.Left, picInventory.Top, picInventory.Width, picInventory.Height) And picSearch.Visible = False Then
        ' Drop on Inventory
        For c = 1 To 128
            If PointIn(AtX, AtY, picInventory.Left + InvX(c), picInventory.Top + InvY(c), 34, 34) Then
                If c < 49 Then
                    ToList = bdInvWear
                Else
                    ToList = bdInvObjects
                End If
                If InvDragItem.IsReady = True Then
                    FromList = bdInvWear
                Else
                    FromList = bdInvObjects
                End If
                TradeItem CreatureWithTurn, CreatureWithTurn, FromList, ToList, InvZ(c), c, InvDragItem
                InventoryShow bdInvItems
                Exit For
            End If
        Next c
    ElseIf AtY > picMenu.Top - 32 Then
        ' Drop to Party member
        c = Greatest(0, Least(Int((AtX - picMenu.Left) / 122), 4))
        If IsBetween(c, 0, Tome.Creatures.Count - 1) Then
            TradeItem CreatureWithTurn, MenuParty(c), bdInvObjects, bdInvParty, 0, 0, InvDragItem
        End If
    Else
        DropItem CreatureWithTurn, 0, 0, InvDragItem
        DrawMapAll
    End If
End Sub

Private Sub InventoryClose()
    ' Only release map if not in combat
    If picTomeNew.Visible = False Then
        Frozen = False
        picMap.SetFocus
    End If
    ' If Searching or a Container is open, close it
    If picSearch.Visible = True Then
        picSearch.Visible = False
    End If
    ' Shut off Inventory
    picInventory.Visible = False
End Sub

Private Sub InventoryClick(AtX As Integer, AtY As Integer, ButtonDown As Integer, Button As Integer)
    Dim c As Integer, i As Integer, rc As Long, ItemX As Item
    Dim Width As Integer, Height As Integer
    If PointIn(AtX, AtY, 482, 406, 90, 18) Then
        ' Done
        ShowButton picInventory, 482, 406, "Done", ButtonDown
        picInventory.Refresh
        If ButtonDown = False Then
            PlayClick
            InventoryClose
        End If
    ElseIf PointIn(AtX, AtY, 290, 406, 90, 18) And InvNowShow = bdInvItems And InvTooMany = True Then
        ' More
        ShowButton picInventory, 290, 406, "More", ButtonDown
        picInventory.Refresh
        If ButtonDown = False Then
            PlayClick
            For Each ItemX In CreatureWithTurn.Items
                If ItemX.InvSpot > 0 Then
                    CreatureWithTurn.RemoveItem "I" & ItemX.Index
                    ItemX.InvSpot = 0
                    CreatureWithTurn.AddItem.Copy ItemX
                End If
            Next ItemX
            InventoryShow bdInvItems
        End If
    ElseIf PointIn(AtX, AtY, 386, 406, 90, 18) Then
        ' Status/Equip
        If InvNowShow = bdInvItems Then
            ShowButton picInventory, 386, 406, "Status", ButtonDown
        Else
            ShowButton picInventory, 386, 406, "Equip", ButtonDown
        End If
        picInventory.Refresh
        If ButtonDown = False Then
            PlayClick
            If InvNowShow = bdInvItems Then
                InventoryShow bdInvStatus
            Else
                InventoryShow bdInvItems
            End If
        End If
    ElseIf PointIn(AtX, AtY, 544, 45, 18, 338) And InvNowShow = bdInvStatus Then
        ' ScrollBar Click
        If ScrollBarClick(AtX, AtY, ButtonDown, picInventory, 544, 45, 338, ScrollTop, ScrollList.Count, 17) = True Then
            InventoryShow bdInvStatus
        End If
    ElseIf ButtonDown And InvNowShow = bdInvItems Then
        For c = 1 To 128
            If PointIn(AtX, AtY, InvX(c), InvY(c), 34, 34) And InvZ(c) > -1 Then
                Set ItemX = CreatureWithTurn.Items("I" & InvZ(c))
                If ItemX.Selected = False Then
                    If Button = vbRightButton Then
                        PlayClick
                        ExamineItem ItemX
                        InventoryShow bdInvItems
                    Else
                        picInvDrag.Cls
                        LoadItemPic ItemX
                        Select Case ItemPicWidth(ItemX.Pic)
                            Case 32: Width = 34
                            Case 64: Width = 68
                        End Select
                        Select Case ItemPicHeight(ItemX.Pic)
                            Case 32: Height = 34
                            Case 64: Height = 68
                            Case 96: Height = 102
                        End Select
                        For i = 1 To 128
                            If InvZ(i) = ItemX.InvSpot Then InvZ(i) = -1
                        Next i
                        picInvDrag.Width = Width: picInvDrag.Height = Height
                        rc = BitBlt(picInvDrag.hdc, 0, 0, Width, Height, picInventory.hdc, InvX(ItemX.InvSpot), InvY(ItemX.InvSpot), SRCCOPY)
                        picInvDrag.Refresh
                        ' Ready for Drag/Drop
                        JournalX = AtX - InvX(ItemX.InvSpot): JournalY = AtY - InvY(ItemX.InvSpot)
                        Set InvDragItem = ItemX
                        InvDragPos = c
                        InvDragIndex = 0
                        InvDragMode = True
                        InvDragItem.Selected = True
                    End If
                End If
                Exit For
            End If
        Next c
    End If
End Sub

Private Function InventoryStatus(Index As Integer) As String
    If Index < 16 Then
        InventoryStatus = "Excellent"
    ElseIf Index > 20 Then
        InventoryStatus = "Wild"
    Else
        Select Case Index
            Case 16
                InventoryStatus = "Low"
            Case 17
                InventoryStatus = "Mild"
            Case 18
                InventoryStatus = "Average"
            Case 19
                InventoryStatus = "Excessive"
            Case 20
                InventoryStatus = "High"
        End Select
    End If
End Function

Private Sub InventoryFindSpot(ItemX As Item, AtSpot As Integer, MaxSlot As Integer, Width As Integer, Slot() As Integer)
    Dim c As Integer, i As Integer, Found As Integer
    ' Find an appropriate spot for an Item
    Found = False
    For i = AtSpot To MaxSlot
        If ItemX.InvSpot < 1 Then
            c = i
        Else
            c = ItemX.InvSpot
        End If
        If Slot(c) < 0 Then
            Found = True
            If ItemPicHeight(ItemX.Pic) > 32 Then
                ' Check for one spot down
                If c + Width > MaxSlot Then
                    Found = False
                ElseIf Slot(c + Width) > -1 Then
                    Found = False
                End If
            End If
            If ItemPicHeight(ItemX.Pic) > 64 Then
                ' Check for two spots down
                If c + Width * 2 > MaxSlot Then
                    Found = False
                ElseIf Slot(c + Width * 2) > -1 Then
                    Found = False
                End If
            End If
            If ItemPicWidth(ItemX.Pic) > 32 Then
                ' Check for one spot to the right
                If c + 1 > MaxSlot Or Int((c - 1) / Width) <> Int(c / Width) Then
                    Found = False
                ElseIf Slot(c + 1) > -1 Then
                    Found = False
                End If
            End If
            If Found = True Then
                ItemX.InvSpot = c
                Exit For
            End If
        End If
    Next i
    If Found = True Then
        Slot(c) = ItemX.Index   ' Mark current slot
        If ItemPicHeight(ItemX.Pic) > 32 Then Slot(c + Width) = ItemX.Index
        If ItemPicHeight(ItemX.Pic) > 64 Then Slot(c + Width * 2) = ItemX.Index
        If ItemPicWidth(ItemX.Pic) > 32 Then Slot(c + 1) = ItemX.Index
        If ItemPicHeight(ItemX.Pic) > 32 And ItemPicWidth(ItemX.Pic) > 32 Then
            Slot(c + Width + 1) = ItemX.Index
        End If
        If ItemPicHeight(ItemX.Pic) > 64 And ItemPicWidth(ItemX.Pic) > 32 Then
            Slot(c + Width * 2 + 1) = ItemX.Index
        End If
    Else
        ItemX.InvSpot = 0
    End If
End Sub

Private Function InventoryViceText(c As Integer) As String
    Select Case c
        Case 0 To 14
            InventoryViceText = "Superb"
        Case 15 To 16
            InventoryViceText = "Great"
        Case 17
            InventoryViceText = "Good"
        Case 18
            InventoryViceText = "Average"
        Case 19
            InventoryViceText = "Weak"
        Case Else
            InventoryViceText = "Uncontrolled"
    End Select
End Function

Private Sub InventoryHint(Style As Integer, AtX As Integer, AtY As Integer)
    Dim c As Integer, Found As Integer, ItemX As Item, Text As String
    Found = False
    Select Case Style
        Case 0  ' Inventory
            For c = 1 To 128
                If PointIn(AtX, AtY, InvX(c), InvY(c), 34, 34) And InvZ(c) > -1 Then
                    For Each ItemX In CreatureWithTurn.Items
                        If ItemX.Index = InvZ(c) Then
                            Found = True
                            Exit For
                        End If
                    Next ItemX
                    Exit For
                End If
            Next c
        Case 1  ' Search
            For c = 1 To 80
                If PointIn(AtX, AtY, 23 + ((c - 1) Mod 8) * 34, 45 + Int((c - 1) / 8) * 34, 34, 34) And InvZ(c) > -1 Then
                    Set ItemX = EncounterNow.Items("I" & InvZ(c))
                    Found = True
                    Exit For
                End If
            Next c
        Case 2  ' Container
            For c = 1 To 80
                If PointIn(AtX, AtY, 23 + ((c - 1) Mod 8) * 34, 45 + Int((c - 1) / 8) * 34, 34, 34) And InvC(c) > 0 Then
                    Set ItemX = InvContainer.Items("I" & InvC(c))
                    Found = True
                    Exit For
                End If
            Next c
    End Select
    If Found = True Then
        If ItemX.Selected = False Then
            Set ItemNow = ItemX
            BorderDrawButtons -1
        Else
            BorderDrawButtons 0
        End If
    Else
        BorderDrawButtons 0
    End If
    frmMain.Refresh
End Sub

Public Sub InventoryShow(ListToShow As Integer)
    Dim c As Integer, i As Integer, k As Integer, Found As Integer, rc As Long, Text As String
    Dim Width As Integer, Height As Integer, Size As Double, NoFail As Integer
    Dim NextLevel As Double, OldFrozen As Integer
    Dim ItemX As Item, TriggerX As Trigger, TriggerZ As Trigger
    Dim x As Integer, y As Integer
    Dim bmMons As BITMAPINFO, hMemMons As Long
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, TransparentRGB As Long
    ' Freeze out rest of screen
    Screen.MousePointer = 11
    Frozen = True
    ' Show header
    picInventory.Cls
    ShowText picInventory, 0, 12, 584, 14, bdFontElixirWhite, CreatureWithTurn.Name, True, False
    Select Case ListToShow
        Case bdInvItems
            picInventory.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogInventory.bmp")
            InvNowShow = bdInvItems
            ' Show Bulk and Weight
            ShowText picInventory, 16, 360, 82, 14, bdFontNoxiousWhite, "Bulk " & CreatureWithTurn.Bulk & "%", True, False
            ShowText picInventory, 186, 360, 82, 14, bdFontNoxiousWhite, "Wgt " & Int((CreatureWithTurn.Weight / Greatest(CreatureWithTurn.MaxWeight, 1)) * 100) & "%", True, False
            ' Clear current locations
            For c = 0 To 128
                InvZ(c) = -1
            Next c
            ' Show all Items
            InvTooMany = False
            For c = 0 To 1
                For Each ItemX In CreatureWithTurn.Items
                    If (c = 0 And ItemX.InvSpot > 0) Or (c = 1 And ItemX.InvSpot = 0) Then
                        LoadItemPic ItemX
                        ' Set Inventory Spot on screen
                        If ItemX.IsReady = True Then
                            Select Case ItemX.WearType
                                Case 0  ' Body
                                    InventoryFindSpot ItemX, 27, 32, 2, InvZ()
                                    If ItemX.InvSpot = 0 Then
                                        InventoryFindSpot ItemX, 25, 32, 2, InvZ()
                                    End If
                                Case 1  ' Helm
                                    InventoryFindSpot ItemX, 13, 16, 2, InvZ()
                                Case 2, 3, 9 ' Glove, Bracelet, Ring
                                    InventoryFindSpot ItemX, 17, 20, 2, InvZ()
                                    If ItemX.InvSpot = 0 Then
                                        InventoryFindSpot ItemX, 21, 24, 2, InvZ()
                                    End If
                                Case 4  ' Backpack
                                    InventoryFindSpot ItemX, 1, 6, 2, InvZ()
                                    If ItemX.InvSpot = 0 Then
                                        InventoryFindSpot ItemX, 7, 12, 2, InvZ()
                                    End If
                                Case 5  ' Shield
                                    InventoryFindSpot ItemX, 39, 44, 2, InvZ()
                                Case 6  ' Boots
                                    InventoryFindSpot ItemX, 45, 48, 2, InvZ()
                                Case 7  ' Necklace
                                    InventoryFindSpot ItemX, 25, 26, 2, InvZ()
                                Case 8  ' Belt
                                    InventoryFindSpot ItemX, 31, 32, 2, InvZ()
                                Case Else  ' InHand
                                    InventoryFindSpot ItemX, 33, 38, 2, InvZ()
                            End Select
                            ' If no spot available, unready
                            If ItemX.InvSpot = 0 Then
                                ItemX.IsReady = False
                                InventoryFindSpot ItemX, 49, 128, 8, InvZ()
                            End If
                        Else
                            InventoryFindSpot ItemX, 49, 128, 8, InvZ()
                        End If
                        ' Draw Item in Inventory (if have a spot to display)
                        If ItemX.Selected = False Then
                            If ItemX.InvSpot > 0 Then
                                Width = ItemPicWidth(ItemX.Pic)
                                Height = ItemPicHeight(ItemX.Pic)
                                rc = BitBlt(picInventory.hdc, InvX(ItemX.InvSpot), InvY(ItemX.InvSpot), Width, Height, _
                                    picItem.hdc, 64 * ItemX.Pic - 64, 96, SRCAND)
                                rc = BitBlt(picInventory.hdc, InvX(ItemX.InvSpot), InvY(ItemX.InvSpot), Width, Height, _
                                    picItem.hdc, 64 * ItemX.Pic - 64, 0, SRCPAINT)
                                If ItemX.Capacity > 0 Then
                                    ShowText picInventory, InvX(ItemX.InvSpot), InvY(ItemX.InvSpot), Width, 10, bdFontSmallWhite, "(" & ItemX.Items.Count & ")", 1, False
                                End If
                                If ItemX.Count > 1 Then
                                    ShowText picInventory, InvX(ItemX.InvSpot), InvY(ItemX.InvSpot) + Height - 10, Width, 10, bdFontSmallWhite, ItemX.Count, True, False
                                End If
                            Else
                                InvTooMany = True
                            End If
                        End If
                    End If
                Next ItemX
            Next c
            ' Show Buttons
            If InvTooMany = True Then
                ShowButton picInventory, 290, 406, "More", False
            End If
            ShowButton picInventory, 386, 406, "Status", False
            ShowButton picInventory, 482, 406, "Done", False
            picInventory.Refresh
            picInventory.Left = 0
            picInventory.Top = frmMain.ScaleHeight - 48 - picMenu.ScaleHeight - picInventory.ScaleHeight
            picInventory.Visible = True
        Case bdInvStatus
            picInventory.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogStatus.bmp")
            InvNowShow = bdInvStatus
            ' Load Clean Creature Picture
            ReadBitmapFile App.Path & "\data\graphics\creatures\" & CreatureWithTurn.PictureFile, bmMons, hMemMons, TransparentRGB
            ' Make a copy of the current palette for the picture
            bmBlack = bmMons
            ' Then change Pure Blue to Pure Black
            ChangeColor bmBlack, TransparentRGB, 0, 0, 0
            MakeMask bmMons, bmMask, TransparentRGB
            ' Paint bitmap to picture box using converted palette
            lpMem = GlobalLock(hMemMons)
            Width = bmMons.bmiHeader.biWidth
            Height = bmMons.bmiHeader.biHeight
            Size = 1
            If Width * Size > 228 Or Height * Size > 266 Then
                Size = 228 / Width
                If Height * Size > 266 Then
                    Size = 266 / Height
                End If
            End If
            x = 35 + (228 - Width * Size) / 2: y = 81 + (266 - Height * Size) / 2
            rc = SetStretchBltMode(picInventory.hdc, 3)
            rc = StretchDIBits(picInventory.hdc, x, y, _
                Width * Size, Height * Size, 0, 0, Width, Height, _
                ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCAND)
            rc = StretchDIBits(picInventory.hdc, x, y, _
                Width * Size, Height * Size, 0, 0, Width, Height, _
                ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCPAINT)
            ' Release memory
            rc = GlobalUnlock(hMemMons)
            rc = GlobalFree(hMemMons)
            ' Show Level and basic Stats
            ShowText picInventory, 45, 52, 216, 14, bdFontNoxiousBlack, "Level: " & Format(CreatureWithTurn.Level), True, False
            ShowText picInventory, 45, 82, 216, 14, bdFontNoxiousBlack, "Int " & Format(CreatureWithTurn.Will), True, False
            ShowText picInventory, 45, 102, 216, 14, bdFontNoxiousBlack, "Str " & Format(CreatureWithTurn.Strength), 0, False
            ShowText picInventory, 45, 102, 216, 14, bdFontNoxiousBlack, "Agl " & Format(CreatureWithTurn.Agility), 1, False
            If CreatureWithTurn.HPNow > 0 And CreatureWithTurn.HPMax > 0 Then
                ShowText picInventory, 45, 335, 216, 14, bdFontNoxiousBlack, "Health " & Format(CreatureWithTurn.HPNow) & " of " & Format(CreatureWithTurn.HPMax) & " (" & Int((CreatureWithTurn.HPNow / CreatureWithTurn.HPMax) * 100) & "%)", True, False
            ElseIf CreatureWithTurn.HPMax > 0 Then
                ShowText picInventory, 45, 335, 216, 14, bdFontNoxiousBlack, "Dead " & Format(CreatureWithTurn.HPNow) & " of " & Format(CreatureWithTurn.HPMax) & " (" & Int((CreatureWithTurn.HPNow / CreatureWithTurn.HPMax) * 100) & "%)", True, False
            Else
                ShowText picInventory, 45, 335, 216, 14, bdFontNoxiousBlack, "Stone Dead", True, False
            End If
            ShowText picInventory, 45, 365, 216, 14, bdFontNoxiousBlack, "Defense " & Format(CreatureWithTurn.Defense), True, False
           ' Set up Status
            Set ScrollList = New Collection
            ' Determine if there are any Effects Triggers
            Found = False
            For Each TriggerX In CreatureWithTurn.Triggers
                If (TriggerX.Styles And &H7C) > 0 And TriggerX.TriggerType <> bdOnCast Then
                    Found = True
                    Exit For
                End If
            Next TriggerX
            ' If there are Effects Triggers (that are not On-Cast Triggers), show them
            If Found = True Then
                ScrollList.Add "`Effects"
                For Each TriggerX In CreatureWithTurn.Triggers
                    If (TriggerX.Styles And &H7C) > 0 And TriggerX.TriggerType <> bdOnCast Then
                        ScrollList.Add TriggerX.Name
                    End If
                Next TriggerX
                ScrollList.Add ""
            End If
            ' Vices
            ScrollList.Add "`Vices"
            ScrollList.Add "Lunacy: " & InventoryViceText(CreatureWithTurn.Lunacy)
            ScrollList.Add "Revelery: " & InventoryViceText(CreatureWithTurn.Revelry)
            ScrollList.Add "Wrath: " & InventoryViceText(CreatureWithTurn.Wrath)
            ScrollList.Add "Pride: " & InventoryViceText(CreatureWithTurn.Pride)
            ScrollList.Add "Greed: " & InventoryViceText(CreatureWithTurn.Greed)
            ScrollList.Add "Lust: " & InventoryViceText(CreatureWithTurn.Lust)
            ' Add any additional Special Status
            Found = False
            For Each TriggerX In CreatureWithTurn.Triggers
                If TriggerX.TriggerType = bdOnStatus Then
                    Found = True
                    Exit For
                End If
            Next TriggerX
            If Found = True Then
                ScrollList.Add ""
                ScrollList.Add "`Stats"
                For Each TriggerX In CreatureWithTurn.Triggers
                    If TriggerX.TriggerType = bdOnStatus Then
                        Set CreatureNow = CreatureWithTurn
                        Set ItemNow = CreatureWithTurn.ItemInHand
                        NoFail = FireTrigger(CreatureWithTurn, TriggerX)
                        ScrollList.Add TriggerX.Name & ": " & TriggerX.VarA
                    End If
                Next TriggerX
            End If
            ' Experience Information
            ScrollList.Add ""
            ScrollList.Add "`Experience"
            ScrollList.Add "Current: " & Format(CreatureWithTurn.ExperiencePoints, "###,###,###,##0")
            c = CreatureWithTurn.Level: NextLevel = (c * Int(c / 2 + 0.5) + (c / 2) * (1 - (c Mod 2))) * 1000
            ScrollList.Add "Next Level: " & Format(NextLevel, "###,###,###,##0")
            ScrollList.Add "Skill Points: " & CreatureWithTurn.SkillPoints
            ' Resistances
            ScrollList.Add ""
            ScrollList.Add "`Resistances"
            ScrollList.Add "Sharp " & CreatureWithTurn.ResistanceTypeWithArmor(1) & "%"
            ScrollList.Add "Blunt " & CreatureWithTurn.ResistanceTypeWithArmor(2) & "%"
            ScrollList.Add "Cold " & CreatureWithTurn.ResistanceTypeWithArmor(3) & "%"
            ScrollList.Add "Heat " & CreatureWithTurn.ResistanceTypeWithArmor(4) & "%"
            ScrollList.Add "Evil " & CreatureWithTurn.ResistanceTypeWithArmor(5) & "%"
            ScrollList.Add "Good " & CreatureWithTurn.ResistanceTypeWithArmor(6) & "%"
            ScrollList.Add "Energy " & CreatureWithTurn.ResistanceTypeWithArmor(7) & "%"
            ScrollList.Add "Mind " & CreatureWithTurn.ResistanceTypeWithArmor(8) & "%"
            ' Show all Stats
            ScrollTop = Greatest(Least(ScrollTop, ScrollList.Count - 17), 1)
            For c = 0 To Least(17, ScrollList.Count - ScrollTop)
                If Left(ScrollList(ScrollTop + c), 1) = "`" Then
                    ShowText picInventory, 305, 50 + c * 18, 235, 14, bdFontNoxiousGold, Mid(ScrollList(ScrollTop + c), 2), True, False
                Else
                    ShowText picInventory, 305, 50 + c * 18, 235, 14, bdFontNoxiousWhite, ScrollList(ScrollTop + c), True, False
                End If
            Next c
            ' Show scroll bar
            ScrollBarShow picInventory, 544, 45, 338, ScrollTop, ScrollList.Count - 17, 0
            ' Show Buttons
            ShowButton picInventory, 386, 406, "Equip", False
            ShowButton picInventory, 482, 406, "Done", False
            picInventory.Refresh
            picInventory.Visible = True
    End Select
    picInventory.Refresh
    Screen.MousePointer = 0
End Sub

Private Sub MenuSkillSpend(Add As Integer)
    Dim TriggerX As Trigger, NoFail As Integer
    ' Only allow spend if there is a positive cost for the Skill
    Set TriggerX = ScrollList(CreateSkillsIndex)
    If TriggerX.Turns > 0 Then
        ' Only add if have enough points to level. Else, only subtract to previous level
        If Add = True And CreatureWithTurn.SkillPoints >= TriggerX.Turns Then
            Set CreatureNow = CreatureWithTurn
            GlobalSkillLevel = Int(TriggerX.SkillPoints / TriggerX.Turns)
            NoFail = FireTriggers(TriggerX, bdPreRaiseSkill)
            If NoFail Then
                TriggerX.SkillPoints = TriggerX.SkillPoints + TriggerX.Turns
                CreatureWithTurn.SkillPoints = CreatureWithTurn.SkillPoints - TriggerX.Turns
            End If
        ElseIf Add = False And CInt(CInt(TriggerX.SkillPoints) - CInt(TriggerX.Turns)) >= CInt(TriggerX.TempSkill) Then
            TriggerX.SkillPoints = TriggerX.SkillPoints - TriggerX.Turns
            CreatureWithTurn.SkillPoints = CreatureWithTurn.SkillPoints + TriggerX.Turns
        End If
        MenuSkillShow CreateSkillsIndex
    End If
End Sub

Private Sub MenuSkillSet()
End Sub

Private Sub DoorListen()
    Dim TriggerX As Trigger, NoFail As Integer, Found As Integer, OldFrozen As Integer
    OldFrozen = Frozen
    Frozen = True
    If HasTrigger(EncounterNow, bdOnListen) Then
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(EncounterNow, bdOnListen)
    ElseIf HasTrigger(Tome, bdOnListen) Then
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(Tome, bdOnListen)
    Else
        DialogDM CreatureWithTurn.Name & " listens, but doesn't hear anything."
    End If
    Frozen = OldFrozen
End Sub

Private Sub SearchShow()
    Dim c As Integer, rc As Long, ItemX As Item, yOffSet As Integer
    Dim x As Integer, y As Integer, Width As Integer, Height As Integer
    Screen.MousePointer = 11
    picSearch.Cls
    ' Show header
    ShowText picSearch, 0, 12, picSearch.Width, 14, bdFontElixirWhite, "On the Ground", True, False
    ' Clear current locations
    For c = 0 To 128
        InvZ(c) = -1
    Next c
    ' Show all Items (those with a spot first, without a spot second)
    InvTooMany = False
    For Each ItemX In EncounterNow.Items
        If ItemX.Selected = False Then
            LoadItemPic ItemX
            InventoryFindSpot ItemX, 1, 80, 8, InvZ()
            ' Draw Item in Inventory (if have a spot to display)
            If ItemX.InvSpot > 0 Then
                ' Configure Width and Height
                Width = ItemPicWidth(ItemX.Pic)
                Height = ItemPicHeight(ItemX.Pic)
                ' Set location on Search box
                x = 23 + ((ItemX.InvSpot - 1) Mod 8) * 34
                y = 45 + Int((ItemX.InvSpot - 1) / 8) * 34
                ' Paint the Item picture
                rc = BitBlt(picSearch.hdc, x, y, Width, Height - yOffSet, _
                    picItem.hdc, 64 * ItemX.Pic - 64, 96, SRCAND)
                rc = BitBlt(picSearch.hdc, x, y, Width, Height - yOffSet, _
                    picItem.hdc, 64 * ItemX.Pic - 64, 0, SRCPAINT)
                If ItemX.Capacity > 0 And yOffSet = 0 Then
                    ShowText picSearch, x, y, Width, 10, bdFontSmallWhite, "(" & ItemX.Items.Count & ")", 1, False
                End If
                If ItemX.Count > 1 Then
                    ShowText picSearch, x, y + Height - 10, Width, 10, bdFontSmallWhite, ItemX.Count, True, False
                End If
            Else
                InvTooMany = True
            End If
        End If
    Next ItemX
    ' Show Buttons
    If InvTooMany = True Then
        ShowButton picSearch, picSearch.ScaleWidth - 294, picSearch.ScaleHeight - 30, "More", False
    End If
    ShowButton picSearch, picSearch.ScaleWidth - 198, picSearch.ScaleHeight - 30, "Take All", False
    ShowButton picSearch, picSearch.ScaleWidth - 102, picSearch.ScaleHeight - 30, "Done", False
    picSearch.Left = 0
    picSearch.Top = frmMain.ScaleHeight - 48 - picMenu.ScaleHeight - picSearch.ScaleHeight
    ' Search gets the focus however
    picSearch.Visible = True
    picSearch.ZOrder 0
    picSearch.SetFocus
    Screen.MousePointer = 0
End Sub

Private Sub SearchClose()
    Dim c As Integer, rc As Long
    ' Close Search and fire Post-Search Triggers
    picSearch.Visible = False
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    rc = FireTriggers(EncounterNow, bdPostSearch)
    ' Redraw Map and release
    DrawMapAll
    BorderDrawButtons 0
    Frozen = False
End Sub

Private Sub SearchClick(AtX As Integer, AtY As Integer, ButtonDown As Integer, Button As Integer)
    Dim c As Integer, i As Integer, rc As Long, ItemX As Item
    Dim Width As Integer, Height As Integer
    If PointIn(AtX, AtY, picSearch.ScaleWidth - 198, picSearch.ScaleHeight - 30, 90, 18) Then
        ' Take All
        ShowButton picSearch, picSearch.ScaleWidth - 198, picSearch.ScaleHeight - 30, "Take All", ButtonDown
        picSearch.Refresh
        If ButtonDown = False Then
            PlayClick
            For Each ItemX In EncounterNow.Items
                TradeItem CreatureWithTurn, CreatureWithTurn, bdInvEncounter, bdInvObjects, 0, 0, ItemX
            Next ItemX
            SearchShow
            If EncounterNow.Items.Count < 1 Then
                SearchClose
            End If
        End If
    ElseIf PointIn(AtX, AtY, picSearch.ScaleWidth - 102, picSearch.ScaleHeight - 30, 90, 18) Then
        ' Done
        ShowButton picSearch, picSearch.ScaleWidth - 102, picSearch.ScaleHeight - 30, "Done", ButtonDown
        picSearch.Refresh
        If ButtonDown = False Then
            PlayClick
            SearchClose
        End If
    ElseIf PointIn(AtX, AtY, picSearch.ScaleWidth - 294, picSearch.ScaleHeight - 30, 90, 18) And InvTooMany = True Then
        ' More
        ShowButton picSearch, picSearch.ScaleWidth - 294, picSearch.ScaleHeight - 30, "More", ButtonDown
        picSearch.Refresh
        If ButtonDown = False Then
            PlayClick
            ' Shuffle the Items
            For Each ItemX In EncounterNow.Items
                If ItemX.InvSpot > 0 Then
                    EncounterNow.RemoveItem "I" & ItemX.Index
                    ItemX.InvSpot = 0
                    EncounterNow.AddItem.Copy ItemX
                End If
            Next ItemX
            SearchShow
        End If
    ElseIf ButtonDown Then
        ' Drag and drop some items
        For c = 1 To 80
            If PointIn(AtX, AtY, 23 + ((c - 1) Mod 8) * 34, 45 + Int((c - 1) / 8) * 34, 34, 34) And InvZ(c) > -1 Then
                Set ItemX = EncounterNow.Items("I" & InvZ(c))
                If Button = vbRightButton Then
                    PlayClick
                    ExamineItem ItemX
                Else
                    picInvDrag.Cls
                    LoadItemPic ItemX
                    Select Case ItemPicWidth(ItemX.Pic)
                        Case 32: Width = 34
                        Case 64: Width = 68
                    End Select
                    Select Case ItemPicHeight(ItemX.Pic)
                        Case 32: Height = 34
                        Case 64: Height = 68
                        Case 96: Height = 102
                    End Select
                    For i = 1 To 80
                        If InvZ(i) = ItemX.InvSpot Then InvZ(i) = -1
                    Next i
                    picInvDrag.Width = Width: picInvDrag.Height = Height
                    rc = BitBlt(picInvDrag.hdc, 0, 0, Width, Height, picSearch.hdc, 22 + ((ItemX.InvSpot - 1) Mod 8) * 34, 44 + Int((ItemX.InvSpot - 1) / 8) * 34, SRCCOPY)
                    picInvDrag.Refresh
                    ' Ready for Drag/Drop
                    JournalX = AtX - 23 - ((ItemX.InvSpot - 1) Mod 8) * 34: JournalY = AtY - 45 - Int((ItemX.InvSpot - 1) / 8) * 34
                    Set InvDragItem = ItemX
                    InvDragPos = c
                    InvDragIndex = 0
                    InvDragMode = True
                    InvDragItem.Selected = True
                End If
                Exit For
            End If
        Next c
    End If
End Sub

Private Sub Search()
    Dim Found As Integer, NoFail As Integer
    Dim CreatureX As Creature, ItemX As Item, ItemZ As Item
    For Each CreatureX In EncounterNow.Creatures
        If CreatureX.Guard = True And CreatureX.AllowedTurn = True Then
            Found = True
            Exit For
        End If
    Next CreatureX
    If Found Then
        DialogDM "You can't search while the " & CreatureX.Name & " is guarding."
        DialogHide
    Else
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(EncounterNow, bdPreSearch)
        If NoFail Then
            ' Dump Creatures Items into Encounter
            For Each CreatureX In EncounterNow.Creatures
                If CreatureX.AllowedTurn = False Then
                    For Each ItemX In CreatureX.Items
                        ItemX.IsReady = False
                        EncounterNow.AddItem.Copy ItemX
                        CreatureX.RemoveItem "I" & ItemX.Index
                    Next ItemX
                End If
            Next CreatureX
            ' Generate any random items as required
            For Each ItemX In EncounterNow.Items
                If IsBetween(ItemX.Family, 9, 13) Then
                    MakeItem ItemX
                End If
            Next ItemX
            ' Check for any Items to find
            If EncounterNow.Items.Count < 1 Then
                DialogDM CreatureWithTurn.Name & " searches, but doesn't find anything."
                DialogHide
            Else
                ScrollTop = 1
                SearchShow
                Frozen = True
            End If
        End If
    End If
End Sub

Private Sub SearchDrag(AtX As Integer, AtY As Integer)
    Dim c As Integer, x As Integer, y As Integer
    ' No matter what, shut off dragging Item
    InvDragItem.Selected = False
    InvDragMode = False
    picInvDrag.Visible = False
    ' First, check if droppping onto an open Container
    If PointIn(AtX, AtY, picSearch.Left, picSearch.Top, picSearch.Width, picSearch.Height) Then
        ' Drop on Search
        For c = 1 To 80
            x = picSearch.Left + 23 + ((c - 1) Mod 8) * 34
            y = picSearch.Top + 45 + Int((c - 1) / 8) * 34
            If PointIn(AtX, AtY, x, y, 34, 34) Then
                TradeItem CreatureWithTurn, CreatureWithTurn, bdInvEncounter, bdInvEncounter, InvZ(c), c, InvDragItem
                SearchShow
                Exit For
            End If
        Next c
    ElseIf AtY > picMenu.Top Then
        ' Drop to Party member
        c = Greatest(Least(Int((AtX - picMenu.Left) / 122), 4), 0)
        If IsBetween(c, 0, Tome.Creatures.Count - 1) Then
            TradeItem CreatureWithTurn, MenuParty(c), bdInvEncounter, bdInvObjects, 0, 0, InvDragItem
        End If
    End If
End Sub

Private Sub UseShow(ItemToUse As Item)
    Dim Found As Integer, NoFail As Integer, OldActionPoints As Integer, rc As Integer
    Dim ItemX As Item, TriggerX As Trigger, StmtX As Statement, HasTarget As Integer
    ' Save actions points. If find use, deduct (if Trigger does not do it)
    OldActionPoints = CreatureWithTurn.ActionPoints
    Found = False
    ' Fire Pre-UseInEncounter
    If HasTrigger(EncounterNow, bdPreUseInEncounter) = True Then
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = ItemToUse
        NoFail = FireTriggers(EncounterNow, bdPreUseInEncounter)
        Found = True
    End If
    ' Determine what type of item is being used and use it
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = ItemToUse
    If HasTrigger(ItemToUse, bdOnUseOnItem) = True Then
        If TargetItem(ItemTarget) = True Then
            If FireTriggers(ItemTarget, bdPreUseOnItem) = True Then
                NoFail = FireTriggers(ItemToUse, bdOnUseOnItem)
                NoFail = FireTriggers(ItemTarget, bdPostUseOnItem)
            End If
        End If
        Found = True
    ElseIf HasTrigger(ItemToUse, bdOnUseOnCreature) = True Then
        NoFail = True
        For Each TriggerX In ItemToUse.Triggers
            If TriggerX.TriggerType = bdOnUseOnCreature Then
                ' Determine if have a TargetCreature Statement
                HasTarget = False
                For Each StmtX In TriggerX.Statements
                    If StmtX.Statement = 31 Then ' TargetCreature
                        HasTarget = True
                        Exit For
                    End If
                Next StmtX
                If HasTarget = False Then
                    HasTarget = TargetCreature(CreatureTarget, 2, 0, False)
                End If
                If HasTarget = True Then
                    NoFail = FireTrigger(ItemToUse, TriggerX)
                    If NoFail = True Then
                        NoFail = FireTriggers(CreatureTarget, bdPostUseOnCreature)
                    End If
                End If
                Found = True
            End If
        Next TriggerX
        Found = True
    ElseIf HasTrigger(ItemToUse, bdOnUseInEncounter) = True Then
        NoFail = FireTriggers(ItemToUse, bdOnUseInEncounter)
        Found = True
    ElseIf ItemToUse.Family = 1 Then
        ' DoorOpen with Key
        DoorOpen Tome.MapX, Tome.MapY
        Found = True
    ElseIf ItemToUse.Count > 1 Then
        DialogDM "You split the " & ItemToUse.Name & " into two piles."
        Set ItemX = CreatureWithTurn.AddItem
        ItemX.Copy ItemToUse
        ItemToUse.Count = Int(ItemToUse.Count / 2) + (ItemToUse.Count Mod 2)
        ItemToUse.Value = Int(ItemToUse.Value / 2) + (ItemToUse.Value Mod 2)
        ItemToUse.Weight = Int(ItemToUse.Weight / 2) + (ItemToUse.Weight Mod 2)
        ItemToUse.Bulk = Int(ItemToUse.Bulk / 2) + (ItemToUse.Bulk Mod 2)
        ItemX.Count = Int(ItemX.Count / 2)
        ItemX.Value = Int(ItemX.Value / 2)
        ItemX.Weight = Int(ItemX.Weight / 2)
        ItemX.Bulk = Int(ItemX.Bulk / 2)
        ItemX.IsReady = False
        ItemX.InvSpot = 0
        Found = True
    End If
    ' Fire Post-UseInEncounter
    If HasTrigger(EncounterNow, bdPostUseInEncounter) Then
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = ItemToUse
        NoFail = FireTriggers(EncounterNow, bdPostUseInEncounter)
        Found = True
    ElseIf Found = False Then
        DialogDM "Nothing happens."
    End If
    ' If had a Use, deduct Action Points
    If Found = True And CreatureWithTurn.ActionPoints = OldActionPoints Then
        CreatureWithTurn.ActionPoints = CreatureWithTurn.ActionPoints - 5
    End If
End Sub

Private Sub SearchTraps()
    Dim NoFail As Integer, Found As Integer
    Dim TriggerX As Trigger, ItemX As Item
    Found = False
    GlobalRemoveTrapChance = CreatureWithTurn.Agility + CreatureWithTurn.Will
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(EncounterNow, bdPreSearchTraps)
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(CreatureWithTurn, bdPreSearchTraps)
    If NoFail Then
        For Each TriggerX In EncounterNow.Triggers
            If TriggerX.IsTrap Then
                If Int(Rnd * 100) < GlobalRemoveTrapChance Then
                    DialogDM "You found and removed the " & TriggerX.Name & " in this area."
                    EncounterNow.RemoveTrigger "T" & TriggerX.Index
                End If
                Found = True
            End If
        Next TriggerX
        For Each ItemX In EncounterNow.Items
            Set CreatureNow = CreatureWithTurn
            Set ItemNow = ItemX
            NoFail = FireTriggers(ItemX, bdPreSearchTraps)
            If NoFail Then
                For Each TriggerX In ItemX.Triggers
                    If TriggerX.IsTrap Then
                        If Int(Rnd * 100) < GlobalRemoveTrapChance Then
                            DialogDM "You found and removed the " & TriggerX.Name & " on the " & ItemX.Name & "."
                            ItemX.RemoveTrigger "T" & TriggerX.Index
                        End If
                        Found = True
                    End If
                Next TriggerX
                Set CreatureNow = CreatureWithTurn
                Set ItemNow = ItemX
                NoFail = FireTriggers(ItemX, bdPostSearchTraps)
            End If
        Next ItemX
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(CreatureNow, bdPostSearchTraps)
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(EncounterNow, bdPostSearchTraps)
    End If
    If Not Found Then
        DialogDM "You don't find any traps."
    End If
End Sub

Private Sub TargetCreatureClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer, rc As Long
    If PointIn(AtX, AtY, 331, 2, 18, 269) Then
        If ScrollBarClick(AtX, AtY, ButtonDown, picConvoList, 331, 2, 269, ScrollTop, ScrollList.Count, 2) = True Then
            TargetCreatureShow
        End If
    ElseIf PointIn(AtX, AtY, 12, 9, 275, 328) And ButtonDown = False Then
        ' Pick Creature in List
        c = Int((AtY - 9) / 87) + ScrollTop
        If c > 0 And c <= ScrollList.Count Then
            ScrollSelect = c
            TargetCreatureShow
            PlayClick
        End If
    End If
End Sub

Private Sub TargetCreatureShow()
    Dim Pos As Integer, c As Integer, rc As Long, i As Integer
    Dim CreatureX As Creature, TriggerX As Trigger
    Pos = 0: picConvoList.Cls: picInvDrag.Cls
    For c = ScrollTop To Least(ScrollTop + 2, ScrollList.Count)
        Set CreatureX = ScrollList(c)
        ' Show Picture
        LoadCreaturePic CreatureX
        rc = BitBlt(picConvoList.hdc, 8, 8 + 87 * Pos, 74, 84, picMisc.hdc, 0, 36, SRCCOPY)
        rc = BitBlt(picConvoList.hdc, 12, 12 + 87 * Pos, 66, 76, _
            picFaces.hdc, bdFaceMin + CreatureX.Pic * 66, 0, SRCCOPY)
        ' Show name and stats
        ShowText picConvoList, 80, 12 + 87 * Pos, 250, 14, bdFontElixirWhite, CreatureX.Name, True, False
        If CreatureX.HPNow < 1 Then
            ShowText picConvoList, 80, 28 + 87 * Pos, 250, 14, bdFontNoxiousWhite, "Lvl " & CreatureX.Level & " * Health DEAD", True, False
        Else
            ShowText picConvoList, 80, 28 + 87 * Pos, 250, 14, bdFontNoxiousWhite, "Lvl " & CreatureX.Level & " * Health " & CreatureX.HPNow & " of " & CreatureX.HPMax, True, False
        End If
        ' Show 3 skills
        i = 0
        For Each TriggerX In CreatureX.Triggers
            If TriggerX.IsSkill = True Then
                ShowText picConvoList, 80, 44 + 87 * Pos + i * 16, 250, 14, bdFontNoxiousWhite, TriggerX.Name, True, False
                i = i + 1
                If i > 2 Then
                    Exit For
                End If
            End If
        Next TriggerX
        If i = 0 Then
            ShowText picConvoList, 80, 44 + 87 * Pos, 250, 14, bdFontNoxiousWhite, "No Skills", True, False
        End If
        ' Show Select Box
        If ScrollSelect = c Then
            rc = BitBlt(picConvoList.hdc, 12, 12 + 87 * Pos, 66, 76, picFaces.hdc, bdFaceSelect + 66, 0, SRCAND)
            rc = BitBlt(picConvoList.hdc, 12, 12 + 87 * Pos, 66, 76, picFaces.hdc, bdFaceSelect, 0, SRCPAINT)
        End If
        Pos = Pos + 1
    Next c
    ScrollBarShow picConvoList, 331, 2, 269, ScrollTop, ScrollList.Count - 2, 0
End Sub

Private Sub TargetCreatureRightClick()
    ' Check for Skill or Spell
    If CreatureWithTurn.CombatAction2 > 0 Then
    Else
        
    End If
    If TargetCreatureSave(CreatureTarget) = True Then
        
    End If
End Sub

Private Function TargetCreatureSave(ByRef CreatureTargeted As Creature)
    Dim c As Integer, i As Integer, SaveThrow As Integer, Text As String
    TargetCreatureSave = False
    If GlobalSaveStyle > 0 And CreatureTargeted.Family(0) = True Then
        For c = 8 To 13
            If (GlobalSaveStyle And (2 ^ c)) > 0 Then
                Select Case c
                    Case 8  ' Lunacy
                        SaveThrow = CreatureTargeted.Lunacy
                        Text = "Lunacy"
                    Case 9  ' Revelry
                        SaveThrow = CreatureTargeted.Revelry
                        Text = "Revelry"
                    Case 10 ' Wrath
                        SaveThrow = CreatureTargeted.Wrath
                        Text = "Wrath"
                    Case 11 ' Pride
                        SaveThrow = CreatureTargeted.Pride
                        Text = "Pride"
                    Case 12 ' Greed
                        SaveThrow = CreatureTargeted.Greed
                        Text = "Greed"
                    Case 13 ' Lust
                        SaveThrow = CreatureTargeted.Lust
                        Text = "Lust"
                End Select
                If CreatureTargeted.DMControlled = False Then
                    DialogDice CreatureTargeted, "Roll verses your " & Text & " Vice.", 25, i
                    If i > SaveThrow Then
                        DialogDM CreatureTargeted.Name & " saves and is unaffected!"
                        DialogHide
                        TargetCreatureSave = True
                        Exit For
                    End If
                    DialogHide
                ElseIf Int(Rnd * 20) + 1 > SaveThrow Then
                    DialogDM CreatureTargeted.Name & " saves and is unaffected!"
                    DialogHide
                    TargetCreatureSave = True
                    Exit For
                End If
            End If
        Next c
    End If
End Function

Public Function TargetCreature(ByRef CreatureTargeted As Creature, ByVal Range As Integer, ByRef WithMotive As Integer, ByRef AllowDead As Integer) As Integer
    Dim c As Integer, SaveThrow As Integer, Text As String, Found As Integer
    Dim CreatureX As Creature, OldPointer As Integer
    ' Move 0 = Any, 1 = Party Only, 2 = Non-Party Only
    ' If this is a DM controlled Creature, then Target with a Motive
    If CreatureWithTurn.DMControlled = True Then
        Found = False
        Select Case WithMotive
            Case 0  ' Any (Tome is first choice)
                For Each CreatureX In Tome.Creatures
                    If CombatRange(CreatureWithTurn, CreatureX.Col, CreatureX.Row) <= Range And (Found = False Or Int(Rnd * 2) < 1) And (CreatureX.HPNow > 0 Or AllowDead > 0) Then
                        Set CreatureTargeted = CreatureX
                        Found = True
                    End If
                Next CreatureX
                ' If can't find one in the Party, then try the Encounter
                If Found = False Then
                    For Each CreatureX In EncounterNow.Creatures
                        If CombatRange(CreatureWithTurn, CreatureX.Col, CreatureX.Row) <= Range And (Found = False Or Int(Rnd * 2) < 1) And (CreatureX.HPNow > 0 Or AllowDead > 0) Then
                            Set CreatureTargeted = CreatureX
                            Found = True
                        End If
                    Next CreatureX
                End If
            Case 1  ' PartyOnly
                For Each CreatureX In Tome.Creatures
                    If CombatRange(CreatureWithTurn, CreatureX.Col, CreatureX.Row) <= Range And (CreatureX.HPNow > 0 Or AllowDead > 0) Then
                        Set CreatureTargeted = CreatureX
                        Found = True
                        Exit For
                    End If
                Next CreatureX
            Case 2  ' NonPartyOnly
                For Each CreatureX In EncounterNow.Creatures
                    If CombatRange(CreatureWithTurn, CreatureX.Col, CreatureX.Row) <= Range And (CreatureX.HPNow > 0 Or AllowDead > 0) Then
                        Set CreatureTargeted = CreatureX
                        Found = True
                        Exit For
                    End If
                Next CreatureX
        End Select
        ' Show who is being targeted if this is in combat
        TargetCreature = Found
        If picGrid.Visible = True And Found Then
            CombatDrawAttack CreatureWithTurn, CreatureTargeted, False
        End If
    Else
        OldPointer = Screen.MousePointer
        Screen.MousePointer = 0
        Select Case WithMotive
            Case 0  ' Any
                MenuNow = bdMenuTargetAny
            Case 1  ' PartyOnly
                MenuNow = bdMenuTargetParty
            Case 2  ' NonPartyOnly
                MenuNow = bdMenuTargetCreature
        End Select
        ' Else you can let the Player do the Targeting.
        If picGrid.Visible = True Then
            ' In combat, do normal highlight to select
            TargetCreatureRange = Range
            TargetAllowDead = (AllowDead > 0)
            ConvoAction = -1
            MessageShow "Target a Creature (Esc to Cancel)", 0
            picGrid.SetFocus
            Do Until ConvoAction > -1
                DoEvents
            Loop
            CombatDraw
            TargetCreatureRange = 0
            TargetAllowDead = 0
            If ConvoAction > 0 Then
                Set CreatureTargeted = CreatureTarget
                TargetCreature = True
                ' Show ToHit number
                CombatDrawAttack CreatureWithTurn, CreatureTargeted, False
            Else
                TargetCreature = False
            End If
            MenuNow = bdMenuDefault
        Else
            DialogSetUp bdDlgCreatureList
            DialogSetButton 1, "Done"
            DialogSetButton 2, "Cancel"
            Set ScrollList = New Collection
            If WithMotive = 0 Or WithMotive = 2 Then
                For Each CreatureX In EncounterNow.Creatures
                    If CreatureX.HPNow > 0 Or AllowDead > 0 Then
                        ScrollList.Add Item:=CreatureX
                    End If
                Next CreatureX
            End If
            If WithMotive = 0 Or WithMotive = 1 Then
                For Each CreatureX In Tome.Creatures
                    If CreatureX.HPNow > 0 Or AllowDead > 0 Then
                        ScrollList.Add Item:=CreatureX
                    End If
                Next CreatureX
            End If
            ScrollTop = 1: ScrollSelect = 1
            TargetCreatureShow
            DialogShow "DM", "Target Creature"
            DialogHide
            If ConvoAction = 1 And ScrollList.Count >= ScrollSelect Then
                Set CreatureTargeted = ScrollList(ScrollSelect)
                TargetCreature = True
            Else
                TargetCreature = False
            End If
        End If
        Screen.MousePointer = OldPointer
    End If
    ' Check for a Saving Throw (if allowed and creature is sentient)
    If TargetCreature = True And TargetCreatureSave(CreatureTargeted) = True Then
        TargetCreature = False
    End If
End Function

Private Sub TargetItemClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer, rc As Long
    If PointIn(AtX, AtY, 331, 2, 18, 269) Then
        If ScrollBarClick(AtX, AtY, ButtonDown, picConvoList, 331, 2, 269, ScrollTop, ScrollList.Count, 6) = True Then
            TargetItemShow
        End If
    ElseIf PointIn(AtX, AtY, 12, 9, 275, 328) And ButtonDown = False Then
        ' Pick Item in List
        c = Int((AtY - 9) / 37) + ScrollTop
        If c > 0 And c <= ScrollList.Count Then
            ScrollSelect = c
            TargetItemShow
            PlayClick
        End If
    End If
End Sub

Private Sub TargetItemShow()
    Dim Pos As Integer, c As Integer, rc As Long
    Dim ItemX As Item
    Pos = 0: picConvoList.Cls: picInvDrag.Cls
    For c = ScrollTop To Least(ScrollTop + 6, ScrollList.Count)
        Set ItemX = ScrollList(c)
        ' Show Picture
        LoadItemPic ItemX
        rc = BitBlt(picConvoList.hdc, 12, 9 + 37 * Pos, ItemPicWidth(ItemX.Pic) / 3, ItemPicHeight(ItemX.Pic) / 3, _
            picItem.hdc, 64 * ItemX.Pic - 32, 96 * 2, SRCAND)
        rc = BitBlt(picConvoList.hdc, 12, 9 + 37 * Pos, ItemPicWidth(ItemX.Pic) / 3, ItemPicHeight(ItemX.Pic) / 3, _
            picItem.hdc, 64 * ItemX.Pic - 64, 96 * 2, SRCPAINT)
        ' Show Description
        If ScrollSelect = c Then
            ShowText picConvoList, 53, 20 + 37 * Pos, 275, 14, bdFontNoxiousGold, ItemX.Name, False, False
        Else
            ShowText picConvoList, 53, 20 + 37 * Pos, 275, 14, bdFontNoxiousWhite, ItemX.Name, False, False
        End If
        Pos = Pos + 1
    Next c
    ScrollBarShow picConvoList, 331, 2, 269, ScrollTop, ScrollList.Count - 6, 0
End Sub

Public Function TargetItem(IntoItem As Item) As Integer
    Dim ItemX As Item, CreatureX As Creature, Found As Integer
    ' Setup with List
    DialogSetUp bdDlgItemList
    DialogSetButton 1, "Done"
    DialogSetButton 2, "Cancel"
    Set ScrollList = New Collection
    ScrollTop = 1
    For Each ItemX In CreatureNow.Items
        ScrollList.Add Item:=ItemX
    Next ItemX
    ' Check for Guarding creatures
    Found = False
    For Each CreatureX In EncounterNow.Creatures
        If CreatureX.Guard = True And CreatureX.AllowedTurn = True Then
            Found = True
            Exit For
        End If
    Next CreatureX
    If Not Found Then
        For Each ItemX In EncounterNow.Items
            ScrollList.Add Item:=ItemX
        Next ItemX
    End If
    ScrollTop = 1: ScrollSelect = 1
    TargetItemShow
    DialogShow "DM", "Pick an Item"
    DialogHide
    If ConvoAction = 1 Then
        Set IntoItem = ScrollList(ScrollSelect)
        TargetItem = True
    Else
        TargetItem = False
    End If
End Function

Public Sub MessageShow(InText As String, Index As Integer)
    Dim c As Integer, rc As Long
    If picGrid.Visible = False Or Index <> 0 Then
        BorderDrawBottom
        Select Case Index
            Case 0  ' Center
                ShowText frmMain, 0, frmMain.ScaleHeight - 14, frmMain.ScaleWidth, 14, bdFontSmallWhite, InText, True, False
            Case 1  ' Right
                ShowText frmMain, 0, frmMain.ScaleHeight - 14, frmMain.ScaleWidth, 14, bdFontSmallWhite, InText, 1, False
            Case 2  ' Left
                ShowText frmMain, 0, frmMain.ScaleHeight - 14, frmMain.ScaleWidth, 14, bdFontSmallWhite, InText, False, False
        End Select
        frmMain.Refresh
    Else
        CombatMessage InText
    End If
End Sub

Private Sub MessageClear()
    Dim c As Integer
    For c = 0 To 2
        MessageShow "", c
    Next c
End Sub

Private Sub MessageEncounterName(AtX As Integer, AtY As Integer)
    Dim mx As Integer, my As Integer, Found As Integer, rc As Long, c As Integer
    Dim EncounterX As Encounter
    If Int(AtY / 16) Mod 3 = 1 _
        Or (Int(AtY / 8) Mod 3 = 1 And Int((AtX - 24) / 48) Mod 2 = 0) Then
        mx = Map.Left + Int(AtX / 96) - Int(AtY / 48)
        my = Map.Top + Int(AtX / 96) + Int(AtY / 48)
    Else
        mx = Map.Left + Int((AtX - 48) / 96) - Int((AtY - 24) / 48)
        my = Map.Top + Int((AtX + 48) / 96) + Int((AtY - 24) / 48)
    End If
    Found = False
    If IsBetween(mx, 0, Map.Width) And IsBetween(my, 0, Map.Height) Then
        If Map.EncPointer(mx, my) > 0 Then
            Set EncounterX = Map.Encounters("E" & Map.EncPointer(mx, my))
            If EncounterX.UseHint = True And EncounterX.HaveEntered = True Then
                BorderDrawBottom
                ShowText frmMain, 0, frmMain.ScaleHeight - bdIntHeight, frmMain.ScaleWidth, 14, bdFontNoxiousWhite, EncounterX.Name, True, False
                frmMain.Refresh
            End If
        End If
    End If
End Sub

Private Function ReadyItem(ToChar As Creature, ItemToReady As Item) As Integer
    Dim c As Integer, NoFail As Integer, ItemX As Item
    ReDim WearType(11) As Integer
    ' If in combat, then this Fails if equipping anything other than a OneHand Item.
    If picGrid.Visible = True And ItemToReady.WearType < 10 Then
        If ToChar.DMControlled = False Then
            DialogDM "You can only equip weapons during combat."
        End If
        ReadyItem = False
        Exit Function
    End If
    ' Fire Triggers on ReadyItem
    Set CreatureNow = ToChar
    Set ItemNow = ItemToReady
    NoFail = FireTriggers(ToChar, bdPreReady)
    If NoFail Then
        NoFail = FireTriggers(ItemToReady, bdPreReady)
        If NoFail Then
            ' Count number of Items already worn
            For Each ItemX In ToChar.Items
                If ItemX.IsReady = True Then
                    WearType(ItemX.WearType) = WearType(ItemX.WearType) + ItemX.Count
                End If
            Next ItemX
            ' Check if will be wearing too many
            ReadyItem = True
            Select Case ItemToReady.WearType
                Case 5, 10  ' Shield, OneHand
                    If WearType(ItemToReady.WearType) > 0 Or WearType(11) > 0 Then
                        ReadyItem = False
                    End If
                Case 0, 1, 6, 7, 8 ' Body, Helm, Boots, Necklace, Belt
                    ' Can only wear one
                    If WearType(ItemToReady.WearType) > 0 Then
                        ReadyItem = False
                    End If
                Case 2, 3, 4  ' Glove, Wrist, Backpack
                    ' Can wear only two
                    If WearType(ItemToReady.WearType) > 1 Then
                        ReadyItem = False
                    End If
                Case 9 ' Rings
                    ' Can wear only eight
                    If WearType(9) > 7 Then
                        ReadyItem = False
                    End If
                Case 11 ' TwoHand
                    ' Can only wear without OneHand, Shield or TwoHand
                    If WearType(5) > 0 Or WearType(10) > 0 Or WearType(11) > 0 Then
                        ReadyItem = False
                    End If
            End Select
            ' If conflicts then try to UnReady the offending item
            If ReadyItem = False Then
                ' Loop through all ready itm
                For Each ItemX In ToChar.Items
                    If ItemX.IsReady = True And (ItemX.WearType = ItemToReady.WearType Or (ItemToReady.WearType = 11 And ItemX.WearType = 10 And WearType(5) = 0) Or (ItemToReady.WearType = 10 And ItemX.WearType = 11 And WearType(5) = 0)) Then
                        ReadyItem = UnReadyItem(ToChar, ItemX)
                        Exit For
                    End If
                Next ItemX
            End If
            ' Ready the Item
            If ReadyItem = True Then
                ItemToReady.IsReady = True
                Set CreatureNow = ToChar
                Set ItemNow = ItemToReady
                NoFail = FireTriggers(ToChar, bdPostReady)
                Set CreatureNow = ToChar
                Set ItemNow = ItemToReady
                NoFail = FireTriggers(ItemToReady, bdPostReady)
            End If
        Else
            ReadyItem = False
        End If
    Else
        ReadyItem = False
    End If
End Function

Private Function UnReadyItem(FromChar As Creature, ItemToUnReady As Item) As Integer
    Dim NoFail As Integer
    ' This fails if in Combat and UnReady anthing other than a OneHand or TwoHand Item
    If picGrid.Visible = True And ItemToUnReady.WearType < 10 Then
        DialogDM "You can only equip weapons during combat."
        UnReadyItem = False
        Exit Function
    End If
    ' Set up for Triggers
    If ItemToUnReady.IsReady Then
        Set CreatureNow = FromChar
        Set ItemNow = ItemToUnReady
        NoFail = FireTriggers(FromChar, bdPreUnReady)
        Set CreatureNow = FromChar
        Set ItemNow = ItemToUnReady
        NoFail = FireTriggers(ItemToUnReady, bdPreUnReady)
        If NoFail Then
            ItemToUnReady.IsReady = False
            ItemToUnReady.InvSpot = 0
            Set CreatureNow = FromChar
            Set ItemNow = ItemToUnReady
            NoFail = FireTriggers(FromChar, bdPostUnReady)
            Set CreatureNow = FromChar
            Set ItemNow = ItemToUnReady
            NoFail = FireTriggers(ItemToUnReady, bdPostUnReady)
            UnReadyItem = True
        Else
            UnReadyItem = False
        End If
    Else
        UnReadyItem = True
    End If
End Function

Private Function CombineWithAnything(ObjectX As Object, ItemX As Item) As Integer
    ' This combines ItemX with some Item in ObjectX (if it can find one)
    Dim ItemZ As Item, rc1 As Long, rc2 As Long, rc3 As Long, rc4 As Long
    CombineWithAnything = False
    If ItemX.CanCombine = True Then
        For Each ItemZ In ObjectX.Items
            If ItemZ.CanCombine = True And ItemX.NameText = ItemZ.NameText Then
                rc1 = CLng(ItemZ.Count) + CLng(ItemX.Count)
                rc2 = CLng(ItemZ.Value) + CLng(ItemX.Value)
                rc3 = CLng(ItemZ.Weight) + CLng(ItemX.Weight)
                rc4 = CLng(ItemZ.Bulk) + CLng(ItemX.Bulk)
                If rc1 < 32700 And rc2 < 32700 And rc3 < 32700 And rc4 < 32700 Then
                    ItemZ.Count = rc1
                    ItemZ.Value = rc2
                    ItemZ.Weight = rc3
                    ItemZ.Bulk = rc4
                    CombineWithAnything = True
                    Exit For
                End If
            End If
            If ItemZ.Capacity > 0 Then
                If CombineWithAnything(ItemZ, ItemX) = True Then
                    CombineWithAnything = True
                    Exit For
                End If
            End If
        Next ItemZ
    End If
End Function

Private Function CombineItemsTriggers(FromChar As Creature, FromItem As Item, ToItem As Item) As Integer
    Dim c As Integer, NoFail As Integer, ItemX As Item
    ' Check if have any Combine Triggers to fire
    If HasTrigger(FromItem, bdPreCombine) Or HasTrigger(ToItem, bdPreCombine) Or _
        HasTrigger(FromItem, bdOnCombine) Or HasTrigger(ToItem, bdOnCombine) Or _
        HasTrigger(FromItem, bdPostCombine) Or HasTrigger(ToItem, bdPostCombine) Then
        CombineItemsTriggers = True
        ' Create FromItem on FromCharacter
        Set ItemX = FromChar.AddItem
        ItemX.Copy FromItem
        ' Fire PreCombine Triggers
        Set CreatureNow = FromChar
        Set ItemNow = ItemX: Set ItemTarget = ToItem
        NoFail = FireTriggers(ItemX, bdPreCombine)
        Set CreatureNow = FromChar
        Set ItemNow = ToItem: Set ItemTarget = ItemX
        c = FireTriggers(ToItem, bdPreCombine)
        If NoFail And c Then
            ' Fire OnCombine Triggers
            Set CreatureNow = FromChar
            Set ItemNow = ItemX: Set ItemTarget = ToItem
            NoFail = FireTriggers(ItemX, bdOnCombine)
            Set CreatureNow = FromChar
            Set ItemNow = ToItem: Set ItemTarget = ItemX
            NoFail = FireTriggers(ToItem, bdOnCombine)
            If NoFail Then
                ' Fire PostCombine Triggers
                Set CreatureNow = FromChar
                Set ItemNow = ItemX: Set ItemTarget = ToItem
                NoFail = FireTriggers(ItemX, bdPostCombine)
                Set CreatureNow = FromChar
                Set ItemNow = ToItem: Set ItemTarget = ItemX
                NoFail = FireTriggers(ToItem, bdPostCombine)
            End If
        End If
        ' Refresh the Inventory screen
        InventoryShow bdInvItems
    End If
End Function

Private Function TradeItem(FromChar As Creature, ToChar As Creature, _
    ByVal FromList As Integer, ByVal ToList As Integer, ByVal IntoIndex As Integer, ByVal Spot As Integer, ItemToTrade As Item) As Integer
    Dim c As Integer, NoFail As Integer, ItemX As Item, ItemContainerX As Item
    ' If moving around on same list, just move the InvSpot
    If FromList = ToList And ToList <> bdInvWear And (IntoIndex < 1 Or IntoIndex = ItemToTrade.Index) Then
        ItemToTrade.InvSpot = Spot
        PlayClickDrop
        TradeItem = True
        Exit Function
    Else
        ItemToTrade.InvSpot = 0
    End If
    ' Check for Pre-Take if Search window is open
    If picSearch.Visible = True Then
        ' Items in an Encounter are *always* not equipped
        ItemToTrade.IsReady = False
        ' Fire Take Triggers
        Set CreatureTarget = ToChar
        Set CreatureNow = ToChar
        If FireTriggers(EncounterNow, bdPreTake) = False Then
            TradeItem = False
            Exit Function
        ElseIf FireTriggers(ItemToTrade, bdPreTake) = False Then
            TradeItem = False
            Exit Function
        End If
    End If
    ' If taking off, unready (if necessary)
    If FromList = bdInvWear Then
        If UnReadyItem(FromChar, ItemToTrade) = False Then
            TradeItem = False
            Exit Function
        End If
    End If
    ' If putting on, ready the Item.
    If ToList = bdInvWear Then
        TradeItem = ReadyItem(ToChar, ItemToTrade)
        PlayClickDrop
        Exit Function
    End If
    ' Check if too heavy or bulky
    If ToList = bdInvObjects Then
        ' Check weight
        If ToChar.Weight + ItemToTrade.Weight > ToChar.MaxWeight Then
            DialogDM "The " & ItemToTrade.Name & " weighs too much for " & ToChar.Name & " to carry."
            TradeItem = False
            Exit Function
        End If
        ' Check bulk
        If ToChar.Bulk + ItemToTrade.Bulk > 100 Then
            DialogDM "The " & ItemToTrade.Name & " is too bulky for " & ToChar.Name & " to carry."
            TradeItem = False
            Exit Function
        End If
    End If
    ' If moving into a container, check for capacity of target container
    If IntoIndex > 0 Then
        ' Set up the target container
        If ToList = bdInvContainer Then
            Set ItemContainerX = InvContainer.Items("I" & IntoIndex)
        ElseIf ToList = bdInvEncounter Then
            Set ItemContainerX = EncounterNow.Items("I" & IntoIndex)
        Else
            Set ItemContainerX = ToChar.Items("I" & IntoIndex)
        End If
        ' Check bulk
        If ItemContainerX.Capacity > 0 Then
            If ItemContainerX.Full + ItemToTrade.Bulk > ItemContainerX.Capacity Then
                DialogDM "The " & ItemToTrade.Name & " is too bulky to fit in the " & ItemContainerX.Name & "."
                TradeItem = False
                Exit Function
            End If
        End If
        ' Check if container is already open (as a container box)
        If ItemContainerX.Selected = True Then
            TradeItem = False
            Exit Function
        End If
    End If
    ' If pass all checks, remove the Item from where it was: Container, Encounter or Creature
    If FromList = bdInvContainer Then
        InvContainer.RemoveItem "I" & ItemToTrade.Index
    ElseIf FromList = bdInvEncounter Then
        EncounterNow.RemoveItem "I" & ItemToTrade.Index
    Else
        FromChar.RemoveItem "I" & ItemToTrade.Index
    End If
    ' Combine the Item with the target item
    If IntoIndex > 0 Then
        If ItemContainerX.Capacity > 0 Then
            If CombineWithAnything(ItemContainerX, ItemToTrade) = False Then
                ItemContainerX.AddItem.Copy ItemToTrade
            End If
            TradeItem = True
            Exit Function
        End If
        If CombineItemsTriggers(ToChar, ItemToTrade, ItemContainerX) = True Then
            TradeItem = True
            Exit Function
        End If
    End If
    ' Create the item in the new location
    If ToList = bdInvContainer Then
        If CombineWithAnything(InvContainer, ItemToTrade) = False Then
            InvContainer.AddItem.Copy ItemToTrade
        End If
    ElseIf ToList = bdInvEncounter Then
        If CombineWithAnything(EncounterNow, ItemToTrade) = False Then
            EncounterNow.AddItem.Copy ItemToTrade
        End If
    Else
        If CombineWithAnything(ToChar, ItemToTrade) = False Then
            ToChar.AddItem.Copy ItemToTrade
        End If
    End If
    PlayClickDrop
    TradeItem = True
End Function

Private Sub CursorToGrid(ByVal CursorAtX As Integer, ByVal CursorAtY As Integer, ByRef Row As Integer, ByRef Col As Integer)
    ' Returns number of char(0-4) or mons(5-14) at (x,y). Also sets x, y, Row, Col.
    Dim c As Integer, GridAdjust As Integer, GridWidth As Double
    ' Adjust where Cursor is now based on CommonScale
    CursorAtX = Int(CursorAtX / CommonScale)
    CursorAtY = Int(CursorAtY / CommonScale)
    ' Calculate Grid Row
    Row = Least(bdCombatHeight - Int((CursorAtY - bdCombatTop) / bdCombatGridHeight) - 1, bdCombatHeight)
    ' Set GridWidth and GridAdjust to X
    GridWidth = bdCombatGridWidth
    GridAdjust = bdCombatLeft + (bdCombatGridWidth / 2) * (Row Mod 2)
    ' Calculate Grid Col
    Col = Least(Greatest(Int((CursorAtX - GridAdjust) / bdCombatGridWidth), 0), bdCombatWidth)
    ' Do final adjustments to CursorAtX and CursorAtY (bound to grid)
    CursorAtY = (Int((bdCombatHeight - Row) * bdCombatGridHeight) + bdCombatTop) * CommonScale
    CursorAtX = Int(Col * GridWidth + GridAdjust) * CommonScale
End Sub

Private Sub SetMapCursor(ByVal ScreenX As Integer, ByVal ScreenY As Integer, MapLeft As Integer, MapTop As Integer, ToScreenX As Integer, ToScreenY As Integer, ByRef ToMapX As Integer, ByRef ToMapY As Integer)
    ' Converts any ScreenX, ScreenY to true blue MapX and MapY
    If Int(ScreenY / 16) Mod 3 = 1 _
        Or (Int(ScreenY / 8) Mod 3 = 1 And Int((ScreenX - 24) / 48) Mod 2 = 0) Then
        ToMapX = MapLeft + Int(ScreenX / 96) - Int(ScreenY / 48)
        ToMapY = MapTop + Int(ScreenX / 96) + Int(ScreenY / 48)
        ToScreenX = Int(ScreenX / 96) * 96
        ToScreenY = Int(ScreenY / 48) * 48
    Else
        ToMapX = MapLeft + Int((ScreenX - 48) / 96) - Int((ScreenY - 24) / 48)
        ToMapY = MapTop + Int((ScreenX + 48) / 96) + Int((ScreenY - 24) / 48)
        ToScreenX = Int((ScreenX - 48) / 96) * 96 + 48
        ToScreenY = Int((ScreenY - 24) / 48) * 48 + 24
    End If
End Sub

Public Function CombatMessage(InText As String)
    Dim c As Integer
    CreatureWithTurn.MsgQueTop = CreatureWithTurn.MsgQueTop + 1
    ' If moved beyond top, scroll off
    If CreatureWithTurn.MsgQueTop > 7 Then
        For c = 0 To 6
            CreatureWithTurn.MsgQue(c) = CreatureWithTurn.MsgQue(c + 1)
        Next c
        CreatureWithTurn.MsgQueTop = CreatureWithTurn.MsgQueTop - 1
    End If
    CreatureWithTurn.MsgQue(CreatureWithTurn.MsgQueTop) = InText
    If picGrid.Visible = True Then
        CombatDraw
    End If
End Function

Public Function CombatTarget(CreatureX As Creature, Motive As Integer) As Creature
    Dim c As Integer, i As Integer, Found As Integer
    ' Find a Target
    i = 0: Found = False
    For c = 0 To CombatTurn
        If CreatureX.Friendly <> Turns(c).Ref.Friendly And Turns(c).Ref.HPNow > 0 Then
            Select Case Motive
                Case bdMoveClosest
                    If (CombatRange(Turns(c).Ref, CreatureX.Col, CreatureX.Row) < CombatRange(Turns(i).Ref, CreatureX.Col, CreatureX.Row)) Or Found = False Then
                        i = c
                        Found = True
                    End If
                Case bdMoveFarthest
                    If (CombatRange(Turns(c).Ref, CreatureX.Col, CreatureX.Row) > CombatRange(Turns(i).Ref, CreatureX.Col, CreatureX.Row)) Or Found = False Then
                        i = c
                        Found = True
                    End If
                Case bdMoveStrongest
                    If Turns(c).Ref.HPNow > Turns(i).Ref.HPNow Or Found = False Then
                        i = c
                        Found = True
                    End If
                Case bdMoveWeakest
                    If Turns(c).Ref.HPNow < Turns(i).Ref.HPNow Or Found = False Then
                        i = c
                        Found = True
                    End If
                Case bdMoveRandom
                    Found = True
                    If i = 0 Then
                        i = c
                    ElseIf Int(Rnd * 100) < 25 Then
                        i = c
                        Exit For
                    End If
            End Select
        End If
    Next c
    ' Acquire target defaults to failed
    Target = -1
    If Found = True Then
        Set CombatTarget = Turns(i).Ref
        ' Configure Target pointer to Turns() to new CreatureTarget
        Set CreatureTarget = CombatTarget
        For c = 0 To CombatTurn
            If Turns(c).Ref.Name = CreatureTarget.Name And Turns(c).Ref.Index = CreatureTarget.Index Then
                Target = c
                Exit For
            End If
        Next c
    Else
        Set CombatTarget = CreatureX
    End If
End Function

Private Sub CombatMonster()
    Dim c As Integer, i As Integer, OldActionPoints As Integer
    Dim CreatureX As Creature, ItemX As Item, TriggerX As Trigger
    Dim Attack As Integer, Dmg As Integer, NoFail As Integer
    Dim DiceCnt As Integer, DiceType As Integer
    Dim Range As Integer
    ' Continue attacking until out of ActionPoints
    Do Until CreatureWithTurn.ActionPoints < 1
        DoEvents
        ' Find the closest live Target
        Set CreatureTarget = CombatTarget(CreatureWithTurn, bdMoveClosest)
        ' If failed to find a Target, Monster stops attacking
        If Target < 0 Then
            Exit Do
        End If
        ' Choose Monster attack by looping through Skills which are of Type On-Attack
        OldActionPoints = CreatureWithTurn.ActionPoints
        c = 0
        For Each TriggerX In CreatureWithTurn.Triggers
            If TriggerX.TriggerType = bdOnAttack Then
                c = c + 1
            End If
        Next TriggerX
        If c > 0 Then
            c = Int(Rnd * c) + 1: i = 0
            For Each TriggerX In CreatureWithTurn.Triggers
                If TriggerX.TriggerType = bdOnAttack Then
                    i = i + 1
                    If i = c Then
                        Exit For
                    End If
                End If
            Next TriggerX
            Set CreatureNow = CreatureWithTurn
            Set ItemNow = CreatureWithTurn.ItemInHand
            NoFail = FireTrigger(CreatureWithTurn, TriggerX)
        ElseIf CreatureWithTurn.IsInanimate = False Then
            ' Attack with a weapon
            CombatAttack 12, "", 0, 0
        End If
        If CreatureWithTurn.ActionPoints = OldActionPoints Then
            CreatureWithTurn.ActionPoints = CreatureWithTurn.ActionPoints - 10
        End If
        DoEvents
        ' Fire Post-Attack Triggers
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(CreatureWithTurn, bdPostAttack)
        For Each ItemX In CreatureWithTurn.Items
            If ItemX.IsReady = True Then
                Set CreatureNow = CreatureWithTurn
                Set ItemNow = ItemX
                NoFail = FireTriggers(ItemX, bdPostAttack)
            End If
        Next ItemX
    Loop
End Sub

Public Sub CombatDefend()
    CreatureWithTurn.CombatAttitude = bdCombatAttitudeDefend
    CreatureWithTurn.DefenseBonus = Int(CreatureWithTurn.ActionPoints / 5)
    CreatureWithTurn.ActionPoints = 0
    CreatureWithTurn.OpportunityAttack = True
    CombatNextTurn
End Sub

Public Function CombatAttack(AttackType As Integer, Text As String, InContext As Integer, InVar As Integer) As Integer
    Dim ItemX As Item, Found As Integer, OverSwing As Integer
    Dim c As Integer, Attack As Integer, Dmg As Integer
    Dim Distance As Integer, MaxRange As Integer, MinRange As Integer
    Dim DiceCnt As Integer, DiceType As Integer, DmgBonus As Integer
    Select Case AttackType
        Case 0, 1, 10, 63 ' AttackWith
            If Len(Text) < 1 Then
                Text = "Claw Attack"
            End If
            ' Compute (DistanceToTarget - Range - Movement)
            Distance = CombatRange(CreatureWithTurn, CreatureTarget.Col, CreatureTarget.Row)
            If Distance > 1 Then
                CombatMove bdMoveToward, bdMoveTarget
                Distance = CombatRange(CreatureWithTurn, CreatureTarget.Col, CreatureTarget.Row)
            End If
            ' Compute Overswing penalty or message
            OverSwing = 0
            If (CreatureWithTurn.ActionPoints - 10) < 0 Then
                If GlobalOverSwing = 1 Then
                    OverSwing = CreatureWithTurn.ActionPoints - 10
                Else
                    Distance = 2
                End If
            End If
            ' If in range now, attack
            If Distance < 2 Then
                CombatMessage Text
                If CombatRollAttack(0, OverSwing) = True Then
                    c = CombatRollDamage(InContext, InVar, 0, True, 0)
                Else
                    CombatMessage "Miss"
                End If
            End If
        Case 11 ' Say
            DialogSetUp bdDlgNoReply
            DialogShow CreatureWithTurn, Text
            DialogHide
        Case 12, 62 ' Weapon
            ' Ready weapon if have nothing in hand
            If CreatureWithTurn.ItemInHand.Name = "Hand" Then
                Found = False
                For Each ItemX In CreatureWithTurn.Items
                    If InStr(UCase(ItemX.Name), UCase(Text)) > 0 And Len(UCase(Text)) > 0 Then
                        If ReadyItem(CreatureWithTurn, ItemX) Then
                            Found = True
                            Exit For
                        End If
                    End If
                Next ItemX
            Else
                Found = True
            End If
            ' If can't find matching weapon, find any damaging thing and ready it
            If Found = False Then
                For Each ItemX In CreatureWithTurn.Items
                    If ItemX.Damage > 0 And ItemX.IsAmmo = False Then
                        If UnReadyItem(CreatureWithTurn, CreatureWithTurn.ItemInHand) Then
                            If ReadyItem(CreatureWithTurn, ItemX) Then
                                Found = True
                                Exit For
                            End If
                        End If
                    End If
                Next ItemX
            End If
            ' If weapon is a shoot, but there's no ammo, you're done for
            If Found = True And CreatureWithTurn.ItemInHand.IsShooter = True Then
                If CreatureWithTurn.ItemAmmo.Index = CreatureWithTurn.ItemInHand.Index And CreatureWithTurn.ItemAmmo.Name = CreatureWithTurn.ItemInHand.Name Then
                    Found = False
                End If
            End If
            ' If now have a weapon, attack!
            If Found = True Or Int(Rnd * 10) < 5 Then
                ' Compute (DistanceToTarget - Range - Movement)
                MaxRange = CreatureWithTurn.ItemMaxRange
                MinRange = CreatureWithTurn.ItemMinRange
                Distance = CombatRange(CreatureWithTurn, CreatureTarget.Col, CreatureTarget.Row)
                If Distance > MaxRange Then
                    CombatMove bdMoveToward, bdMoveTarget
                ElseIf Distance < MinRange Then
                    CombatMove bdMoveAway, bdMoveTarget
                End If
                ' If in range now, attack
                Distance = CombatRange(CreatureWithTurn, CreatureTarget.Col, CreatureTarget.Row)
                ' Compute Overswing penalty or message
                OverSwing = 0
                If (CreatureWithTurn.ActionPoints - CreatureWithTurn.ItemInHand.ActionPoints < 0) Or (CreatureWithTurn.ItemInHand.ActionPoints = 0 And CreatureWithTurn.ActionPoints < 10) Then
                    If GlobalOverSwing = 1 Then
                        If CreatureWithTurn.ItemInHand.ActionPoints = 0 Then
                            OverSwing = CreatureWithTurn.ActionPoints - 10
                        Else
                            OverSwing = CreatureWithTurn.ActionPoints - CreatureWithTurn.ItemInHand.ActionPoints
                        End If
                    Else
                        Distance = MaxRange + 1
                    End If
                End If
                ' If now in range, attack
                If Distance <= MaxRange And Distance >= MinRange Then
                    ' Remove ActionPoints and remove ability to Move
                    If CreatureWithTurn.ItemInHand.ActionPoints = 0 Then
                        CreatureWithTurn.ActionPoints = CreatureWithTurn.ActionPoints - 10
                    Else
                        CreatureWithTurn.ActionPoints = CreatureWithTurn.ActionPoints - CreatureWithTurn.ItemInHand.ActionPoints
                    End If
                    CombatDraw
                    Set ItemNow = CreatureWithTurn.ItemInHand
                    ' Begin Attack
                    CombatMessage ItemNow.NameText & " Attack"
                    PlaySFXItem CreatureWithTurn
                    If CombatRollAttack(Greatest(CreatureWithTurn.ItemAmmo.DamageType, 0), ItemNow.AttackBonus + OverSwing) = True Then
                        c = CombatRollDamage(bdContextDice, CreatureWithTurn.ItemAmmo.Damage - 1, Greatest(CreatureNow.ItemAmmo.DamageType, 0), True, ItemNow.DamageBonus + CreatureNow.ItemAmmo.DamageBonus)
                    Else
                        CombatMessage "Miss"
                    End If
                    CreatureWithTurn.UseAmmo
                    CombatDraw
                End If
            Else
                CombatMove bdMoveFlee, bdMoveRandom
            End If
    End Select
End Function

Public Function CombatRange(FromCreature As Creature, ToCol As Integer, ToRow As Integer)
    ' Compute corrected range from one creature to another in combat
    ' Even: (-1,0), (+1,0), (0,+1), (1,+1), (0,-1), (1,-1)
    ' Odd : (-1,0), (+1,0), (-1,+1), (0,+1), (-1,-1), (0,-1)
    ' To find correct, keep traversing until within 1. Count how far have moved.
    Dim Found As Integer, Row As Integer, Col As Integer
    Row = FromCreature.Row: Col = FromCreature.Col
    Found = False: CombatRange = 0
    Do
        If Abs(Row - ToRow) < 2 And Abs(Col - ToCol) < 2 Then
            If Row - ToRow = 0 Then
                Found = True
            Else
                Select Case Row Mod 2
                    Case 0  ' Even
                        If Col - ToCol > -1 Then
                            Found = True
                        End If
                    Case 1  ' Odd
                        If Col - ToCol < 1 Then
                            Found = True
                        End If
                End Select
            End If
        End If
        CombatRange = CombatRange + 1
        ' Move toward ToCreature
        If Found = False Then
            Row = Greatest(Least(Row + Sgn(ToRow - Row), bdCombatHeight), 0)
            Col = Greatest(Least(Col + Sgn(ToCol - Col), bdCombatWidth), 0)
        End If
    Loop Until Found = True
End Function

Public Function CombatRollAttack(Style As Integer, Bonus As Integer) As Integer
    ' Returns True if Hit, False if Miss
    Dim c As Integer, NoFail As Integer, ItemX As Item
    ' Set GlobalDamageStyle for Triggers
    GlobalDamageStyle = Style
    ' Draw the Attacker and Target in the menu bar
    CombatDrawAttack CreatureWithTurn, CreatureTarget, False
    ' Clear global variables
    GlobalAttackRoll = Bonus + CreatureWithTurn.AttackBonus: GlobalArmorRoll = 0: GlobalDamageRoll = 0
    For c = 1 To 5: CombatDiceType(c) = 0: CombatDiceValue(c) = 0: Next c
    Combat20Bonus = 0: CombatDmgBonus = 0
    ' Fire Pre-Attacked Triggers
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(CreatureTarget, bdPreAttacked)
    For Each ItemNow In CreatureTarget.Items
        If ItemNow.IsReady = True Then
            NoFail = FireTriggers(ItemNow, bdPreAttacked)
        End If
    Next ItemNow
    ' Fire Pre-RollAttack Triggers
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(CreatureWithTurn, bdPreRollAttack)
    For Each ItemNow In CreatureWithTurn.Items
        If ItemNow.IsReady = True Then
            NoFail = FireTriggers(ItemNow, bdPreRollAttack)
        End If
    Next ItemNow
    ' Roll to Hit
    GlobalAttackRoll = DiceRoll(1, 20, GlobalAttackRoll, True, True)
    ' Fire Post-RollAttack Triggers
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(CreatureWithTurn, bdPostRollAttack)
    For Each ItemNow In CreatureWithTurn.Items
        If ItemNow.IsReady = True Then
            NoFail = FireTriggers(ItemNow, bdPostRollAttack)
        End If
    Next ItemNow
    ' Fire Post-Attacked Triggers
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(CreatureTarget, bdPostAttacked)
    For Each ItemNow In CreatureTarget.Items
        If ItemNow.IsReady = True Then
            Set CreatureNow = CreatureWithTurn
            Set ItemNow = CreatureTarget.ItemInHand
            NoFail = FireTriggers(ItemNow, bdPostAttacked)
        End If
    Next ItemNow
    ' If roll a natural 1, chance to drop Item in hand
    If GlobalAttackRoll = 1 And CreatureWithTurn.ItemInHand.Name <> "Hand" Then
        If Int(Rnd * 20) + 1 > CreatureWithTurn.Agility Then
            DialogDM CreatureWithTurn.Name & " fumbles and drops the " & CreatureWithTurn.ItemInHand.Name & "."
            NoFail = DropItem(CreatureWithTurn, bdInvEncounter, 0, CreatureWithTurn.ItemInHand)
        End If
    End If
    ' Play hit or miss sound
    If GlobalAttackRoll < CreatureTarget.Defense Then
        PlaySound "miss" & Int(Rnd * 4) + 1, True
        CombatRollAttack = False
    Else
        CombatRollAttack = True
    End If
    Set ItemNow = CreatureWithTurn.ItemInHand
End Function

Public Function CombatRollDamage(InContext As Integer, InVar As Integer, Style As Integer, CheckArmor As Integer, Bonus As Integer) As Integer
    Dim c As Integer, DiceCnt As Integer, DiceType As Integer, NoFail As Integer
    ' Style is 0 = None, 1 = Sharp, 2 = Blunt, etc. This applies to Resistance in Creatures.
    ' If already dead, this does nothing
    If CreatureTarget.HPNow < 1 Then
        CombatRollDamage = 0
        Exit Function
    End If
    ' Add Bonus for Creature, Weapon and Strength
    GlobalDamageRoll = GlobalDamageRoll + CreatureWithTurn.DamageBonus + Bonus
    ' Add Strength ToDamage Bonus (Short Range Only)
    If CreatureWithTurn.ItemMinRange < 2 Then
        GlobalDamageRoll = GlobalDamageRoll + Fix((CreatureWithTurn.Strength - 10) / 3)
    End If
    ' Set GlobalDamageStyle for Triggers to access
    GlobalDamageStyle = Style
    ' Draw the Attacker and Target in the menu bar
    If picGrid.Visible = True Then
        CombatDrawAttack CreatureWithTurn, CreatureTarget, True
    End If
    ' If allow checking Armor Then do so
    If CheckArmor = True Then
        ' Fire Pre-RollArmorChit Triggers
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(CreatureNow, bdPreRollArmorChit)
        For Each ItemNow In CreatureNow.Items
            If ItemNow.IsReady = True Then
                NoFail = FireTriggers(ItemNow, bdPreRollArmorChit)
            End If
        Next ItemNow
        ' Roll Armor
        GlobalArmorRoll = CombatRollArmor(CreatureTarget, True, GlobalArmorRoll)
        ' Set HitLocation
        GlobalHitLocation = modBD.SetUpArmorType(CreatureTarget.BodyType(GlobalArmorRoll))
        ' Fire Post-RollArmorChit Triggers
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(CreatureWithTurn, bdPostRollArmorChit)
        For Each ItemNow In CreatureWithTurn.Items
            If ItemNow.IsReady = True Then
                NoFail = FireTriggers(ItemNow, bdPostRollArmorChit)
            End If
        Next ItemNow
    Else
        ' Roll Armor
        GlobalArmorRoll = CombatRollArmor(CreatureTarget, True, GlobalArmorRoll)
        ' Set HitLocation
        GlobalHitLocation = modBD.SetUpArmorType(CreatureTarget.BodyType(GlobalArmorRoll))
    End If
    ' Fire Pre-RollDamage Triggers
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(CreatureWithTurn, bdPreRollDamage)
    For Each ItemNow In CreatureWithTurn.Items
        If ItemNow.IsReady = True Then
            NoFail = FireTriggers(ItemNow, bdPreRollDamage)
        End If
    Next ItemNow
    ' Roll for Damage (or Set Damage if not dice)
    If InContext = bdContextDice Then
        DiceCnt = InVar Mod 5 + 1
        DiceType = Int((InVar Mod 25) / 5) * 2 + 4
        If InVar > 24 Then
            GlobalDamageRoll = GlobalDamageRoll + Int(InVar / 25)
        End If
        GlobalDamageRoll = DiceRoll(DiceCnt, DiceType, GlobalDamageRoll, False, True)
    Else
        If IsNumeric(modEvents.GetVarContext(InContext, InVar)) Then
            GlobalDamageRoll = modEvents.GetVarContext(InContext, InVar)
        Else
            GlobalDamageRoll = 0
        End If
    End If
    ' Fire Post-RollDamage Triggers
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(CreatureWithTurn, bdPostRollDamage)
    For Each ItemNow In CreatureWithTurn.Items
        If ItemNow.IsReady = True Then
            NoFail = FireTriggers(ItemNow, bdPostRollDamage)
        End If
    Next ItemNow
    ' Modify Damage based on Great Roll
    If GlobalAttackRoll >= CreatureTarget.Defense * 2 Then
        GlobalDamageRoll = GlobalDamageRoll * 2
        CombatMessage "* Great Hit - Double Damage! *"
    End If
    ' Modify Damage based on Vulnerable
    If IsBetween(Style, 1, 8) Then
        c = CreatureTarget.ResistanceTypeWithArmor(Style)
        GlobalDamageRoll = GlobalDamageRoll - Int(GlobalDamageRoll * (c / 100))
        If c < 0 Then
            If IsBetween(c, -100, -1) Then
                CombatMessage "* Weakness - Double Damage! *"
            ElseIf IsBetween(c, -200, -101) Then
                CombatMessage "* Weakness - Triple Damage! *"
            Else
                CombatMessage "* Weakness - Crippling Damage! *"
            End If
        ElseIf c > 0 Then
            CombatMessage "* " & modBD.SetUpResistanceType(Style) & " Resistance *"
        ElseIf c >= 100 Then
            GlobalDamageRoll = 0
            CombatMessage "* " & modBD.SetUpResistanceType(Style) & " Immune - No Damage! *"
        End If
    End If
    ' Normal Resistance
    If CheckArmor = True And GlobalDamageRoll > 0 Then
        c = CreatureTarget.ResistanceWithArmor(GlobalArmorRoll)
        If c > 0 Then
            CombatMessage "Armor Absorbs " & Int(GlobalDamageRoll * (c / 100))
            GlobalDamageRoll = GlobalDamageRoll - Int(GlobalDamageRoll * (c / 100))
        End If
    End If
    ' Never go less than 0
    If GlobalDamageRoll < 1 Then
        GlobalDamageRoll = 0
    End If
    ' If display mode, show location hit
    If CheckArmor = True And picGrid.Visible = True Then
        CombatMessage GlobalHitLocation & " hit for " & GlobalDamageRoll & " damage"
    Else
        CombatMessage "Hit for " & GlobalDamageRoll & " damage"
    End If
    ' Damage or Not?
    If GlobalDamageRoll > 0 Then
        If CreatureTarget.HitWAV = "" Then
            PlaySound "hit", True
        Else
            PlaySound CreatureTarget.HitWAV, True
            If CreatureTarget.HitWAVOneTime = True Then
                CreatureTarget.HitWAV = ""
                CreatureTarget.HitWAVOneTime = False
            End If
        End If
        ' Apply Damage
        CombatApplyDamage CreatureTarget, GlobalDamageRoll
    Else
        PlaySound "armor", True
    End If
    CombatRollDamage = GlobalDamageRoll
End Function

Public Sub CombatDraw(Optional ShowMsg As Variant)
    Dim c As Integer, i As Integer, n As Integer, Found As Integer
    Dim rc As Long, Height As Integer, Width As Integer, OffX As Integer, OffY As Integer
    Dim x As Integer, y As Integer, HasRunes As Integer, RuneX As Integer
    Dim GridWidth As Double, hOldPen As Long, hNewPen As Long, hOldBrush As Long, hNewBrush As Long
    Dim CreatureX As Creature
    Dim Distance As Integer, MaxRange As Integer
    ' Sort all pictures in order
    CombatPaintSort
    ' Draw background wallpaper
    rc = BitBlt(picGrid.hdc, 0, 0, picGrid.Width, picGrid.Height, picWallPaper.hdc, 0, 0, SRCCOPY)
    ' Draw Action Point globes at Top (500 Pixels is the total width of 20 ActionPoints)
    x = (picGrid.Width - 500) / 2
    For c = 0 To 19
        rc = BitBlt(picGrid.hdc, x + c * 25, 8, 25, 25, picMisc.hdc, 50, 121, SRCAND)
        If c < CreatureWithTurn.ActionPoints Then
            rc = BitBlt(picGrid.hdc, x + c * 25, 8, 25, 25, picMisc.hdc, 0, 121, SRCPAINT)
        Else
            rc = BitBlt(picGrid.hdc, x + c * 25, 8, 25, 25, picMisc.hdc, 25, 121, SRCPAINT)
        End If
    Next c
    ' Draw path to Target
    If Target > -1 Then
        Distance = CombatRange(CreatureWithTurn, Turns(Target).Ref.Col, Turns(Target).Ref.Row)
        MaxRange = Greatest(CreatureWithTurn.ItemMaxRange, TargetCreatureRange)
    Else
        Distance = 1: MaxRange = 0
    End If
    If CreatureWithTurn.DMControlled = False And MenuNow <> bdMenuTargetCreature _
        And MenuNow <> bdMenuTargetAny And MenuNow <> bdMenuTargetParty And Distance > MaxRange Then
        For c = CombatStepTop To Greatest(CombatStepTop - CreatureWithTurn.MovementRange, 0) Step -1
            GridToCursor x, y, CombatStepRow(c), CombatStepCol(c), GridWidth
            OffX = ((bdCombatGridWidth * CommonScale) - bdCombatGridWidth) / 2
            OffY = ((bdCombatGridHeight * CommonScale) - bdCombatGridHeight) / 2
            rc = BitBlt(picGrid.hdc, x + OffX, y - bdCombatGridHeight + OffY, bdCombatGridWidth, bdCombatGridHeight, picSteps.hdc, 0, bdCombatGridHeight, SRCAND)
            rc = BitBlt(picGrid.hdc, x + OffX, y - bdCombatGridHeight + OffY, bdCombatGridWidth, bdCombatGridHeight, picSteps.hdc, 0, 0, SRCPAINT)
        Next c
    End If
    ' Determine color of rectangle based on distance from CreatureWithTurn
    For c = 0 To CombatTurn
        ' Convert where CreatureWithTurn row and col to x and y coordinate
        GridToCursor x, y, Turns(Paint(c)).Ref.Row, Turns(Paint(c)).Ref.Col, GridWidth
        If Turns(Paint(c)).Ref.HPNow > 0 Then
            n = Turns(Paint(c)).Ref.Pic
        Else
            n = 0   ' Default for bones
            Turns(Paint(c)).Ref.Facing = 1
        End If
        ' Determine size of picture to draw
        Height = Int(picCPic(n).Height / 4)
        Width = Int(picCPic(n).Width / 2)
        ' Center the picture in the square
        y = Int(y - Height)
        x = x - (Width - GridWidth) / 2
        ' Paint Yellow around TurnNow, Red outline around Target, others are Black
        If Paint(c) = TurnNow Then
            ' Yellow
            rc = BitBlt(picGrid.hdc, x, y, Width, Height, _
                picCPic(n).hdc, Turns(Paint(c)).Ref.Facing * Width, Height, SRCAND)
            rc = BitBlt(picGrid.hdc, x, y, Width, Height, _
                picCPic(n).hdc, Turns(Paint(c)).Ref.Facing * Width, Height * 2, SRCPAINT)
        ElseIf Paint(c) = Target Then
            If IsBetween(CombatRange(CreatureWithTurn, CreatureTarget.Col, CreatureTarget.Row), CreatureWithTurn.ItemMinRange, CreatureWithTurn.ItemMaxRange) Then
                ' Red
                rc = BitBlt(picGrid.hdc, x, y, Width, Height, _
                    picCPic(n).hdc, Turns(Paint(c)).Ref.Facing * Width, Height, SRCAND)
                rc = BitBlt(picGrid.hdc, x, y, Width, Height, _
                    picCPic(n).hdc, Turns(Paint(c)).Ref.Facing * Width, Height * 3, SRCPAINT)
            Else
                ' Normal
                rc = BitBlt(picGrid.hdc, x, y, Width, Height, _
                    picCPic(n).hdc, Turns(Paint(c)).Ref.Facing * Width, Height, SRCAND)
                rc = BitBlt(picGrid.hdc, x, y, Width, Height, _
                    picCPic(n).hdc, Turns(Paint(c)).Ref.Facing * Width, 0, SRCPAINT)
            End If
        Else
            ' Normal
            rc = BitBlt(picGrid.hdc, x, y, Width, Height, _
                picCPic(n).hdc, Turns(Paint(c)).Ref.Facing * Width, Height, SRCAND)
            rc = BitBlt(picGrid.hdc, x, y, Width, Height, _
                picCPic(n).hdc, Turns(Paint(c)).Ref.Facing * Width, 0, SRCPAINT)
        End If
        ' Draw MsgQue
        If (Paint(c) = Target And IsMissing(ShowMsg) = False) Or (Paint(c) = TurnNow And (Target = -1 Or IsMissing(ShowMsg) = True)) Then
            GridToCursor x, y, Turns(Paint(c)).Ref.Row, Turns(Paint(c)).Ref.Col, GridWidth
            y = Greatest(y - Int(picCPic(Turns(Paint(c)).Ref.Pic).Height / 3) - Turns(Paint(c)).Ref.MsgQueTop * 10, 32)
            Found = 0
            If x + 256 > picGrid.ScaleWidth Then
                x = picGrid.ScaleWidth - 264
                Found = 1
            End If
            For i = 0 To Turns(Paint(c)).Ref.MsgQueTop
                y = y + ShowText(picGrid, x, y, 256, 90, bdFontSmallWhite, Turns(Paint(c)).Ref.MsgQue(i), Found, True)
            Next i
        End If
    Next c
    ' Set focus to the combat screen
    picGrid.SetFocus
    picGrid.Refresh
End Sub

Private Sub GridToCursor(ByRef CursorAtX As Integer, ByRef CursorAtY As Integer, ByVal Row As Integer, ByVal Col As Integer, ByRef GridWidth As Double)
    Dim c As Integer, GridAdjust As Integer
    ' Set GridWidth and GridAdjust to X
    GridWidth = bdCombatGridWidth
    GridAdjust = bdCombatLeft + bdCombatGridHeight * (Row Mod 2)
    ' Do final adjustments to CursorAtX and CursorAtY (bound to grid)
    CursorAtY = (Int((bdCombatHeight - Row) * bdCombatGridHeight) + bdCombatTop) * CommonScale
    CursorAtX = (Int(Col * GridWidth + GridAdjust)) * CommonScale
End Sub

Private Sub CombatWallpaper()
    Dim FileName As String
    Dim c As Integer, PictureFile As String, Found As Integer
    Dim bmBlack As BITMAPINFO, hMem As Long, rc As Integer, TransparentRGB As Long
    Dim lpMem As Long
    ' Default to a forest wall paper
    PictureFile = "forest1.bmp"
    ' Set PictureFile based on EncounterNow
    If Len(EncounterNow.Wallpaper) > 0 Then
        PictureFile = EncounterNow.Wallpaper
    Else
        ' Set PictureFile based on Tiles: Bottom, Middle and Top
        Found = False
        c = Map.MiddleTile(Tome.MapX, Tome.MapY)
        If c > 0 Then
            If Map.Tiles("L" & c).TileSet > 0 Then
                PictureFile = Map.TileSets(Map.Tiles("L" & c).TileSet).PictureFile
                Found = Len(PictureFile) > 0
            End If
        End If
        c = Map.TopTile(Tome.MapX, Tome.MapY)
        If c > 0 And Not Found Then
            If Map.Tiles("L" & c).TileSet > 0 Then
                PictureFile = Map.TileSets(Map.Tiles("L" & c).TileSet).PictureFile
                Found = Len(PictureFile) > 0
            End If
        End If
        c = Map.BottomTile(Tome.MapX, Tome.MapY)
        If c > 0 And Not Found Then
            If Map.Tiles("L" & c).TileSet > 0 Then
                PictureFile = Map.TileSets(Map.Tiles("L" & c).TileSet).PictureFile
                Found = Len(PictureFile) > 0
            End If
        End If
        If Not Found Then
            If Map.TileSets.Count > 0 Then
                PictureFile = Map.TileSets(Int(Map.TileSets.Count * Rnd) + 1).PictureFile
            End If
        End If
    End If
    ' Load Bitmap
    FileName = Dir(Tome.FullPath & "\" & PictureFile)
    If FileName = "" Then
        FileName = App.Path & "\data\graphics\wallpapers\" & PictureFile
    Else
        FileName = Tome.FullPath & "\" & PictureFile
    End If
    ReadBitmapFile FileName, bmBlack, hMem, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMem)
    picWallPaper.Width = picGrid.Width
    picWallPaper.Height = picGrid.Height
    ' Draw Wallpaper
    rc = SetStretchBltMode(picWallPaper.hdc, 3)
    rc = StretchDIBits(picWallPaper.hdc, 0, 0, picWallPaper.Width, picWallPaper.Height, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    ' Release memory
    rc = GlobalUnlock(hMem)
    rc = GlobalFree(hMem)
End Sub

Public Sub CombatMove(InDirection As Integer, Motive As Integer)
    Dim c As Integer, Found As Integer, NoFail As Integer
    Dim ItemX As Item, rc As Integer, Steps As Integer
    Dim i As Integer, j As Integer, PlayedSound As Integer
    Dim RowTo As Integer, ColTo As Integer
    Dim MoveRow As Integer, MoveCol As Integer
    Dim InvalidMove As Integer, InDirectionCol As Integer, InDirectionRow As Integer
    Dim MaxTries As Integer
    Dim MoveCnt As Integer, Near As Integer
    Dim CreatureX As Creature
    Dim CreatureWithTurnHold As Creature
    Dim CreatureTargetHold As Creature
    Dim ItemNowHold As Item
    Dim CreatureNowHold As Creature
    ' Locate Target to move toward
    i = -1
    Select Case Motive
        Case bdMoveTarget, bdMoveRandom
            ' If Target set, use that Target
            If Motive = bdMoveTarget And Target > -1 Then
                i = Target
            Else    ' Move Random
                For c = 0 To CombatTurn
                    If Turns(c).Ref.Friendly <> CreatureWithTurn.Friendly And (i = -1 Or Int(Rnd * 100) < 50) Then
                        i = c
                    End If
                Next c
            End If
        Case bdMoveClick
            ' Don't need to choose a Target
        Case bdMoveFlee
            ' Nothing to do here
        Case Else
            For c = 0 To CombatTurn
                If Turns(c).Ref.Friendly <> CreatureWithTurn.Friendly Then
                    i = 0
                    Select Case Motive
                        Case bdMoveClosest
                            If (Turns(c).Ref.Col - CreatureWithTurn.Col) ^ 2 + (Turns(c).Ref.Row - CreatureWithTurn.Row) ^ 2 < _
                                (Turns(i).Ref.Col - CreatureWithTurn.Col) ^ 2 + (Turns(i).Ref.Row - CreatureWithTurn.Row) ^ 2 Then
                                i = c
                            End If
                        Case bdMoveFarthest
                            If (Turns(c).Ref.Col - CreatureWithTurn.Col) ^ 2 + (Turns(c).Ref.Row - CreatureWithTurn.Row) ^ 2 > _
                                (Turns(i).Ref.Col - CreatureWithTurn.Col) ^ 2 + (Turns(i).Ref.Row - CreatureWithTurn.Row) ^ 2 Then
                                i = c
                            End If
                        Case bdMoveStrongest
                            If Turns(c).Ref.HPNow + Turns(c).Ref.ActionPoints > Turns(i).Ref.HPNow + Turns(i).Ref.ActionPoints Then
                                i = c
                            End If
                        Case bdMoveWeakest
                            If Turns(c).Ref.HPNow + Turns(c).Ref.ActionPoints < Turns(i).Ref.HPNow + Turns(i).Ref.ActionPoints Then
                                i = c
                            End If
                    End Select
                End If
            Next c
    End Select
    ' When we get here, a Target has been chosen
    If i > -1 Then
        Set CreatureTarget = Turns(i).Ref
    End If
    ' Fire Pre-CombatMove Triggers
    NoFail = True
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    rc = FireTriggers(EncounterNow, bdPreCombatMove)
    If rc = False Then
        NoFail = False
    End If
    For Each ItemNow In CreatureWithTurn.Items
        If ItemNow.IsReady = True Then
            Set CreatureNow = CreatureWithTurn
            rc = FireTriggers(ItemNow, bdPreCombatMove)
            If rc = False Then
                NoFail = False
            End If
        End If
    Next ItemNow
    ' If NoFail on all Triggers, then you can Move
    If NoFail = True Then
        ' Move the Creature
        If InDirection = bdMoveClick Then
            ' Move to cursor click
            CursorToGrid ClickX, ClickY, RowTo, ColTo
            Near = 1
        ElseIf InDirection = bdMoveToward Then
            ColTo = CreatureTarget.Col: RowTo = CreatureTarget.Row
            Near = 2
        ElseIf InDirection = bdMoveFlee Then
            If CreatureWithTurn.Col < 5 Then
                ColTo = 0
            Else
                ColTo = bdCombatWidth
            End If
            If CreatureWithTurn.Row < 3 Then
                RowTo = 0
            Else
                RowTo = bdCombatHeight
            End If
        Else    ' bdMoveAway
            ColTo = 5 - CreatureTarget.Col: RowTo = 3 - CreatureTarget.Row
            Near = 1
        End If
        ' Play Move Sound
        If CreatureWithTurn.MoveWAV <> "" Then
            PlaySound CreatureWithTurn.MoveWAV, False
            If CreatureWithTurn.MoveWAVOneTime = True Then
                CreatureWithTurn.MoveWAV = ""
                CreatureWithTurn.MoveWAVOneTime = False
            End If
        End If
        ' Find path to Target
        CombatFindPath CreatureWithTurn, ColTo, RowTo
        ' Play step sound and then move toward target
        PlaySound "step" & Int(Rnd * 4) + 1, False
        i = 0: Steps = 0
        For c = CombatStepTop To 0 Step -1
            ' Fire Pre-CombatStep Triggers
            NoFail = True
            Set CreatureNow = CreatureWithTurn
            Set ItemNow = CreatureWithTurn.ItemInHand
            rc = FireTriggers(CreatureNow, bdPreCombatStep)
            Set CreatureNow = CreatureWithTurn
            Set ItemNow = CreatureWithTurn.ItemInHand
            rc = FireTriggers(EncounterNow, bdPreCombatStep)
            If rc = False Then
                NoFail = False
            End If
            For Each ItemNow In CreatureWithTurn.Items
                If ItemNow.IsReady = True Then
                    Set CreatureNow = CreatureWithTurn
                    rc = FireTriggers(ItemNow, bdPreCombatStep)
                    If rc = False Then
                        NoFail = False
                    End If
                End If
            Next ItemNow
            ' If no Trigger failure, move the Creature
            If NoFail = True And CreatureWithTurn.ActionPoints > 0 Then
                CreatureWithTurn.Row = CombatStepRow(c): CreatureWithTurn.Col = CombatStepCol(c)
                If CombatStepCol(CombatStepTop) < CreatureWithTurn.Col Then
                    CreatureWithTurn.Facing = 1
                Else
                    CreatureWithTurn.Facing = 0
                End If
                i = i + 1
                ' Refresh the screen and pause a brief moment
                CombatDraw
                GameDelay 10
                ' Gains Opportunity Attack (if attack attitude is set)
                For j = 0 To CombatTurn
                    If Turns(j).Ref.AllowedTurn = True And Turns(j).Ref.Friendly <> CreatureWithTurn.Friendly Then
                        If CombatRange(CreatureWithTurn, Turns(j).Ref.Col, Turns(j).Ref.Row) < 2 And Turns(j).Ref.OpportunityAttack = True Then
                            ' Opportunity Attack
                            CombatMessage CreatureTarget.Name & " Defends"
                            Set CreatureTargetHold = CreatureTarget
                            Set CreatureTarget = CreatureWithTurn
                            Set CreatureWithTurnHold = CreatureWithTurn
                            Set CreatureWithTurn = Turns(j).Ref
                            Turns(j).Ref.OpportunityAttack = False
                            CombatAttack 62, CreatureWithTurn.ItemInHand.Name, 0, 0
                            If CreatureTarget.HPNow < 1 Then
                                Exit Sub
                            End If
                            Set CreatureTarget = CreatureTargetHold
                            Set CreatureWithTurn = CreatureWithTurnHold
                        End If
                    End If
                Next j
                ' Fire Post-CombatStep Triggers
                NoFail = True
                Set CreatureNow = CreatureWithTurn
                Set ItemNow = CreatureWithTurn.ItemInHand
                rc = FireTriggers(CreatureNow, bdPostCombatStep)
                Set CreatureNow = CreatureWithTurn
                Set ItemNow = CreatureWithTurn.ItemInHand
                rc = FireTriggers(EncounterNow, bdPostCombatStep)
                If rc = False Then
                    NoFail = False
                End If
                For Each ItemNow In CreatureWithTurn.Items
                    If ItemNow.IsReady = True Then
                        Set CreatureNow = CreatureWithTurn
                        rc = FireTriggers(ItemNow, bdPostCombatStep)
                        If rc = False Then
                            NoFail = False
                        End If
                    End If
                Next ItemNow
                ' Take away ActionPoints for moving and end move if out of points
                Steps = Steps + 1
                If CreatureWithTurn.ActionPoints - CreatureWithTurn.MovementCost * Steps < 1 Then
                    Exit For
                End If
            End If
        Next c
        ' Spend Action Points
        CreatureWithTurn.ActionPoints = CreatureWithTurn.ActionPoints - CreatureWithTurn.MovementCost * Steps
        ' Fire Post-CombatMove
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(EncounterNow, bdPostCombatMove)
        Set CreatureNow = CreatureWithTurn
        For Each ItemNow In CreatureWithTurn.Items
            If ItemNow.IsReady = True Then
                Set CreatureNow = CreatureWithTurn
                NoFail = FireTriggers(ItemNow, bdPostCombatMove)
            End If
        Next ItemNow
    End If
End Sub

Public Sub GameDelay(AtSpeed As Single)
    ' Waits an amount of time.
    Dim SlowDown As Single
    SlowDown = Timer + ((21 - GlobalGameSpeed) / 3) / AtSpeed
    Do While Timer < SlowDown
    Loop
End Sub

Private Sub GameSpeed(AddTo As Integer)
    GlobalGameSpeed = LoopNumber(1, 20, GlobalGameSpeed, AddTo)
    MessageShow "Game Speed now set at " & 21 - GlobalGameSpeed, 0
End Sub

Private Sub CombatWait()
    Dim c As Integer, GridX As Grid
    GridX = Turns(TurnNow)
    For c = 0 To CombatTurn - 1
        If c >= TurnNow Then
            Turns(c) = Turns(c + 1)
        End If
    Next c
    Turns(CombatTurn) = GridX
    CreatureWithTurn.CombatAttitude = bdCombatAttitudeWait
    CombatNextTurn
End Sub

Public Sub CombatNextTurn()
    Dim c As Integer, n As Integer, rc As Long, PlayerTurn As Integer, NoFail As Integer
    Dim x As Integer, y As Integer, CreatureX As Creature, Found As Integer
    PlayerTurn = False
    Do
        Frozen = True
        If CreatureWithTurn.CombatAttitude <> bdCombatAttitudeWait Then
            ' Fire Post-Turn Trigger on CreatureWithTurn
            Set CreatureNow = CreatureWithTurn
            Set ItemNow = CreatureWithTurn.ItemInHand
            NoFail = FireTriggers(CreatureWithTurn, bdPostTurn)
            For Each ItemNow In CreatureWithTurn.Items
                If ItemNow.IsReady = True Then
                    Set CreatureNow = CreatureWithTurn
                    NoFail = FireTriggers(ItemNow, bdPostTurn)
                End If
            Next ItemNow
            ' Go to the next turn
            c = -1
            Do
                TurnNow = LoopNumber(0, CombatTurn, TurnNow, 1)
                If TurnNow = 0 Then
                    Screen.MousePointer = 0
                    TurnCycle
                    CombatArrays
                    Screen.MousePointer = 11
                End If
                c = c + 1
            Loop Until (Turns(TurnNow).Ref.HPNow > 0 And Turns(TurnNow).Ref.IsInanimate = False) Or CombatTurn < 0 Or c > CombatTurn
        Else
            CreatureWithTurn.CombatAttitude = bdCombatAttitudeWait2
        End If
        picGrid.Refresh
        ' Check if everyone is dead
        If c > CombatTurn Then
            CombatEnd False
            Exit Sub
        End If
        GameDelay 5
        DoEvents
        ' Set up for next turn
        Set CreatureWithTurn = Turns(TurnNow).Ref
        Target = -1: LastTarget = -1: CreatureWithTurn.MsgQueTop = -1
        CombatDrawAttack CreatureWithTurn, CreatureWithTurn, False
        GlobalAttackRoll = 0: GlobalArmorRoll = 0: GlobalDamageRoll = 0: GlobalHitLocation = ""
        For c = 0 To 5: CombatDiceType(c) = 0: CombatDiceValue(c) = 0: Next c
        Combat20Bonus = 0: CombatDmgBonus = 0
        CombatRectangle
        ' Play the Next Turn tone
        CombatDraw
        If GlobalWAVState = 1 Then
            If CreatureWithTurn.DMControlled = False Then
                rc = sndPlaySound(App.Path & "\data\stock\next.wav", &H1)
            Else
                rc = sndPlaySound(App.Path & "\data\stock\next2.wav", &H1)
            End If
        End If
        DoEvents
        ' Fire Pre-Turn Trigger on CreatureWithTurn
        If CreatureWithTurn.CombatAttitude <> bdCombatAttitudeWait2 Then
            ' Clear all their stats
            TurnCycleCreatureClear CreatureWithTurn
            Set CreatureNow = CreatureWithTurn
            Set ItemNow = CreatureWithTurn.ItemInHand
            NoFail = FireTriggers(CreatureNow, bdPreTurn)
            For Each ItemNow In CreatureNow.Items
                If ItemNow.IsReady = True Then
                    Set CreatureNow = CreatureWithTurn
                    NoFail = FireTriggers(ItemNow, bdPreTurn)
                End If
            Next ItemNow
        Else
            CreatureWithTurn.CombatAttitude = 0
        End If
        CombatDraw
        ' Check if no non-DMControlled Creatures are left
        For c = 0 To CombatTurn
            If Turns(c).Ref.DMControlled = False Then
                Exit For
            End If
        Next c
        If c > CombatTurn Then
            CombatEnd False
            Exit Do
        End If
        ' Check to see if Frozen or Resting
        If CreatureWithTurn.AllowedTurn = False Then
            If CreatureWithTurn.Frozen = True Then
                CombatMessage CreatureWithTurn.Name & " can't move!"
                GameDelay 2
            End If
            If CreatureWithTurn.Unconscious = True Then
                CombatMessage CreatureWithTurn.Name & " is unconscious!"
                GameDelay 2
            End If
            If CreatureWithTurn.Afraid = True Then
                CombatMessage CreatureWithTurn.Name & " is afraid!"
                GameDelay 2
                CombatMove bdMoveFlee, bdMoveFlee
            End If
        Else
            ' If no Unfriendly left alive, end combat (you won or lost)
            If CombatAllDead = True Then
                Found = True
                For Each CreatureX In EncounterNow.Creatures
                    If CreatureX.HPNow > 0 Then
                        Found = False
                        Exit For
                    End If
                Next CreatureX
                CombatEnd Found
                Exit Do
            Else
                ' Play the turn
                If CreatureWithTurn.DMControlled = True Then
                    Screen.MousePointer = 11
                    SorceryInvokeNext CreatureWithTurn
                    frmMain.Refresh
                    CombatMonster
                Else
                    Frozen = False
                    SorceryInvokeNext CreatureWithTurn
                    frmMain.Refresh
                    PlayerTurn = True
                    picMap.SetFocus
                End If
            End If
        End If
        Screen.MousePointer = 0
    Loop Until PlayerTurn = True
End Sub

Private Sub CombatPaintSort()
    Dim c As Integer, i As Integer, k As Integer
    ' Sort CreatureWithTurn to place in stack
    For c = 0 To CombatTurn
        For i = c + 1 To CombatTurn
            If Turns(Paint(c)).Ref.Row < Turns(Paint(i)).Ref.Row - (Turns(Paint(i)).Ref.HPNow < 1) Then
                k = Paint(c)
                Paint(c) = Paint(i)
                Paint(i) = k
            End If
        Next i
    Next c
End Sub

Private Sub CombatRectangle()
    Dim c As Integer, n As Integer, rc As Long
    Dim GridWidth As Double
    Dim Height As Integer, Width As Integer, x As Integer, y As Integer
    Dim Found As Integer, Distance1 As Integer, Distance2 As Integer, MaxRange As Integer
    Dim Movement As Integer
    ' Exit this if CreatureWithTurn is DM Controlled
    If CreatureWithTurn.DMControlled = True Then
        Exit Sub
    End If
    ' Find Path
    CursorToGrid CombatMouseX, CombatMouseY, y, x
    CombatFindPath CreatureWithTurn, x, y
    ' Determine if cursor on Target
    Found = False
    For c = CombatTurn To 0 Step -1
        If Turns(Paint(c)).Ref.HPNow > 0 Or TargetAllowDead = True Then
            ' Get coordinates
            GridToCursor x, y, Turns(Paint(c)).Ref.Row, Turns(Paint(c)).Ref.Col, GridWidth
            ' Get exact dimensions for picture
            n = Turns(Paint(c)).Ref.Pic
            Height = Int(picCPic(n).Height / 4)
            Width = Int(picCPic(n).Width / 2)
            ' Center the picture in the square
            y = Int(y - Height)
            x = x - (Width - GridWidth) / 2
            ' Determine if cursor in picture
            If PointIn(CombatMouseX, CombatMouseY, x, y, Width, Height) Then
                If GetPixel(picCPic(n).hdc, CombatMouseX - x + Turns(Paint(c)).Ref.Facing * Width, CombatMouseY - y + Height) = 0 Then
                    Set CreatureTarget = Turns(Paint(c)).Ref
                    ' Determine if valid to target this creature
                    Found = False
                    Select Case MenuNow
                        Case bdMenuTargetCreature
                            If CreatureWithTurn.Friendly <> CreatureTarget.Friendly Then
                                Found = True
                            End If
                        Case bdMenuTargetAny
                            Found = True
                        Case bdMenuTargetParty
                            If CreatureWithTurn.Friendly = CreatureTarget.Friendly Then
                                Found = True
                            End If
                        Case Else
                            Found = True
                    End Select
                    If Found = True Then
                        Target = Paint(c)
                        If Target <> LastTarget Then
                            PlayClickPass
                            LastTarget = Paint(c)
                            CombatDrawAttack CreatureWithTurn, CreatureTarget, False
                            CombatFindPath CreatureWithTurn, CreatureTarget.Col, CreatureTarget.Row
                            CombatDraw 1
                        End If
                    Else
                        Target = -1
                    End If
                    Exit Sub
                End If
            End If
        End If
    Next c
    If LastTarget <> -1 Then
        CombatDrawAttack CreatureWithTurn, CreatureWithTurn, False
    End If
    Target = -1: LastTarget = -1
    CombatDraw
End Sub

Public Sub CombatArrays()
    Dim c As Integer, i As Integer, Found As Integer, GridNow(bdCombatWidth, bdCombatHeight) As Integer
    Dim HereX(bdCombatWidth * bdCombatHeight) As Integer, HereY(bdCombatWidth * bdCombatHeight) As Integer, Top As Integer
    Dim CreatureX As Creature, GridX As Grid
    ' Clear combat pointers
    TurnNow = 0: Target = -1: CombatTurn = -1
    ' Que all the spaces looking for at least one starting space
    Found = False
    For c = 0 To bdCombatHeight: For i = 0 To bdCombatWidth
        GridNow(i, c) = EncounterNow.CombatGrid(i, c)
        If GridNow(i, c) > 1 Then
            Found = True
        End If
    Next i: Next c
    ' If no starting spaces, create some
    If Found = False Then
        Select Case Int(Rnd * 3)
            Case 0  ' Mons Right, Chars Left
                For c = 0 To bdCombatHeight: For i = 0 To bdCombatWidth
                    If i < 5 Then
                        GridNow(i, c) = 2
                    ElseIf i > 5 Then
                        GridNow(i, c) = 3
                    End If
                Next i: Next c
            Case 1  ' Monst Top, Chars Bottom
                For c = 0 To bdCombatHeight: For i = 0 To bdCombatWidth
                    If c < 3 Then
                        GridNow(i, c) = 2
                    ElseIf i > 3 Then
                        GridNow(i, c) = 3
                    End If
                Next i: Next c
            Case 2  ' Chars Top, Mons Bottom
                For c = 0 To bdCombatHeight: For i = 0 To bdCombatWidth
                    If c < 3 Then
                        GridNow(i, c) = 3
                    ElseIf i > 3 Then
                        GridNow(i, c) = 2
                    End If
                Next i: Next c
        End Select
    End If
    ' Find spot for all party members
    For Each CreatureX In Tome.Creatures
        ' If not afraid or not on the edge of the combat area
        If (CreatureX.Afraid = False Or IsBetween(CreatureX.Col, 1, bdCombatWidth - 1)) And (CreatureX.IsInanimate = False Or CreatureX.HPNow > 0) Then
            If CreatureX.Initiative = 0 Then
                ' Find a spot for it
                Top = 0
                For c = 0 To bdCombatHeight: For i = 0 To bdCombatWidth
                    If GridNow(i, c) = 2 Then   ' Party starting spot
                        HereX(Top) = i: HereY(Top) = c
                        Top = Top + 1
                        Found = True
                    End If
                Next i: Next c
                ' Find random spot
                If Top = 0 Then
                    ' Secondary look is to open spots
                    For c = 0 To bdCombatHeight: For i = 0 To bdCombatWidth
                        If GridNow(i, c) = 0 Then   ' Open starting spot
                            HereX(Top) = i: HereY(Top) = c
                            Top = Top + 1
                        End If
                    Next i: Next c
                End If
                If Top > 0 Then
                    CreatureX.Col = HereX(Int(Rnd * Top))
                    CreatureX.Row = HereY(Int(Rnd * Top))
                    ' Set initiative
                    CreatureX.Initiative = Int(Rnd * 6) + 1
                End If
            End If
            If CreatureX.Initiative > 0 And CombatTurn < 48 Then
                ' Add to combat que
                CombatTurn = Least(CombatTurn + 1, 48)
                CreatureX.Friendly = True
                Set Turns(CombatTurn).Ref = CreatureX
                Paint(CombatTurn) = CombatTurn
                ' Mark grid space occupied
                GridNow(CreatureX.Col, CreatureX.Row) = True
            End If
        End If
    Next CreatureX
    ' Find spot for all Monsters
    For Each CreatureX In EncounterNow.Creatures
        ' If not afraid or not on the edge of the combat area
        If (CreatureX.Afraid = False Or IsBetween(CreatureX.Col, 1, bdCombatWidth - 1)) And (CreatureX.IsInanimate = False Or CreatureX.HPNow > 0) Then
            If CreatureX.Initiative = 0 Then
                ' Find a spot for it
                Top = 0
                For c = 0 To bdCombatHeight: For i = 0 To bdCombatWidth
                    If GridNow(i, c) = 3 Then   ' Monster starting spot
                        HereX(Top) = i: HereY(Top) = c
                        Top = Top + 1
                        Found = True
                    End If
                Next i: Next c
                ' Find random spot
                If Top = 0 Then
                    ' Secondary look is to open spots
                    For c = 0 To bdCombatHeight: For i = 0 To bdCombatWidth
                        If GridNow(i, c) = 0 Then   ' Open starting spot
                            HereX(Top) = i: HereY(Top) = c
                            Top = Top + 1
                        End If
                    Next i: Next c
                End If
                If Top > 0 Then
                    CreatureX.Col = HereX(Int(Rnd * Top))
                    CreatureX.Row = HereY(Int(Rnd * Top))
                    ' Set initiative
                    CreatureX.Initiative = Int(Rnd * 6) + 1
                End If
            End If
            If CreatureX.Initiative > 0 And CombatTurn < 48 Then
                ' Add to combat que
                CombatTurn = Least(CombatTurn + 1, 48)
                CreatureX.Friendly = False
                Set Turns(CombatTurn).Ref = CreatureX
                Paint(CombatTurn) = CombatTurn
                ' Mark grid space occupied
                GridNow(CreatureX.Col, CreatureX.Row) = True
            End If
        ElseIf CreatureX.Afraid = True Then
            EncounterNow.RemoveCreature "X" & CreatureX.Index
        End If
    Next CreatureX
    ' Sort by Initiative
    For c = 0 To CombatTurn
        For i = c + 1 To CombatTurn
            If Turns(c).Ref.Initiative < Turns(i).Ref.Initiative Then
                GridX = Turns(c)
                Turns(c) = Turns(i)
                Turns(i) = GridX
            End If
        Next i
    Next c
End Sub

Public Sub DialogDM(Text As String)
    Dim OldPointer As Integer, rc As Long
    OldPointer = Screen.MousePointer
    Screen.MousePointer = 0
    DialogSetUp bdDlgNoReply
    DialogSetButton 1, "Done"
    DialogShow "DM", Text
    DialogHide
    Screen.MousePointer = OldPointer
End Sub

Private Sub PlayMusicCombat()
    Dim FileName As String, c As Integer, Pick As Integer
    If GlobalMusicState = 1 Then
        ' Count available MP3 files
        c = 0
        FileName = Dir(App.Path & "\data\music\combat\*.mp3")
        Do Until FileName = ""
            c = c + 1
            FileName = Dir
        Loop
        FileName = Dir(App.Path & "\data\music\combat\*.mid")
        Do Until FileName = ""
            c = c + 1
            FileName = Dir
        Loop
        ' If have at least 1 then
        If c > 0 Then
            ' Find that file
            Pick = Int(Rnd * (c + 1))
            c = 0
            FileName = Dir(App.Path & "\data\music\combat\*.mp3")
            Do Until FileName = "" Or c = Pick
                c = c + 1
                FileName = Dir
            Loop
            If c <> Pick Then
                c = c + 1
                FileName = Dir(App.Path & "\data\music\combat\*.mid")
                Do Until FileName = "" Or c = Pick
                    c = c + 1
                    FileName = Dir
                Loop
            End If
            If FileName <> "" Then
                modDT.PlayMusic FileName
                GlobalMusicName = FileName
            End If
        End If
    End If
End Sub

Private Sub PlayMusicAdventure()
    Dim FileName As String, c As Integer, Pick As Integer
    If GlobalMusicState = 1 Then
        ' Count available files
        c = 0
        FileName = Dir(App.Path & "\data\music\adventure\*.mp3")
        Do Until FileName = ""
            c = c + 1
            FileName = Dir
        Loop
        FileName = Dir(App.Path & "\data\music\adventure\*.mid")
        Do Until FileName = ""
            c = c + 1
            FileName = Dir
        Loop
        ' If have at least 1 then
        If c > 0 Then
            ' Find that file
            Pick = Int(Rnd * (c + 1))
            c = 0
            FileName = Dir(App.Path & "\data\music\adventure\*.mp3")
            Do Until FileName = "" Or c = Pick
                c = c + 1
                FileName = Dir
            Loop
            If c <> Pick Then
                c = c + 1
                FileName = Dir(App.Path & "\data\music\adventure\*.mid")
                Do Until FileName = "" Or c = Pick
                    c = c + 1
                    FileName = Dir
                Loop
            End If
            If FileName <> "" Then
                modDT.PlayMusic FileName
                GlobalMusicName = FileName
            End If
        End If
    End If
End Sub

Private Sub PlayMusicState()
    Dim rc As Long
    GlobalMusicState = 1 - GlobalMusicState
    Select Case GlobalMusicState
        Case 0
            MessageShow "Music is now OFF", 0
            MediaPlayerMusic.Stop
'            rc = mciSendString("close songnow", 0&, 0, 0)
        Case 1
            MessageShow "Music is now ON", 0
            If picGrid.Visible = True Then
                PlayMusicCombat
            Else
                PlayMusicAdventure
            End If
    End Select
End Sub

Private Sub PlaySoundState()
    Dim rc As Long
    GlobalWAVState = 1 - GlobalWAVState
    Select Case GlobalWAVState
        Case 0
            MessageShow "Sound Effects are now OFF", 0
        Case 1
            MessageShow "Sound Effects are now ON", 0
    End Select
End Sub

Public Sub CombatStart()
    Dim c As Integer, i As Integer, LastMons As Integer, Found As Integer
    Dim NoFail As Integer
    Dim CreatureX As Creature
    ' Close down current menu, Convo and Talk (if any) and stop Party
    picConvo.Visible = False
    picTalk.Visible = False
    tmrMoveParty.Enabled = False
    ' Check to see if Combat is allowed in this Encounter: at least one Creature must be
    ' alive and the Encounter must allow combat.
    Found = False
    For Each CreatureX In EncounterNow.Creatures
        If CreatureX.HPNow > 0 Then
            Found = True
            Exit For
        End If
    Next CreatureX
    If EncounterNow.CanFight = False Or Found = False Then
        DialogDM "There's no reason to fight here."
        DialogHide
        Exit Sub
    End If
    ' Load Wallpaper for Combat
    Screen.MousePointer = 11
    CombatWallpaper
    picToHit.Left = (frmMain.ScaleWidth - picToHit.ScaleWidth) / 2
    ' Play combat music
    PlayMusicCombat
    ' Clear Initiative for all Creatures
    For Each CreatureX In Tome.Creatures
        CreatureX.Initiative = 0
    Next CreatureX
    For Each CreatureX In EncounterNow.Creatures
        CreatureX.Initiative = 0
    Next CreatureX
    ' Set up Combat Arrays with Creatures
    CombatTurn = -1
    CombatArrays
    ' If nobody is alive then cancel out
    If CombatTurn < 0 Then
        DialogDM "There's nobody alive to fight."
        Exit Sub
    End If
    ' Fire up Pre-Combat Trigger (if any)
    NoFail = FireTriggers(Tome, bdPreCombat)
    NoFail = FireTriggers(EncounterNow, bdPreCombat)
    ' Show menu, ToHit slab, Grid and Menu orbs
    picMenu.Visible = False
    picToHit.Visible = True
    picGrid.Visible = True
    picGrid.ZOrder 0
    ' Blank out CreatureWithTurn while starting combat
    Set CreatureWithTurn = New Creature
    ' No turns or Message at combat start
    TurnNow = -1
    CombatDraw
    BorderDrawButtons 0
    CombatNextTurn
    frmMain.Refresh
    Screen.MousePointer = 0
End Sub

Public Function CombatRollArmor(ByRef Defender As Creature, ByVal RollIt As Integer, ByVal SetValue) As Integer
    ' This rolls armor to hit: flat display, roll and effect. It
    ' returns the index of the ArmorChit hit.
    ' NOTE: Armor Roll ranges from 0 to 7
    Dim c As Integer, rc As Integer, i As Integer, n As Integer, k As Integer
    ' If in combat, show rolling armor. Else, just set it
    If picGrid.Visible = True Then
        ' Show all Armor Chits on Defender: Covered 0, 1-2, 3-4, 5-6 or 7-8
        ' If 0-25 = Wooden, 26-74 = Silver, >75 = Golden.
        n = 0: k = 0
        For c = 0 To 7
            If Defender.ResistanceWithArmor(c) > 0 Then
                n = n + 1
                k = k + Defender.ResistanceWithArmor(c)
            End If
        Next c
        If n > 0 Then
            If (k / n) < 1 Then
                k = -1   ' None
            ElseIf (k / n) < 26 Then
                k = 0   ' Wooden
            ElseIf (k / n) < 76 Then
                k = 1   ' Silver
            Else
                k = 2   ' Gold
            End If
        End If
        n = Int(n / 2 + 0.5)
        ' Display (c = Number of Shields-1, k = Type of Shield)
        If k > -1 Then
            For c = 0 To n - 1
                rc = BitBlt(picToHit.hdc, 268 + c * 36, 2, 32, 32, picMisc.hdc, 96, 197, SRCAND)
                rc = BitBlt(picToHit.hdc, 268 + c * 36, 2, 32, 32, picMisc.hdc, k * 32, 197, SRCPAINT)
            Next c
        End If
        If RollIt Then
            n = Int(Rnd * 5) + 5
            For i = 0 To n
                If i = n And SetValue > 0 Then
                    c = Least(Greatest(SetValue - 1, 0), 7)
                Else
                    c = Int(Rnd * 8)
                End If
            Next i
        End If
        CombatRollArmor = c
    ElseIf SetValue > 0 Then
        CombatRollArmor = Least(Greatest(SetValue - 1, 0), 7)
    Else
        CombatRollArmor = Int(Rnd * 8)
    End If
End Function

Private Sub DiceDraw(DicePos As Integer, DiceType As Integer, DiceValue As Integer, InCombat As Integer)
    Dim rc As Long, x As Integer, y As Integer, c As Integer
    c = DiceValue - 1
    If DiceValue > 0 Then
        Select Case DiceType
            Case 20
                x = (c Mod 8) * 40: y = Int(c / 8) * 40
            Case 12
                If DiceValue < 7 Then
                    x = 40 * 2 + c * 40: y = 7 * 40
                Else
                    x = (c - 6) * 40: y = 8 * 40
                End If
            Case 10
                If c < 8 Then
                    x = c * 40: y = 6 * 40
                Else
                    x = (c - 8) * 40: y = 7 * 40
                End If
            Case 8
                x = c * 40: y = 120
            Case 6
                x = c * 40: y = 200
            Case 4
               x = 120 + c * 40: y = 160
        End Select
    Else
        Select Case DiceType
            Case 20
                x = 40 * 4 + Abs(c + 2) * 40: y = 2 * 40
            Case 12
                x = 40 * 6 + Abs(c + 2) * 40: y = 8 * 40
            Case 10
                x = Abs(c + 2) * 39: y = 4 * 40
            Case 8
                x = Abs(c + 2) * 39: y = 4 * 40
            Case 6
                x = 40 * 6 + Abs(c + 2) * 40: y = 5 * 40
            Case 4
                x = 40 * 4: y = 4 * 40
        End Select
    End If

    If InCombat = True Then
        If DicePos = 0 Then
            rc = BitBlt(picToHit.hdc, 132, 40, 40, 40, picDice.hdc, x + picDice.ScaleWidth / 2, y, SRCAND)
            rc = BitBlt(picToHit.hdc, 132, 40, 40, 40, picDice.hdc, x, y, SRCPAINT)
        Else
            rc = BitBlt(picToHit.hdc, 134 + DicePos * 46, 40, 40, 40, picDice.hdc, x + picDice.ScaleWidth / 2, y, SRCAND)
            rc = BitBlt(picToHit.hdc, 134 + DicePos * 46, 40, 40, 40, picDice.hdc, x, y, SRCPAINT)
        End If
    Else
        rc = BitBlt(picConvo.hdc, 60 + DicePos * 46, picConvo.Height - 52, 40, 40, picDice.hdc, x + picDice.ScaleWidth / 2, y, SRCAND)
        rc = BitBlt(picConvo.hdc, 60 + DicePos * 46, picConvo.Height - 52, 40, 40, picDice.hdc, x, y, SRCPAINT)
    End If
End Sub

Public Function DiceRoll(DiceCnt As Integer, DiceToRoll As Integer, Bonus As Integer, Attack As Integer, InCombat As Integer) As Integer
    Dim c As Integer, n As Integer, x As Integer, y As Integer
    Dim MaxTimes As Integer, RollNow As Integer, FinalRoll As Integer, TotalDice As Integer
    ' Check for invalid dice and make valid
    DiceCnt = Greatest(Least(DiceCnt, 5), 1)
    If DiceToRoll <> 4 And DiceToRoll <> 6 And DiceToRoll <> 8 And DiceToRoll <> 10 And DiceToRoll <> 12 And DiceToRoll <> 20 Then
        DiceToRoll = 4
    End If
    ' Set up number of times to roll
    If DiceCnt = 1 And Attack = True And InCombat = True Then
        c = CombatRollArmor(CreatureTarget, False, 0)
    End If
    MaxTimes = Int(Rnd * 3) + 3
    ' Clear out previous rolls if not in combat (in combat, we want to retain our rolls for display)
    If InCombat = False Then
        For n = 0 To 5
            CombatDiceType(n) = 0
        Next n
    End If
    ' Bounce until get to final roll
    TotalDice = 0
    Do Until TotalDice > 0
        Sleep 10
        For c = 1 To DiceCnt
            ' Draw either a rolling die or a numbered die
            If Int(Rnd * 100) < 50 Or MaxTimes < 1 Or GlobalDiceRolling = 0 Then
                FinalRoll = Int(Rnd * DiceToRoll)
                RollNow = FinalRoll + 1
            Else
                ' Roll a spinning die
                Select Case DiceToRoll
                    Case 20
                        RollNow = -Int(Rnd * 4)
                    Case 12
                        RollNow = -Int(Rnd * 2)
                    Case 10
                        RollNow = -Int(Rnd * 3)
                    Case 8
                        RollNow = -Int(Rnd * 3)
                    Case 6
                        RollNow = -Int(Rnd * 2)
                    Case 4
                        RollNow = 0
                End Select
            End If
            If DiceCnt = 1 And Attack = True And InCombat = True Then
                CombatDiceType(0) = DiceToRoll: CombatDiceValue(0) = RollNow
            Else
                CombatDiceType(c) = DiceToRoll: CombatDiceValue(c) = RollNow
            End If
            If InCombat = True Then
                CombatDrawAttack CreatureWithTurn, CreatureTarget, True
            End If
            ' Store away the final rolls
            If MaxTimes > 0 And GlobalDiceRolling = 1 Then
                If c = DiceCnt Then
                    MaxTimes = MaxTimes - 1
                End If
            Else
                TotalDice = TotalDice + FinalRoll + 1
            End If
        Next c
    Loop
    ' Draw dice in DialogDice
    If InCombat = False Then
        For n = 0 To 5
            If CombatDiceType(n) <> 0 Then
                DiceDraw n, CombatDiceType(n), CombatDiceValue(n), False
            End If
        Next n
        picConvo.Refresh
    Else
        CombatDrawAttack CreatureWithTurn, CreatureTarget, True
    End If
    ' Play roll sound
    If GlobalDiceRolling = 1 Then
        If DiceCnt > 1 Then
            PlaySound "manydice", (InCombat = True)
        Else
            PlaySound "diceroll", (InCombat = True)
        End If
    End If
    ' Add Bonus if necessary
    If Bonus <> 0 And InCombat = True Then
        If Attack = True Then
            ' Attack Bonus
            If Bonus < 0 Then
                ShowText picToHit, 132, 40, 40, 10, bdFontSmallWhite, Format(Bonus), 1, False
            Else
                ShowText picToHit, 132, 40, 40, 10, bdFontSmallWhite, "+" & Format(Bonus), 1, False
            End If
        Else
            ' Damage Bonus
            If Bonus < 0 Then
                ShowText picToHit, 136 + DiceCnt * 46, 40, 40, 10, bdFontSmallWhite, Format(Bonus), 1, False
            Else
                ShowText picToHit, 136 + DiceCnt * 46, 40, 40, 10, bdFontSmallWhite, "+" & Format(Bonus), 1, False
            End If
        End If
        picToHit.Refresh
    End If
    ' Set the global dice attributes
    GlobalDieTypeRoll = DiceToRoll
    GlobalDieCountRoll = DiceCnt
    If DiceToRoll = 20 Then
        Combat20 = TotalDice
        Combat20Bonus = Bonus
    End If
    ' Return number rolled
    DiceRoll = TotalDice + Bonus
End Function

Public Sub AwardExperienceToParty(ExpPts As Long)
    Dim c As Integer
    Dim CreatureX As Creature
    ' Find how many Creatures are still alive in the Party
    c = 0
    For Each CreatureX In Tome.Creatures
        If CreatureX.HPNow > 0 Then
            c = c + 1
        End If
    Next CreatureX
    ' If there are live, the divide up the Experience Points
    If c > 0 Then
        ExpPts = Fix(ExpPts / c)
        Screen.MousePointer = 0
        DialogDM "Each Party member receives " & ExpPts & " Experience Points!"
        For Each CreatureX In Tome.Creatures
            AwardExperienceToCreature CreatureX, ExpPts
        Next CreatureX
    End If
End Sub

Public Sub AwardExperienceToCreature(CreatureX As Creature, ExpPts As Long)
    Dim NextLevel As Long, c As Integer, AwardSkill As Integer, AwardHP As Integer
    ' You can only award experience to live creatues
    If CreatureX.HPNow > 0 Then
        NextLevel = CreatureX.ExperiencePoints + ExpPts
        CreatureX.ExperiencePoints = NextLevel
        c = CreatureX.Level: AwardSkill = 0: AwardHP = 0
        ' Keep raising until correct level for ExperiencePoints
        Do
            If NextLevel > (c * Int(c / 2 + 0.5) + (c / 2) * (1 - (c Mod 2))) * 1000 - 1 Then
                c = c + 1
                AwardSkill = AwardSkill + 10
                AwardHP = AwardHP + 10
            Else
                Exit Do
            End If
        Loop
        If c > CreatureX.Level Then
            CreatureX.Level = c
            c = CreatureX.SkillPoints + AwardSkill
            CreatureX.SkillPoints = c
            c = CreatureX.HPNow + AwardHP
            CreatureX.HPNow = c
            c = CreatureX.HPMax + AwardHP
            CreatureX.HPMax = c
            Screen.MousePointer = 0
            PlaySound "NewLevel", False
            DialogDM CreatureX.Name & " is now Level " & CreatureX.Level & " and receives " & AwardSkill & " Skill Points!"
        End If
    End If
End Sub

Public Sub CombatEnd(GetExperience As Integer)
    Dim TotalLevels As Integer, NoFail As Integer, ExpPts As Long, AvgMonsLevel As Integer
    Dim c As Integer, OldLevel As Integer, OldSkill As Integer, CreatureX As Creature
    ' Apply Experience (if didn't flee)
    ConvoAction = -1
    If GetExperience = True And EncounterNow.Creatures.Count > 0 Then
        ' Fire Post-Combat Triggers
        NoFail = FireTriggers(Tome, bdPostCombat)
        NoFail = FireTriggers(EncounterNow, bdPostCombat)
        ' Total up Experience Points and wipe Creatures
        ExpPts = 0
        For Each CreatureX In EncounterNow.Creatures
            If CreatureX.HPNow < 1 Then
                ExpPts = ExpPts + CreatureX.ExperiencePoints
                CreatureX.ExperiencePoints = 0
            End If
        Next CreatureX
        ' Award Experience Points
        If ExpPts > 0 Then
            AwardExperienceToParty ExpPts
        Else
            DialogDM "You receive NO Experience Points for winning this combat."
            DialogHide
        End If
        ' If there are things to find, offer a search
        If EncounterNow.Items.Count > 0 Then
            DialogSetUp bdDlgNoReply
            DialogSetButton 1, "Search"
            If EncounterNow.Items.Count = 1 Then
                DialogShow "DM", "You notice " & AOrAn(EncounterNow.Items(1).Name) & EncounterNow.Items(1).Name & " in the area."
            Else
                DialogShow "DM", "You notice several items in the area."
            End If
            DialogHide
        End If
    End If
    Frozen = False
    picToHit.Visible = False
    picMenu.Visible = True
    picGrid.Visible = False
    ' Hide any stray DialogBrief and clear buffer
    picDialogBrief.Visible = False
    tmrDialogBrief.Enabled = False
    Set DialogBriefSet = New Collection
    ' Refresh the screen
    frmMain.Refresh
    MediaPlayerMusic.Stop
    ' Clear all Creatures casting
    For Each CreatureX In Tome.Creatures
        For c = 0 To 5
            CreatureX.Runes(c) = 0
        Next c
        CreatureX.RuneTop = 0
        CreatureX.RuneQueLimit = 0
    Next CreatureX
    For Each CreatureX In EncounterNow.Creatures
        For c = 0 To 5
            CreatureX.Runes(c) = 0
        Next c
        CreatureX.RuneTop = 0
        CreatureX.RuneQueLimit = 0
    Next CreatureX
    ' Refresh screen
    TurnCycle
    MenuDrawParty
    BorderDrawButtons 0
    DrawMapAll
    c = GameDeath
    If Not c And EncounterNow.Items.Count > 0 And GetExperience = True Then
        MenuNow = bdMenuSearch
        DoAction bdMenuActionDefault
    End If
    PlayMusicAdventure
End Sub

Private Function GameDeath() As Integer
    Dim CreatureX As Creature
    ' Test if all Party is dead
    GameDeath = True
    For Each CreatureX In Tome.Creatures
        If CreatureX.HPNow > 0 And CreatureX.DMControlled = False Then
            GameDeath = False
            Exit For
        End If
    Next CreatureX
    ' If all dead then end game
    If GameDeath Then
        PlaySound "partydead", False
        DialogSetUp bdDlgNoReply
        DialogSetButton 1, "Ok"
        DialogShow "DM", "Your Party has died."
        DialogHide
        GameEnd False
    End If
End Function

Private Sub DialogDemo()
    Dim PosY As Integer, rc As Long, LastY As Integer
    ' Show the Close Credits
    DialogSetUp bdDlgCredits
    ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, "Thanks for Trying RuneSword 2", True, False
    LastY = 42
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "Order the full version at Shrapnel Games now!", True, True)
    LastY = LastY + PosY + 10
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontElixirWhite, "The Full Version Includes", True, True)
    LastY = LastY + PosY + 10
    PosY = ShowText(picConvo, 32, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "* Continue With Your Saved Games!", False, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 32, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "* Continue With Your Characters!", False, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 32, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "* Unlocked 2 Full Adventures and 3 Mini-Adventures", False, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 32, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "* 60 Minutes of MP3 Music Soundtrack", False, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 32, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "* Full Motion Video CutScenes", False, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 32, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "* Unlocked Creator - Make Your Own Adventures", False, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 32, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "* 90 Minutes of Tutorial Videos", False, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 32, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "* 156 Page Printed Manual", False, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 32, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "* Continual New Content at www.runesword.com", False, True)
    LastY = LastY + PosY + 10
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontElixirWhite, "Order Now At", True, True)
    LastY = LastY + PosY + 10
    
    lblHyperLink.Top = LastY
    lblHyperLink.Left = 0
    lblHyperLink.Width = picConvo.Width
    lblHyperLink.Caption = "http://www.shrapnelgames.com"
    lblHyperLink.Visible = True
    
    LastY = LastY + lblHyperLink.Height + 10
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "Secure On-Line Ordering", True, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "Shipped via Federal Express", True, True)
    
    DialogSetButton 1, "Done"
    DialogSetButton 2, "Order!"
    ShowButton picConvo, picConvo.Width - 6 - 2 * 96, picConvo.Height - 30, "Order!", False
    ShowButton picConvo, picConvo.Width - 6 - 96, picConvo.Height - 30, "Done", False
    rc = BitBlt(picConvo.hdc, 0, picConvo.Height - 6, picConvo.Width, 6, picConvoBottom.hdc, 0, 0, SRCCOPY)
    picConvo.Top = Greatest((picBox.ScaleHeight - picConvo.ScaleHeight) / 2, 0)
    picConvo.Refresh
    picConvo.Visible = True
    picConvo.ZOrder 0
    picConvo.SetFocus
    Screen.MousePointer = 0
    ConvoAction = -1
    Do Until ConvoAction > -1
        DoEvents
    Loop
    Select Case ConvoAction
        Case 0  ' Order
            rc = HyperJump(bdOrderURL)
        Case 1  ' Done
    End Select
    lblHyperLink.Visible = False
    picConvo.Visible = False
End Sub

Private Sub DialogCredits()
    Dim PosY As Integer, rc As Long, LastY As Integer
    ' Show the Close Credits
    DialogSetUp bdDlgCredits
    ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, "Credits and Thanks", True, False
    LastY = 32
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontElixirWhite, "Original Concept and Design", True, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "Dan Schnake and Adam West", True, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "CrossCut Games, Inc.", True, True)
    LastY = LastY + PosY + 10
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontElixirWhite, "Story Weaver and Documentation", True, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "Dan Schnake", True, True)
    LastY = LastY + PosY + 10
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontElixirWhite, "Programmer and Pixel Slinger", True, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "Adam West", True, True)
    LastY = LastY + PosY + 10
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontElixirWhite, "Additional Graphic Content", True, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "Adam Krantz (Sarchimus)", True, True)
    LastY = LastY + PosY + 10
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontElixirWhite, "Beta Testers", True, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Richard Arnesen", 0, True)
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "VampiricDread (J P Carvalho)", 1, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Scott Clinton", 0, True)
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Comar (Mike Ely)", 1, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Carl Hotchkiss", 0, True)
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Sarchimus (Adam Krantz)", 1, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Mruiz (Mark)", 0, True)
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Mejilan (Ilan Mejer)", 1, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Monty (Frank Montellano)", 0, True)
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Seawolf (Rob)", 1, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Drago (Juan Rodriguez)", 0, True)
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Corporate Dog (Dave Sanborn)", 1, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Shodan (George Shannon)", 0, True)
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Danimal (Dan Spezzano)", 1, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 12, LastY, picConvo.Width - 24, 14, bdFontSmallWhite, "Argh (Greg Wolfe)", True, True)
    LastY = LastY + PosY + 10
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontElixirWhite, "Published By", True, True)
    LastY = LastY + PosY
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontNoxiousWhite, "Shrapnel Games at www.shrapnelgames.com", True, True)
    LastY = picConvo.ScaleHeight - 48
    PosY = ShowText(picConvo, 0, LastY, picConvo.Width, 14, bdFontSmallWhite, "Copyright (c) 2001 CrossCut Games, Inc.", True, True)
    
    DialogSetButton 1, "Wait"
    ShowButton picConvo, picConvo.Width - 6 - 96, picConvo.Height - 30, "Wait", False
    rc = BitBlt(picConvo.hdc, 0, picConvo.Height - 6, picConvo.Width, 6, picConvoBottom.hdc, 0, 0, SRCCOPY)
    picConvo.Top = Greatest((picBox.ScaleHeight - picConvo.ScaleHeight) / 2, 0)
    picConvo.Refresh
    picConvo.Visible = True
    picConvo.ZOrder 0
    picConvo.SetFocus
End Sub

Private Sub GameEndAll()
    Dim rc As Long
    Screen.MousePointer = 11
    MediaPlayerMusic.Stop
'    rc = mciSendString("close songnow", 0&, 0, 0)
    picMainMenu.Visible = False
    DialogCredits
    frmMain.Refresh
    ' Free memory
    Set Worlds = Nothing
    Set WorldNow = Nothing
    Set Tome = Nothing
    Set UberWizMaps = Nothing
    ' Allow click to close
    DialogSetButton 1, "Done"
    ShowButton picConvo, picConvo.Width - 6 - 96, picConvo.Height - 30, "Done", False
    picConvo.Refresh
    Screen.MousePointer = 0
    ConvoAction = -1
    Do Until ConvoAction > -1
        DoEvents
    Loop
'    ChangeScreenSettings GlobalScreenX, GlobalScreenY, GlobalScreenColor
    If bdBeta = 1 Then
        DialogDemo
    End If
    Unload Me
End Sub

Private Sub TomeDo(Action As Integer)
    Dim c As Integer
    Dim rc As Long
    PlayClickMenu
    If TomeMenu = bdTomeOptions Then
        Select Case Action
            Case 0  ' Resume
                TomeMenu = bdNone
                picMainMenu.Visible = False
                picMap.SetFocus
                Frozen = False
            Case 1  ' Saved Tomes
                TomeSavesLoad
                TomeAction = bdTomeSaves
                TomeSavesList 1
            Case 2  ' Save a new Tome
                TomeSavesLoad
                TomeAction = bdTomeSaveAs
                TomeSavesList 0
            Case 3  ' Options
                ScrollTop = 1
                OptionsShow 1
            Case 4  ' Main Menu
                GameEnd True
        End Select
    Else
        Select Case Action
            Case 0  ' New Tome
                ' Get Tome Listing
                TomeLoad
                ' Reset Tome Apprentice
                TomeWizardParty = 2
                TomeWizardLevel = 0
                TomeWizardStory = 0
                TomeWizardSize = 1
                ' List Tomes
                TomeListTop = 1
                TomeNewList 1
            Case 1  ' Saved Tomes
                TomeSavesLoad
                TomeAction = bdTomeSaves
                TomeSavesList 1
            Case 2  ' Characters
                CreatePCReturn = False
                CreatePCLoadMap WorldNow
                CreatePCKingdom 1
            Case 3  ' Options
                ScrollTop = 1
                OptionsShow 1
            Case 4  ' Quit
                GameEndAll
        End Select
    End If
End Sub

Private Sub TomeSavesLoad()
    ' Go to the /world directory and find all subdirectories that are "save*"
    Dim c As Integer, tmpFullPath As String
    Dim FileName As String, TomeX As Tome, FactoidX As Factoid
    ' Start new listing of Tomes on disk
    Screen.MousePointer = 11
    ' Get list of directories where Tomes could be
    Set ScrollList = New Collection
    TomeSavePos = 1
    FileName = Dir(App.Path & "\world\save*", vbDirectory)
    Do Until FileName = ""
        If FileName <> "." And FileName <> ".." Then
            Set TomeX = New Tome
            TomeX.FullPath = App.Path & "\world\" & FileName
            ' Increment the available slot (if can)
            If IsNumeric(Mid(FileName, 5)) = True Then
                If CInt(Mid(FileName, 5)) >= TomeSavePos Then
                    TomeSavePos = CInt(Mid(FileName, 5)) + 1
                End If
            End If
            ScrollList.Add Item:=TomeX
        End If
        FileName = Dir
    Loop
    ' Now go find Tomes in those directories
    For Each TomeX In ScrollList
        FileName = Dir(TomeX.FullPath & "\*.tom")
        If FileName <> "" Then
            tmpFullPath = TomeX.FullPath
            c = FreeFile
            Open TomeX.FullPath & "\" & FileName For Binary As c
            TomeX.ReadFromFileHeader c
            Close #c
            TomeX.FileName = tmpFullPath & "\" & FileName
        End If
    Next TomeX
    ' Set default save name
    CreateNameNew = Tome.Name & " Save " & TomeSavePos
    ScrollTop = 1
    Screen.MousePointer = 0
End Sub

Private Sub CreatePCDelete()
    Dim FileName As String
    On Error GoTo ErrorHandler
    DialogSetUp bdDlgNoReply
    DialogSetButton 1, "No"
    DialogSetButton 2, "Yes"
    DialogShow "DM", "Do you really wish to delete " & TomeRoster(TomeRosterSelect).Name & "?"
    picConvo.Visible = False
    ' If Yes then Remove the Creature
    If ConvoAction = 0 Then
        Kill App.Path & "/roster/" & TomeRoster(TomeRosterSelect).Name & ".rsc"
        DialogSetUp bdDlgNoReply
        DialogSetButton 1, "Done"
        DialogShow "DM", TomeRoster(TomeRosterSelect).Name & " deleted."
        TomeRoster.Remove TomeRosterSelect
        picConvo.Visible = False
        TomeGatherList
    End If
ErrorHandler:
    Resume Next
End Sub

Private Sub TomeSavesDelete()
    Dim FileName As String
    DialogSetUp bdDlgNoReply
    DialogSetButton 1, "No"
    DialogSetButton 2, "Yes"
    DialogShow "DM", "Do you really wish to delete " & ScrollList(ScrollSelect).Name & "?"
    picConvo.Visible = False
    ' If Yes then Remove the Directory and Relist Saves
    If ConvoAction = 0 Then
        FileName = Dir(ClipPath(ScrollList(ScrollSelect).FileName) & "\*.*")
        Do Until FileName = ""
            Kill ClipPath(ScrollList(ScrollSelect).FileName) & "\" & FileName
            FileName = Dir
        Loop
        RmDir ClipPath(ScrollList(ScrollSelect).FileName)
        ScrollList.Remove ScrollSelect
        DialogSetUp bdDlgNoReply
        DialogShow "DM", "Save deleted."
        picConvo.Visible = False
        TomeSavesList Least(ScrollSelect, ScrollList.Count)
    End If
End Sub

Private Sub TomeSavesList(Index As Integer)
    Dim c As Integer, n As Integer, rc As Long, SaveName As String, fp As Integer, i As Integer
    ' Set up picTmp to hold screen shot
    picTmp.Cls: picTmp.Width = 220: picTmp.Height = 165
    picTomeNew.Cls
    ' Set header correctly
    If TomeAction = bdTomeSaves Then
        ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, "Choose a Saved Tome to Play", True, False
        ShowText picTomeNew, 19, 45, 273, 14, bdFontElixirWhite, "Available Saves", True, False
        picCreateName.Visible = False
    Else
        ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, "Save Game " & Tome.Name, True, False
        ShowText picTomeNew, 19, 45, 273, 14, bdFontElixirWhite, "Current Saves", True, False
        picCreateName.Visible = True
        If Index = 0 Then
            ' Display an image of the Map
            rc = SetStretchBltMode(picTomeNew.hdc, 3)
            rc = StretchBlt(picTomeNew.hdc, 327, 83, 220, 165, picMap.hdc, 0, 0, picBox.Width, picBox.Height, SRCCOPY)
            ShowText picTomeNew, 324, 260, 230, 18, bdFontNoxiousBlack, Format(Now, "ddd mmm dd yyyy hh:mm AM/PM"), True, False
        End If
    End If
    ' List saved Tomes
    n = 0: ScrollSelect = 0
    For c = ScrollTop To Least(ScrollTop + 11, ScrollList.Count)
        ' Load Save Name
        fp = FreeFile
        Open ClipPath(ScrollList(c).FileName) & "\name.dat" For Binary As fp
        Get fp, , rc
        SaveName = ""
        For i = 1 To rc
            SaveName = SaveName & " "
        Next i
        Get fp, , SaveName
        Close fp
        If c = Index Then
            If TomeAction = bdTomeSaves Then
                ShowText picTomeNew, 332, 48, 217, 15, bdFontElixirBlack, ScrollList(c).Name, True, False
            Else
                CreateNameNew = SaveName
                TomeSavePathName = ClipPath(ScrollList(c).FileName)
            End If
            ShowText picTomeNew, 24, 68 + n * 22, 245, 15, bdFontElixirGold, SaveName, True, False
            ' Show Screen Shot
            Set picTmp.Picture = LoadPicture(ClipPath(ScrollList(c).FileName) & "\screen.bmp")
            rc = BitBlt(picTomeNew.hdc, 327, 83, 220, 165, picTmp.hdc, 0, 0, SRCCOPY)
            ' Show Date/Time Saved
            ShowText picTomeNew, 324, 260, 230, 18, bdFontNoxiousBlack, Format(FileDateTime(ScrollList(c).FileName), "ddd mmm dd yyyy hh:mm AM/PM"), True, False
            ScrollSelect = Index
        Else
            ShowText picTomeNew, 24, 68 + n * 22, 245, 15, bdFontElixirWhite, SaveName, True, False
        End If
        n = n + 1
    Next c
    ' Set up buttons
    ScrollBarShow picTomeNew, 276, 62, 267, ScrollTop, ScrollList.Count - 11, 0
    If TomeAction = bdTomeSaves Then
        ShowButton picTomeNew, 112, 331, "Delete", False
        ShowButton picTomeNew, 380, 364, "Cancel", False
        ShowButton picTomeNew, 476, 364, "Play", False
    Else
        ShowButton picTomeNew, 112, 331, "Delete", False
        ShowButton picTomeNew, 284, 364, "Cancel", False
        ShowButton picTomeNew, 380, 364, "Replace", False
        ShowButton picTomeNew, 476, 364, "Save", False
    End If
    ' Refresh the screen
    picTomeNew.Top = (frmMain.ScaleHeight - picTomeNew.ScaleHeight) / 2
    picTomeNew.Left = (frmMain.ScaleWidth - picTomeNew.ScaleWidth) / 2
    picTomeNew.Refresh
    picTomeNew.ZOrder 0
    picTomeNew.Visible = True
    If TomeAction = bdTomeSaveAs Then
        CreatePCNameEnter 0
    End If
End Sub

Private Sub TomeNewList(Index As Integer)
    Dim c As Integer, n As Integer, i As Integer, rc As Long
    Dim TomeX As Tome, FileName As String
    TomeAction = bdTomeNew
    picTomeNew.Cls
    TomeIndex = Index
    ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, "Choose a Tome to Play", True, False
    ShowText picTomeNew, 19, 45, 273, 14, bdFontElixirWhite, "Available Tomes", True, False
    n = 0
    For c = 1 To TomeList.Count
        If IsBetween(c, TomeListTop, Least(TomeListTop + 11, TomeList.Count)) Then
            If c = Index Then
                ShowText picTomeNew, 24, 68 + n * 22, 245, 22, bdFontElixirGold, TomeList(c).Name, True, False
            Else
                ShowText picTomeNew, 24, 68 + n * 22, 245, 22, bdFontElixirWhite, TomeList(c).Name, True, False
            End If
            n = n + 1
        End If
        If c = Index Then
            ShowText picTomeNew, 332, 48, 217, 15, bdFontElixirBlack, TomeList(c).Name, True, False
            If c = 1 Then
                ' Special stuff for Tome Wizard
                ShowText picTomeNew, 328, 80, 215, 14, bdFontElixirBlack, "Party Size", True, False
                ShowText picTomeNew, 328, 98, 215, 14, bdFontNoxiousBlack, "Solo     2-3     4-6     7-9", True, False
                For i = 0 To 3
                    If TomeWizardParty = i Then
                        rc = BitBlt(picTomeNew.hdc, 347 + i * 55, 114, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
                    Else
                        rc = BitBlt(picTomeNew.hdc, 347 + i * 55, 114, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
                    End If
                Next i
                ShowText picTomeNew, 328, 146, 215, 14, bdFontElixirBlack, "Experience Level", True, False
                ShowText picTomeNew, 332, 164, 215, 14, bdFontNoxiousBlack, "1-3     4-6     7-10     10+", True, False
                For i = 0 To 3
                    If TomeWizardLevel = i Then
                        rc = BitBlt(picTomeNew.hdc, 347 + i * 55, 180, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
                    Else
                        rc = BitBlt(picTomeNew.hdc, 347 + i * 55, 180, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
                    End If
                Next i
                ' Show Story Listing
                ShowText picTomeNew, 328, 212, 215, 14, bdFontElixirBlack, "Story", True, False
                rc = BitBlt(picTomeNew.hdc, 328, 230, 86, 18, picMisc.hdc, 0, 0, SRCCOPY)
                rc = BitBlt(picTomeNew.hdc, 414, 230, 82, 18, picMisc.hdc, 4, 0, SRCCOPY)
                rc = BitBlt(picTomeNew.hdc, 496, 230, 50, 18, picMisc.hdc, 40, 0, SRCCOPY)
                If UberWizMaps.MainMapIndex < 1 Then
                    ShowText picTomeNew, 328, 233, 220, 14, bdFontElixirWhite, "Random", True, False
                Else
                    ShowText picTomeNew, 328, 233, 220, 14, bdFontElixirWhite, UberWizMaps.MapSketchs(UberWizMaps.MainMapIndex).MapName, True, False
                End If
                ' Show Size
                ShowText picTomeNew, 328, 260, 215, 14, bdFontElixirBlack, "Tome Size", True, False
                ShowText picTomeNew, 324, 278, 220, 14, bdFontNoxiousBlack, "Small   Medium   Large   Huge", True, False
                For i = 0 To 3
                    If TomeWizardSize = i Then
                        rc = BitBlt(picTomeNew.hdc, 338 + i * 61, 294, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
                    Else
                        rc = BitBlt(picTomeNew.hdc, 338 + i * 61, 294, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
                    End If
                Next i
                ' Show Build Message
                ShowText picTomeNew, 328, 328, 220, 14, bdFontNoxiousBlack, BuildMessage, True, False
            Else
                ' Show Tome comments (if applicable)
                If Len(TomeList(c).Comments) > 0 Then
                    ShowText picTomeNew, 328, 84, 215, 227, bdFontNoxiousBlack, TomeList(c).Comments, False, False
                Else
                    ShowText picTomeNew, 328, 84, 215, 227, bdFontNoxiousBlack, "No comments available for this Tome.", False, False
                End If
                ' Show Reset check box (if applicable)
                If TomeList(c).IsInPlay = True And TomeList(c).OnAdventure = True Then
                    ShowText picTomeNew, 358, 328, 220, 18, bdFontNoxiousBlack, "Reset the Tome?", False, False
                    If TomeList(c).IsReset = True Then
                        rc = BitBlt(picTomeNew.hdc, 500, 325, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
                    Else
                        rc = BitBlt(picTomeNew.hdc, 500, 325, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
                    End If
                End If
            End If
        End If
    Next c
    ' Set up buttons
    ScrollBarShow picTomeNew, 276, 62, 267, TomeListTop, TomeList.Count - 11, 0
    ShowButton picTomeNew, 62, 331, "Delete", False
    ShowButton picTomeNew, 158, 331, "Info", False
    ShowButton picTomeNew, 380, 364, "Cancel", False
    ShowButton picTomeNew, 476, 364, "Play", False
    ' Refresh the screen
    picTomeNew.Top = (frmMain.ScaleHeight - picTomeNew.ScaleHeight) / 2
    picTomeNew.Left = (frmMain.ScaleWidth - picTomeNew.ScaleWidth) / 2
    picTomeNew.Refresh
    picTomeNew.ZOrder 0
    picTomeNew.Visible = True
End Sub

Private Function TomeGatherCheck() As Integer
    Dim CreatureX As Creature
    'Checks to see if there's at least one non-DM Controlled character in the Party.
    TomeGatherCheck = False
    For Each CreatureX In Tome.Creatures
        If CreatureX.DMControlled = False Then
            TomeGatherCheck = True
            Exit For
        End If
    Next CreatureX
End Function

Private Sub TomeGatherList()
    Dim rc As Long, c As Integer, x As Integer, y As Integer, i As Integer, n As Integer
    Dim CreatureX As Creature, TriggerX As Trigger
    Screen.MousePointer = 11
    TomeAction = bdTomeGather
    picTomeNew.Cls
    ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, "Gather your Party", True, False
    ShowText picTomeNew, 19, 45, 273, 14, bdFontElixirWhite, "Available Characters", True, False
    ShowText picTomeNew, 332, 48, 217, 15, bdFontElixirBlack, "Chosen Characters", True, False
    ' Show available slots in the Tome
    If Tome.PartySize = 0 Then
        Tome.PartySize = 5
    End If
    For c = 1 To Least(Tome.PartySize, 9)
        x = 331 + ((c - 1) Mod 3) * 72
        y = 79 + Int((c - 1) / 3) * 82
        rc = BitBlt(picTomeNew.hdc, x, y, 66, 76, picFaces.hdc, bdFaceScroll, 0, SRCCOPY)
    Next c
    ' Show Characters in the Tome (NPCs)
    c = 0
    For Each CreatureX In Tome.Creatures
        LoadCreaturePic CreatureX
        c = c + 1
        x = 331 + ((c - 1) Mod 3) * 74
        y = 79 + Int((c - 1) / 3) * 84
        rc = BitBlt(picTomeNew.hdc, x - 4, y - 4, 74, 84, picMisc.hdc, 0, 36, SRCCOPY)
        rc = BitBlt(picTomeNew.hdc, x, y, 66, 76, picFaces.hdc, bdFaceMin + CreatureX.Pic * 66, 0, SRCCOPY)
    Next CreatureX
    ' List available in Roster
    n = 0: TomeRosterSelect = Least(Greatest(TomeRosterSelect, 1), TomeRoster.Count)
    For c = 0 To Least(2, TomeRoster.Count - TomeRosterTop)
        n = n + 1
        ' Load and show picture
        LoadCreaturePic TomeRoster(TomeRosterTop + c)
        rc = BitBlt(picTomeNew.hdc, 24, n * 86 - 17, 74, 84, picMisc.hdc, 0, 36, SRCCOPY)
        rc = BitBlt(picTomeNew.hdc, 28, n * 86 - 13, 66, 76, _
            picFaces.hdc, bdFaceMin + TomeRoster(TomeRosterTop + c).Pic * 66, 0, SRCCOPY)
        ' If selected, show box
        If TomeRosterTop + c = TomeRosterSelect Then
            rc = BitBlt(picTomeNew.hdc, 28, n * 86 - 13, 66, 76, picFaces.hdc, bdFaceSelect + 66, 0, SRCAND)
            rc = BitBlt(picTomeNew.hdc, 28, n * 86 - 13, 66, 76, picFaces.hdc, bdFaceSelect, 0, SRCPAINT)
        End If
        ' If unavailable, grey out
        If TomeRoster(TomeRosterTop + c).OnAdventure = True Then
            rc = BitBlt(picTomeNew.hdc, 28, n * 86 - 13, 66, 76, picFaces.hdc, 66, 0, SRCAND)
            rc = BitBlt(picTomeNew.hdc, 28, n * 86 - 13, 66, 76, picFaces.hdc, 0, 0, SRCPAINT)
            ShowText picTomeNew, 28, n * 86 + 50, 66, 76, bdFontSmallWhite, "In Tome", True, False
        End If
        ' Show name and stats
        ShowText picTomeNew, 102, n * 86 - 16, 166, 14, bdFontElixirWhite, TomeRoster(TomeRosterTop + c).Name, True, False
        If TomeRoster(TomeRosterTop + c).HPNow < 1 Then
            ShowText picTomeNew, 102, n * 86, 166, 14, bdFontNoxiousWhite, "Lvl " & TomeRoster(TomeRosterTop + c).Level & " * DEAD", True, False
        Else
            ShowText picTomeNew, 102, n * 86, 166, 14, bdFontNoxiousWhite, "Lvl " & TomeRoster(TomeRosterTop + c).Level & " * " & TomeRoster(TomeRosterTop + c).HPNow & " of " & TomeRoster(TomeRosterTop + c).HPMax, True, False
        End If
        ' Show 3 skills
        i = 1
        For Each TriggerX In TomeRoster(TomeRosterTop + c).Triggers
            If TriggerX.IsSkill = True Then
                ShowText picTomeNew, 102, n * 86 + i * 16, 166, 14, bdFontNoxiousWhite, TriggerX.Name, True, False
                i = i + 1
                If i > 3 Then
                    Exit For
                End If
            End If
        Next TriggerX
        If i = 1 Then
            ShowText picTomeNew, 102, n * 86 + 16, 166, 14, bdFontNoxiousWhite, "No Skills", True, False
        End If
    Next c
    ' Set up buttons
    ScrollBarShow picTomeNew, 276, 62, 267, TomeRosterTop, TomeRoster.Count - 2, 0
    ShowButton picTomeNew, 62, 331, "Delete", False
    ShowButton picTomeNew, 158, 331, "Create", False
    ShowButton picTomeNew, 380, 364, "Cancel", False
    ShowButton picTomeNew, 476, 364, "Play", False
    ' Refresh the screen
    picTomeNew.Refresh
    picTomeNew.ZOrder 0
    Screen.MousePointer = 0
End Sub

Private Sub TomeNewBuild()
    Dim UberWiz As UberWizard, FileName As String
    Dim c As Integer, i As Integer, k As Integer, j As Integer
    Dim Found As Integer
    Dim MapSketchX As MapSketch, TomeX As Tome, AreaX As Area, MapX As Map
    Dim TomeZ As Tome, TomeSketchX As TomeSketch
    Dim CreatureX As Creature, TriggerX As Trigger, JournalX As Factoid, FactoidX As Factoid
    ' Generate an UberWiz
    Screen.MousePointer = 11
    BuildMessage = "Scanning Library"
    TomeNewList 1
    Set UberWiz = New UberWizard
    ' Set Size, Party Level and Party Size
    UberWiz.TomePartySize = TomeWizardParty
    UberWiz.TomePartyAvgLevel = TomeWizardLevel
    Select Case TomeWizardSize
        Case 0  ' Small / 8,000 Sq
            UberWiz.TotalSize = 10000 - Int(Rnd * 4000)
        Case 1  ' Medium / 20,000 Sq
            UberWiz.TotalSize = 25000 - Int(Rnd * 10000)
        Case 2  ' Large / 40,000 Sq
            UberWiz.TotalSize = 45000 - Int(Rnd * 10000)
        Case 3  ' Huge / 60,000+
            UberWiz.TotalSize = 70000 - Int(Rnd * 20000)
    End Select
    ' Finish off UberWiz parts and pieces
    If UberWizMaps.MainMapIndex > 0 Then
        modDungeonMaker.InitUberWizMaps UberWiz
        modDungeonMaker.InitUberWizThemes UberWiz
        modDungeonMaker.InitUberWizCreatures UberWiz
        modDungeonMaker.InitUberWizItems UberWiz
        modDungeonMaker.UberWizMainMap UberWiz, UberWizMaps.MapSketchs(UberWizMaps.MainMapIndex).Index
        modDungeonMaker.UberWizFinish UberWiz, 2, False
    Else
        modDungeonMaker.UberWizFinish UberWiz, 0, False
    End If
    ' If no maps, then cannot continue
    If UberWiz.MapSketchs.Count < 1 Then
        DialogDM "There are no maps available in the libarary."
        BuildMessage = "No Library Available"
        TomeNewList 1
        Screen.MousePointer = 0
        Exit Sub
    End If
    Screen.MousePointer = 11
    ' Configure new Tome
    Set TomeX = New Tome
    TomeX.Name = UberWiz.TomeName
    TomeX.Comments = UberWiz.TomeComments
    TomeX.AreaIndex = UberWiz.AreaIndex
    TomeX.MapIndex = UberWiz.MapIndex
    TomeX.EntryIndex = UberWiz.EntryIndex
    TomeX.PartySize = 9
    ' Copy Tome Creatures, Triggers, Journals and Factoids (if have them)
    If UberWiz.MainMap.TomeIndex > 0 Then
        Set TomeSketchX = UberWiz.TomeSketchs("T" & UberWiz.MainMap.TomeIndex)
        For Each CreatureX In TomeSketchX.Creatures
            TomeX.AddCreature.Copy CreatureX
        Next CreatureX
        For Each TriggerX In TomeSketchX.Triggers
            TomeX.AddTrigger.Copy TriggerX
        Next TriggerX
        For Each JournalX In TomeSketchX.Journals
            TomeX.AddJournal.Copy JournalX
        Next JournalX
        For Each FactoidX In TomeSketchX.Factoids
            TomeX.AddFactoid.Copy FactoidX
        Next FactoidX
    End If
    ' Set up real average level based on selected average level
    Select Case UberWiz.TomePartyAvgLevel
        Case 0
            TomeX.PartyAvgLevel = 2
        Case 1
            TomeX.PartyAvgLevel = 5
        Case 2
            TomeX.PartyAvgLevel = 9
        Case 3
            TomeX.PartyAvgLevel = 12
    End Select
    UberWiz.MainMap.PartySize = UberWiz.TomePartySize
    UberWiz.MainMap.PartyAvgLevel = UberWiz.TomePartyAvgLevel
    ' Make Maps
    modDungeonMaker.UberWizConnectMap UberWiz, UberWiz.MainMap, UberWiz.TotalSize, 0, 0
    modDungeonMaker.UberWizScatterQuests UberWiz
    Set AreaX = TomeX.AddArea
    For Each MapSketchX In UberWiz.MapSketchs
        If MapSketchX.IsUsed = True Then
            BuildMessage = "Making " & MapSketchX.MapName
            TomeNewList 1
            modDungeonMaker.UberWizMakeMap UberWiz, MapSketchX, AreaX
        End If
    Next MapSketchX
    ' Fill Maps
    For Each MapX In AreaX.Plot.Maps
        BuildMessage = "Filling " & MapX.Name
        TomeNewList 1
        modDungeonMaker.FillMap MapX
    Next MapX
    ' Save to a Folder
    BuildMessage = "Saving Tome"
    TomeNewList 1
    FileName = "TomeWizard" & Format(Date, "YYMMDD") & Format(Time, "HHMMSS")
    TomeX.Areas(1).FileName = FileName & "1.rsa"
    TomeX.FullPath = App.Path & "\tomes"
    TomeX.FileName = FileName & ".tom"
    c = FreeFile
    Open App.Path & "\tomes\" & FileName & ".tom" For Binary As c
    TomeX.SaveToFile c
    Close #c
    c = FreeFile
    Open App.Path & "\tomes\" & FileName & "1.rsa" For Binary As c
    AreaX.Plot.SaveToFile c
    Close #c
    ' Add Tome to the List of Tomes
    i = 1
    For c = 1 To TomeList.Count
        If TomeList(c).Index >= i Then
            i = TomeList(c).Index + 1
        End If
    Next c
    TomeX.Index = i
    TomeList.Add Item:=TomeX, Key:="T" & TomeX.Index
    TomeIndex = TomeList.Count
    BuildMessage = ""
    Screen.MousePointer = 0
End Sub

Private Sub TomeSavesClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer, rc As Long, CreatureX As Creature
    If PointIn(AtX, AtY, 380, 364, 90, 18) Then
        ' Cancel/Replace
        If ButtonDown Then
            Select Case TomeAction
                Case bdTomeSaves
                    ShowButton picTomeNew, 380, 364, "Cancel", True
                Case bdTomeSaveAs
                    ShowButton picTomeNew, 380, 364, "Replace", True
            End Select
            picTomeNew.Refresh
        Else
            Select Case TomeAction
                Case bdTomeSaves
                    ShowButton picTomeNew, 380, 364, "Cancel", False
                    picTomeNew.Refresh
                    PlayClick
                    picCreateName.Visible = False
                    picTomeNew.Visible = False
                    If picMap.Visible = True Then
                        picMap.SetFocus
                    End If
                Case bdTomeSaveAs
                    ShowButton picTomeNew, 380, 364, "Replace", False
                    picTomeNew.Refresh
                    PlayClick
                    If ScrollSelect > 0 Then
                        TomeSave False
                        picCreateName.Visible = False
                        picTomeNew.Visible = False
                    End If
            End Select
        End If
    ElseIf PointIn(AtX, AtY, 476, 364, 90, 18) Then
        ' Play
        If ButtonDown Then
            Select Case TomeAction
                Case bdTomeSaves
                    ShowButton picTomeNew, 476, 364, "Play", True
                Case bdTomeSaveAs
                    ShowButton picTomeNew, 476, 364, "Save", True
            End Select
            picTomeNew.Refresh
        Else
            Select Case TomeAction
                Case bdTomeSaves
                    ShowButton picTomeNew, 476, 364, "Play", False
                    picTomeNew.Refresh
                    PlayClick
                    If ScrollSelect > 0 Then
                        picTomeNew.Visible = False
                        picMainMenu.Visible = False
                        TomeRestore ClipPath(ScrollList(ScrollSelect).FileName)
                    End If
                Case bdTomeSaveAs
                    ShowButton picTomeNew, 476, 364, "Save", False
                    picTomeNew.Refresh
                    PlayClick
                    TomeSave True
                    picCreateName.Visible = False
                    picTomeNew.Visible = False
            End Select
        End If
    ElseIf PointIn(AtX, AtY, 284, 364, 90, 18) Then
        ' Cancel/Replace
        If ButtonDown Then
            Select Case TomeAction
                Case bdTomeSaves
                Case bdTomeSaveAs
                    ShowButton picTomeNew, 284, 364, "Cancel", True
            End Select
            picTomeNew.Refresh
        Else
            Select Case TomeAction
                Case bdTomeSaves
                Case bdTomeSaveAs
                    PlayClick
                    ShowButton picTomeNew, 284, 364, "Cancel", False
                    picTomeNew.Refresh
                    picCreateName.Visible = False
                    picTomeNew.Visible = False
                    If picMap.Visible = True Then
                        picMap.SetFocus
                    End If
            End Select
        End If
    ElseIf PointIn(AtX, AtY, 276, 62, 18, 267) Then
        If ScrollBarClick(AtX, AtY, ButtonDown, picTomeNew, 276, 62, 267, ScrollTop, ScrollList.Count, 11) = True Then
            TomeSavesList TomeIndex
        End If
    ElseIf PointIn(AtX, AtY, 112, 331, 90, 18) And ScrollSelect > 0 Then
        ' Delete Save
        If ButtonDown Then
            ShowButton picTomeNew, 112, 331, "Delete", True
            picTomeNew.Refresh
        Else
            ShowButton picTomeNew, 112, 331, "Delete", False
            picTomeNew.Refresh
            PlayClick
            TomeSavesDelete
        End If
    ElseIf PointIn(AtX, AtY, 24, 68, 245, 266) And ButtonDown = False Then
        ' Saves Listed
        c = CInt((AtY - 76) / 22) + ScrollTop
        If IsBetween(c, 1, ScrollList.Count) Then
            TomeSavesList c
            PlayClick
        End If
    End If
End Sub

Private Sub TomeNewClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer, rc As Long
    Dim CreatureX As Creature

    If TomeRosterDrag > 0 And ButtonDown = False Then
        ' Dropping into the Tome
        If PointIn(AtX, AtY, 331, 79, 210, 240) Then
            c = Int((AtX - 331) / 72) + Int((AtY - 79) / 82) * 3 + 1
            If c <= Tome.Creatures.Count Then
                ' Replacing a Creature (check if required in Tome)
                If Tome.Creatures(c).RequiredInTome = False Then
                    TomeRoster.Remove TomeRosterDrag
                    Set CreatureX = New Creature
                    CreatureX.Copy Tome.Creatures(c)
                    TomeAddRoster CreatureX
                    Tome.Creatures(c).Copy CreatureNow
                    If TomeRosterTop + 2 > TomeRoster.Count Then
                        TomeRosterTop = Greatest(1, TomeRoster.Count - 2)
                    End If
                    TomeGatherList
                    PlayClickDrop
                    picTomeNew.Refresh
                End If
            ElseIf c <= Tome.PartySize Then
                ' Adding a new character
                TomeRoster.Remove TomeRosterDrag
                Tome.AppendCreature CreatureNow
                If TomeRosterTop + 2 > TomeRoster.Count Then
                    TomeRosterTop = Greatest(1, TomeRoster.Count - 2)
                End If
                TomeGatherList
                PlayClickDrop
                picTomeNew.Refresh
            End If
        End If
        picInvDrag.Visible = False
        TomeRosterDrag = 0
    ElseIf TomeRosterDrag < 0 And ButtonDown = False Then
        ' Dropping back into the Roster
        If PointIn(AtX, AtY, 20, 63, 254, 266) Then
            Tome.Creatures.Remove Abs(TomeRosterDrag)
            TomeAddRoster CreatureNow
            PlayClickDrop
            TomeGatherList
            picTomeNew.Refresh
        End If
        picInvDrag.Visible = False
        TomeRosterDrag = 0
    ElseIf PointIn(AtX, AtY, 380, 364, 90, 18) Then
        ' Cancel
        If ButtonDown Then
            ShowButton picTomeNew, 380, 364, "Cancel", True
            picTomeNew.Refresh
        Else
            PlayClick
            ShowButton picTomeNew, 380, 364, "Cancel", False
            picTomeNew.Refresh
            ' Remove characters from current tome
            If TomeAction = bdTomeGather Then
                For Each CreatureX In TomeList(TomeIndex).Creatures
                    If CreatureX.RequiredInTome = False Then
                        TomeList(TomeIndex).RemoveCreature "X" & CreatureX.Index
                    End If
                Next CreatureX
                TomeNewList 1
            Else
                picTomeNew.Visible = False
            End If
        End If
    ElseIf PointIn(AtX, AtY, 476, 364, 90, 18) Then
        ' Play
        If ButtonDown Then
            ShowButton picTomeNew, 476, 364, "Play", True
            picTomeNew.Refresh
        Else
            ShowButton picTomeNew, 476, 364, "Play", False
            picTomeNew.Refresh
            PlayClick
            Select Case TomeAction
                Case bdTomeNew
                    If TomeIndex = 1 Then
                        TomeNewBuild
                        If BuildMessage = "No Library Available" Then
                            Exit Sub
                        End If
                    End If
                    ' Load the Tome file and Party members
                    Screen.MousePointer = 11
                    TomeLoadParty TomeList(TomeIndex)
                    ' If has party members then skip to the end
                    If Tome.OnAdventure = True Then
                        picMainMenu.Visible = False
                        picTomeNew.Visible = False
                        TomeCopy TomeList(TomeIndex)
                        TomeStart Tome
                    Else
                        TomeLoadRoster
                        TomeGatherList
                    End If
                    Screen.MousePointer = 0
                Case bdTomeGather
                    If TomeGatherCheck = True Then
                        picMainMenu.Visible = False
                        picTomeNew.Visible = False
                        TomeCopy Tome
                        TomeStart Tome
                    Else
                        DialogSetUp bdDlgNoReply
                        DialogSetButton 1, "Done"
                        DialogShow "DM", "You must have at least one human controlled Character in the Party."
                        picConvo.Visible = False
                    End If
                Case bdTomeSaves
                    If ScrollSelect > 0 Then
                        picTomeNew.Visible = False
                        picMainMenu.Visible = False
                        TomeRestore ClipPath(ScrollList(ScrollSelect).FileName)
                    End If
                Case bdTomeSaveAs
                    If ScrollSelect > 0 Then
                    End If
            End Select
        End If
    ElseIf PointIn(AtX, AtY, 276, 62, 18, 267) Then
        ' ScrollBar Click
        Select Case TomeAction
            Case bdTomeGather
                If ScrollBarClick(AtX, AtY, ButtonDown, picTomeNew, 276, 62, 267, TomeRosterTop, TomeRoster.Count, 2) = True Then
                    TomeGatherList
                End If
            Case bdTomeNew
                If ScrollBarClick(AtX, AtY, ButtonDown, picTomeNew, 276, 62, 267, TomeListTop, TomeList.Count, 11) = True Then
                    TomeNewList TomeIndex
                End If
            Case bdTomeSaves, bdTomeSaveAs
                If ScrollBarClick(AtX, AtY, ButtonDown, picTomeNew, 276, 62, 267, ScrollTop, ScrollList.Count, 11) = True Then
                    TomeSavesList TomeIndex
                End If
        End Select
    ElseIf PointIn(AtX, AtY, 62, 331, 90, 18) And TomeAction = bdTomeGather Then
        ' Delete Character
        ShowButton picTomeNew, 62, 331, "Delete", ButtonDown
        picTomeNew.Refresh
        If ButtonDown = False And TomeRosterSelect > 0 Then
            PlayClick
            CreatePCDelete
        End If
    ElseIf PointIn(AtX, AtY, 158, 331, 90, 18) And TomeAction = bdTomeGather Then
        ' Create Character
        ShowButton picTomeNew, 158, 331, "Create", ButtonDown
        picTomeNew.Refresh
        If ButtonDown = False Then
            PlayClick
            CreatePCReturn = True
            CreatePCLoadMap WorldNow
            CreatePCKingdom 1
        End If
    ElseIf PointIn(AtX, AtY, 500, 325, 18, 18) And TomeAction = bdTomeNew And TomeIndex > 1 And ButtonDown = True Then
        ' Click to reset the Tome
        If TomeList(TomeIndex).IsInPlay = True And TomeList(TomeIndex).OnAdventure = True Then
            picTomeNew.Refresh
            PlayClick
            TomeList(TomeIndex).IsReset = Not TomeList(TomeIndex).IsReset
            TomeNewList TomeIndex
        End If
    ElseIf PointIn(AtX, AtY, 62, 331, 90, 18) And TomeAction = bdTomeNew And TomeIndex > 1 Then
        ' Delete Tome
        If ButtonDown Then
            ShowButton picTomeNew, 62, 331, "Delete", True
            picTomeNew.Refresh
        Else
            ShowButton picTomeNew, 62, 331, "Delete", False
            picTomeNew.Refresh
            PlayClick
            TomeDelete TomeList(TomeIndex)
        End If
    ElseIf PointIn(AtX, AtY, 158, 331, 90, 18) And TomeAction = bdTomeNew And TomeIndex > 1 Then
        ' Info Tome
        If ButtonDown Then
            ShowButton picTomeNew, 158, 331, "Info", True
            picTomeNew.Refresh
        Else
            ShowButton picTomeNew, 158, 331, "Info", False
            picTomeNew.Refresh
            PlayClick
            TomeInfo TomeList(TomeIndex)
        End If
    ElseIf PointIn(AtX, AtY, 25, 70, 72, 250) And TomeAction = bdTomeGather Then
        ' Drag from Roster
        c = Int((AtY - 70) / 86) + TomeRosterTop
        If c <= TomeRoster.Count And c > 0 And ButtonDown = True Then
            TomeRosterSelect = c
            TomeGatherList
            PlayClick
            If TomeRoster(c).OnAdventure = False Then
                Set CreatureNow = TomeRoster(c)
                picInvDrag.Cls: picInvDrag.Width = 72: picInvDrag.Height = 84
                rc = BitBlt(picInvDrag.hdc, 3, 3, 66, 76, _
                    picFaces.hdc, bdFaceMin + CreatureNow.Pic * 66, 0, SRCCOPY)
                picInvDrag.Refresh
                picInvDrag.ZOrder 0
                TomeRosterDrag = c
                TomeRosterDragX = AtX - 25
                TomeRosterDragY = (AtY - 70) Mod 86
            End If
        End If
    ElseIf PointIn(AtX, AtY, 331, 79, 210, 240) And TomeAction = bdTomeGather And ButtonDown = True Then
        ' Drag from Tome
        c = Int((AtX - 331) / 72) + Int((AtY - 79) / 82) * 3 + 1
        If c <= Tome.Creatures.Count Then
            Set CreatureNow = Tome.Creatures(c)
            If CreatureNow.RequiredInTome = False Then
                picInvDrag.Cls: picInvDrag.Width = 72: picInvDrag.Height = 84
                rc = BitBlt(picInvDrag.hdc, 3, 3, 66, 76, _
                    picFaces.hdc, bdFaceMin + CreatureNow.Pic * 66, 0, SRCCOPY)
                picInvDrag.Refresh
                picInvDrag.ZOrder 0
                TomeRosterDrag = -c
                TomeRosterDragX = (AtX - 331) Mod 72
                TomeRosterDragY = (AtY - 79) Mod 82
            End If
        End If
    ElseIf PointIn(AtX, AtY, 326, 97, 220, 36) And TomeAction = bdTomeNew And TomeIndex = 1 And ButtonDown = True Then
        ' Click on Wizard Party
        TomeWizardParty = Int((AtX - 326) / 55)
        TomeNewList 1
        PlayClick
    ElseIf PointIn(AtX, AtY, 326, 163, 220, 36) And TomeAction = bdTomeNew And TomeIndex = 1 And ButtonDown = True Then
        ' Click on Wizard Level
        TomeWizardLevel = Int((AtX - 326) / 55)
        TomeNewList 1
        PlayClick
    ElseIf PointIn(AtX, AtY, 326, 278, 220, 36) And TomeAction = bdTomeNew And TomeIndex = 1 And ButtonDown = True Then
        ' Click on Wizard Size
        TomeWizardSize = Int((AtX - 326) / 55)
        TomeNewList 1
        PlayClick
    ElseIf PointIn(AtX, AtY, 328, 233, 220, 14) And TomeAction = bdTomeNew And TomeIndex = 1 And ButtonDown = True Then
        ' Click on Wizard Story
        If UberWizMaps.MapSketchs.Count > 0 Then
            UberWizMaps.MainMapIndex = LoopNumber(1, UberWizMaps.MapSketchs.Count, UberWizMaps.MainMapIndex, 1)
            Select Case UberWizMaps.TomeSketchs("T" & UberWizMaps.MapSketchs(UberWizMaps.MainMapIndex).TomeIndex).PartySize
                Case 1
                    TomeWizardParty = 0
                Case 2 To 3
                    TomeWizardParty = 1
                Case 4 To 6
                    TomeWizardParty = 2
                Case Else
                    TomeWizardParty = 3
            End Select
            Select Case UberWizMaps.TomeSketchs("T" & UberWizMaps.MapSketchs(UberWizMaps.MainMapIndex).TomeIndex).PartyAvgLevel
                Case 1 To 3
                    TomeWizardLevel = 0
                Case 4 To 6
                    TomeWizardLevel = 1
                Case 7 To 10
                    TomeWizardLevel = 2
                Case Else
                    TomeWizardLevel = 3
            End Select
        Else
            TomeWizardParty = 2
            TomeWizardLevel = 0
        End If
        TomeNewList 1
        PlayClick
    ElseIf PointIn(AtX, AtY, 24, 68, 245, 266) And TomeAction = bdTomeNew And ButtonDown = False Then
        ' Item in ListBox
        c = CInt((AtY - 76) / 22) + TomeListTop
        If IsBetween(c, 1, TomeList.Count) Then
            TomeNewList c
            PlayClick
        End If
    ElseIf PointIn(AtX, AtY, 24, 68, 245, 266) And (TomeAction = bdTomeSaves Or TomeAction = bdTomeSaveAs) And ButtonDown = False Then
        ' Saves Listed
        c = CInt((AtY - 76) / 22) + ScrollTop
        If IsBetween(c, 1, ScrollList.Count) Then
            TomeSavesList c
            PlayClick
        End If
    End If
End Sub

Private Sub ShowButton(picBox As Object, x As Integer, y As Integer, Text As String, Down As Integer)
    Dim rc As Long
    If Down = True Then
        rc = BitBlt(picBox.hdc, x, y, 90, 18, picMisc.hdc, 90, 0, SRCCOPY)
        ShowText picBox, x + 2, y + 4, 90, 18, bdFontElixirWhite, Text, True, False
    Else
        rc = BitBlt(picBox.hdc, x, y, 90, 18, picMisc.hdc, 0, 0, SRCCOPY)
        ShowText picBox, x, y + 2, 90, 18, bdFontElixirWhite, Text, True, False
    End If
End Sub

Private Function ScrollBarClick(AtX As Integer, AtY As Integer, ButtonDown As Integer, _
    picBox As PictureBox, x As Integer, y As Integer, Height As Integer, _
    Index As Integer, Count As Integer, ScrollSize As Integer) As Integer
    Dim ThumbY As Integer
    ' Find scroll thumb position (distance in pixels down from scroll top button)
    ThumbY = Int(((Height - 54) / Greatest(Count - ScrollSize - 1, 1)) * (Index - 1))
    ' Check where click
    If PointIn(AtX, AtY, x, y, 18, 18) And Index > 1 Then
        ' Scroll Up
        If ButtonDown = True Then
            ScrollBarShow picBox, x, y, Height, Index, Count - ScrollSize, 1
            picBox.Refresh
            ScrollBarClick = False
        Else
            Index = Index - 1
            PlayClick
            ScrollBarClick = True
        End If
    ElseIf PointIn(AtX, AtY, x, y + Height - 18, 18, 18) And Index < Count - ScrollSize Then
        ' Scroll Down
        If ButtonDown = True Then
            ScrollBarShow picBox, x, y, Height, Index, Count - ScrollSize, 2
            picBox.Refresh
            ScrollBarClick = False
        Else
            Index = Index + 1
            PlayClick
            ScrollBarClick = True
        End If
    ElseIf PointIn(AtX, AtY, x, y + 18, 18, ThumbY) And ButtonDown And Index > 1 Then
        ' Big Scroll Up
        Index = Greatest(Index - ScrollSize, 1)
        PlayClick
        ScrollBarClick = True
    ElseIf PointIn(AtX, AtY, x, y + 36 + ThumbY, 18, Height - ThumbY - 54) And ButtonDown And Index < Count - ScrollSize Then
        ' Big Scroll Down
        Index = Least(Index + ScrollSize, Count - ScrollSize)
        PlayClick
        ScrollBarClick = True
    End If
End Function

Private Function ScrollBarShow(picBox As PictureBox, x As Integer, y As Integer, _
    Height As Integer, Index As Integer, Count As Integer, ButtonDown As Integer) As Integer
    ' ButtonDown = 1 for top scroll, ButtonDown = 2 for bottom scroll, 0 is no scroll
    Dim rc As Long, ThumbY As Integer
    ' Show top and bottom scroll buttons
    Select Case ButtonDown
        Case 0  ' No Scroll
            rc = BitBlt(picBox.hdc, x, y, 18, 18, picMisc.hdc, 72, 18, SRCCOPY)
            rc = BitBlt(picBox.hdc, x, y + Height - 18, 18, 18, picMisc.hdc, 36, 18, SRCCOPY)
        Case 1  ' Scroll Up
            rc = BitBlt(picBox.hdc, x, y, 18, 18, picMisc.hdc, 90, 18, SRCCOPY)
            rc = BitBlt(picBox.hdc, x, y + Height - 18, 18, 18, picMisc.hdc, 36, 18, SRCCOPY)
        Case 2  ' Scroll Down
            rc = BitBlt(picBox.hdc, x, y, 18, 18, picMisc.hdc, 72, 18, SRCCOPY)
            rc = BitBlt(picBox.hdc, x, y + Height - 18, 18, 18, picMisc.hdc, 54, 18, SRCCOPY)
    End Select
    ' Position Thumb Button
    ThumbY = Int(((Height - 54) / Greatest(Count - 1, 1)) * (Index - 1))
    ScrollBarShow = y + 18 + ThumbY
    rc = BitBlt(picBox.hdc, x, ScrollBarShow, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
End Function

Private Function ShowText(picBox As Object, ByVal x As Integer, ByVal y As Integer, _
    ByVal Width As Integer, ByVal Height As Integer, _
    FontNum As Integer, Text As String, Center As Integer, ReturnRows As Integer) As Integer
    
    ' IF Center = True (-1), then Center Text
    ' IF Center = False (0), then Left Justify Text
    ' IF Center = 1, the Right Justify Text
    Dim PosX As Integer, PosY As Integer, LastSpace As Integer, LastPixels As Integer
    Dim FontTop As Integer, FontMask As Integer, FontSpace As Integer, FontHeight As Integer, FontIndex As Integer, FontLine As Integer
    Dim TextPos As Integer, TextLen As Integer, TextPixels As Integer
    
    Dim c As Integer, n As Integer
    Dim rc As Long
    ' Set up Font
    Select Case FontNum
        Case bdFontSmallWhite
            FontIndex = 0: FontTop = 0: FontMask = 20: FontSpace = 6: FontHeight = 10: FontLine = 1
        Case bdFontNoxiousWhite
            FontIndex = 1: FontTop = 40: FontMask = 208: FontSpace = 6: FontHeight = 14: FontLine = 2
        Case bdFontNoxiousGold
            FontIndex = 1: FontTop = 82: FontMask = 208: FontSpace = 6: FontHeight = 14: FontLine = 2
        Case bdFontNoxiousGrey
            FontIndex = 1: FontTop = 124: FontMask = 208: FontSpace = 6: FontHeight = 14: FontLine = 2
        Case bdFontNoxiousBlack
            FontIndex = 1: FontTop = 166: FontMask = 208: FontSpace = 6: FontHeight = 14: FontLine = 2
        Case bdFontElixirWhite
            FontIndex = 2: FontTop = 250: FontMask = 362: FontSpace = 8: FontHeight = 14: FontLine = 2
        Case bdFontElixirGold
            FontIndex = 2: FontTop = 278: FontMask = 362: FontSpace = 8: FontHeight = 14: FontLine = 2
        Case bdFontElixirGrey
            FontIndex = 2: FontTop = 306: FontMask = 362: FontSpace = 8: FontHeight = 14: FontLine = 2
        Case bdFontElixirBlack
            FontIndex = 2: FontTop = 334: FontMask = 362: FontSpace = 8: FontHeight = 14: FontLine = 2
        Case bdFontLargeWhite
            FontIndex = 3: FontTop = 390: FontMask = 408: FontSpace = 17: FontHeight = 18: FontLine = 2
    End Select
    ' Initialize positions
    TextLen = LenStr(Text): TextPos = 1: PosX = x: PosY = y
    ' Loop until reach end of Text
    Do Until TextPos > TextLen Or PosY > y + Height
        ' Length of Next Line (in Pixels)
        TextPixels = 0: c = TextPos: LastSpace = TextPos
        Do
            If c > TextLen Then
                LastSpace = c
                LastPixels = TextPixels
                Exit Do
            End If
            n = Least(Asc(Mid(Text, c, 1)) - 33, 89)
            If n = 59 Then
                TextPixels = TextPixels + 18
            ElseIf n > -1 Then
                TextPixels = TextPixels + aW(FontIndex, n)
            Else
                LastSpace = c
                LastPixels = TextPixels
                TextPixels = TextPixels + FontSpace
            End If
            c = c + 1
        Loop Until (TextPixels > Width Or n = -20)
        ' If centering, then adjust PosX
        If Center = True Then
            PosX = PosX + (Width - LastPixels) / 2
        ElseIf Center = 1 Then
            PosX = PosX + (Width - LastPixels)
        End If
        ' Print Next Line
        For c = TextPos To LastSpace - 1
            n = Asc(Mid(Text, c, 1)) - 33
            If n = 59 Then  ' Special Box as back slash
                rc = BitBlt(picBox.hdc, PosX + 2, PosY - 1, 16, 16, picMisc.hdc, 1, 19, SRCCOPY)
                PosX = PosX + 18
            ElseIf n > -1 And n < 90 Then
                rc = BitBlt(picBox.hdc, PosX, PosY, aW(FontIndex, n), FontHeight, _
                    picFonts.hdc, aX(FontIndex, n), aY(FontIndex, n) + FontMask, SRCAND)
                rc = BitBlt(picBox.hdc, PosX, PosY, aW(FontIndex, n), FontHeight, _
                    picFonts.hdc, aX(FontIndex, n), aY(FontIndex, n) + FontTop, SRCPAINT)
                PosX = PosX + aW(FontIndex, n)
            Else
                PosX = PosX + FontSpace
            End If
        Next c
        ' Bump a space
        PosY = PosY + FontHeight + FontLine
        PosX = x
        TextPos = LastSpace + 1
    Loop
    If ReturnRows = True Then
        ShowText = PosY - y
    Else
        ShowText = TextLen - TextPos
    End If
End Function

Private Sub TomeSaveArea()
    Dim c As Integer
    Screen.MousePointer = 11
    ' Save Tome
    c = FreeFile
    Open App.Path & "\world\" & Tome.FileName For Binary As c
    Tome.SaveToFile c
    Close #c
    ' Save Area
    c = FreeFile
    Open App.Path & "\world\" & Area.FileName For Binary As c
    Area.Plot.SaveToFile c
    Close #c
    Screen.MousePointer = 0
End Sub

Private Sub TomeSave(SaveAsNew As Integer)
    Dim FileName As String, c As Integer, rc As Long, PathName As String
    Screen.MousePointer = 11
    ' Setup an image of the Map
    picTmp.Cls: picTmp.Width = 220: picTmp.Height = 165
    rc = SetStretchBltMode(picTmp.hdc, 3)
    rc = StretchBlt(picTmp.hdc, 0, 0, 220, 165, picMap.hdc, 0, 0, picBox.Width, picBox.Height, SRCCOPY)
    ' Save Area
    TomeSaveArea
    ' Save as new folder or over existing
    If SaveAsNew = True Then
        PathName = App.Path & "\world\save" & Format(TomeSavePos)
        MkDir PathName
    Else
        PathName = TomeSavePathName
        FileName = Dir(TomeSavePathName & "\*.*")
        Do Until FileName = ""
            Kill TomeSavePathName & "\" & FileName
            FileName = Dir
        Loop
    End If
    ' Save screen shot
    SavePicture picTmp.Image, PathName & "\screen.bmp"
    ' Save description
    c = FreeFile
    Open PathName & "\name.dat" For Binary As c
    Put c, , Len(CreateNameNew)
    Put c, , CreateNameNew
    Close #c
    ' Copy all files from \world directory
    FileName = Dir(App.Path & "\world\" & Mid(Tome.FileName, 1, Len(Tome.FileName) - 4) & "*.*")
    Do Until FileName = ""
        FileCopy App.Path & "\world\" & FileName, PathName & "\" & FileName
        FileName = Dir
    Loop
    Screen.MousePointer = 0
    DialogDM "Tome saved."
End Sub

Private Sub TomeRestore(FromDir As String)
    Dim FileName As String, c As Integer
    ' End current Combat (if any)
    If picGrid.Visible = True Then
        CombatEnd False
    End If
    ' Copy all the files from the Save to World
    FileName = Dir(FromDir & "\*.tom")
    Do Until FileName = ""
        FileCopy FromDir & "\" & FileName, App.Path & "\world\" & FileName
        FileName = Dir
    Loop
    FileName = Dir(FromDir & "\*.rsa")
    Do Until FileName = ""
        FileCopy FromDir & "\" & FileName, App.Path & "\world\" & FileName
        FileName = Dir
    Loop
    ' Clear current game
    GameClear
    ' Read in the new Tome
    FileName = Dir(FromDir & "\*.tom")
    If FileName <> "" Then
        c = FreeFile
        Open FromDir & "\" & FileName For Binary As c
        Set Tome = New Tome
        Tome.ReadFromFile c
        Tome.FileName = FileName
        Close #c
        ' Start the tome
        DialogDM "Game Restored."
        TomeStart Tome
    Else
        DialogDM "ERROR: I can't find the saved Tome file in " & FromDir & "."
    End If
End Sub

Private Sub TomeAddRoster(CreatureX As Creature)
    Dim c As Integer, CreatureZ As Creature
    ' Find new available unused index identifier
    c = 1
    For Each CreatureZ In TomeRoster
        If CreatureZ.Index >= c Then
            c = CreatureZ.Index + 1
        End If
    Next CreatureZ
    CreatureX.Index = c
    ' Find alphabetical spot in list
    For c = 1 To TomeRoster.Count
        If UCase(TomeRoster(c).Name) > UCase(CreatureX.Name) Then
            TomeRoster.Add Item:=CreatureX, Key:="X" & CreatureX.Index, Before:=c
            Exit For
        End If
    Next c
    If c > TomeRoster.Count Then
        TomeRoster.Add Item:=CreatureX, Key:="X" & CreatureX.Index
    End If
End Sub

Private Sub TomeLoadRoster()
    Dim CreatureX As Creature, CreatureZ As Creature
    Dim FileName As String
    Dim c As Integer, i As Integer, n As Integer
    Screen.MousePointer = 11
    FileName = Dir(App.Path & "\roster\*.rsc")
    Set TomeRoster = New Collection
    Do Until FileName = ""
        Set CreatureX = New Creature
        c = FreeFile
        Open App.Path & "\roster\" & FileName For Binary As c
        CreatureX.ReadFromFile c
        Close #c
        TomeAddRoster CreatureX
        FileName = Dir
    Loop
    ' Remove from Roster any Creature already in the Tome
    For Each CreatureX In Tome.Creatures
        For Each CreatureZ In TomeRoster
            If CreatureX.Name = CreatureZ.Name Then
                TomeRoster.Remove "X" & CreatureZ.Index
            End If
        Next CreatureZ
    Next CreatureX
    ' Set the top of the Roster
    TomeRosterTop = 1
    Screen.MousePointer = 0
End Sub

Private Sub TomeLoad()
    Dim FileName As String, c As Integer, i As Integer
    Dim TomeX As Tome, TomeZ As Tome, DirList As Collection, FactoidX As Factoid
    On Error GoTo ErrorHandler
    ' Start new listing of Tomes on disk
    Screen.MousePointer = 11
    ' Add default \tomes folder
    Set DirList = New Collection
    Set FactoidX = New Factoid
    FactoidX.Text = App.Path & "\tomes"
    i = i + 1
    FactoidX.Index = 0
    DirList.Add Item:=FactoidX, Key:="F" & FactoidX.Index
    ' Get list of directories where Tomes could be
    i = 0
    FileName = Dir(App.Path & "\tomes\*", vbDirectory)
    Do Until FileName = ""
        If FileName <> "." And FileName <> ".." Then
            Set FactoidX = New Factoid
            FactoidX.Text = App.Path & "\tomes\" & FileName
            i = i + 1
            FactoidX.Index = i
            DirList.Add Item:=FactoidX, Key:="F" & FactoidX.Index
        End If
        FileName = Dir
    Loop
    ' Now go find Tomes in those directories
    i = 0
    Set TomeList = New Collection
    For Each FactoidX In DirList
        FileName = Dir(FactoidX.Text & "\*.tom")
        Do Until FileName = ""
            ' Read the Tome file
            c = FreeFile
            Set TomeX = New Tome
            Open FactoidX.Text & "\" & FileName For Binary As c
            TomeX.ReadFromFileHeader c
            Close #c
            ' Set to directory and file name pulled, set to Not on Adventure
            TomeX.FullPath = FactoidX.Text
            TomeX.FileName = FileName
            TomeX.OnAdventure = False
            ' Index the Tome
            i = i + 1
            TomeX.Index = i
            ' Que the Tome into the List alphabetically
            For c = 1 To TomeList.Count
                If TomeList(c).Name > TomeX.Name Then
                    TomeList.Add Item:=TomeX, Key:="T" & TomeX.Index, Before:="T" & TomeList(c).Index
                    Exit For
                End If
            Next c
            If c > TomeList.Count Then
                TomeList.Add Item:=TomeX, Key:="T" & TomeX.Index
            End If
            FileName = Dir
        Loop
    Next FactoidX
    ' Check if Tomes exists in \World folder. If so, get correct OnAdventure indicator.
    For Each TomeX In TomeList
        FileName = Dir(App.Path & "\World\" & TomeX.FileName)
        If FileName <> "" Then
            TomeX.IsInPlay = True
            ' Read the Tome file
            c = FreeFile
            Set TomeZ = New Tome
            Open App.Path & "\World\" & FileName For Binary As c
            TomeZ.ReadFromFileHeader c
            Close #c
            TomeX.OnAdventure = TomeZ.OnAdventure
        End If
    Next TomeX
    ' Add Tome Wizard to top
    Set TomeX = New Tome
    i = i + 1
    TomeX.Name = "Create a new Tome"
    TomeX.Index = i
    If UberWizMaps.MapSketchs.Count > 0 Then
        UberWizMaps.MainMapIndex = 1
    End If
    If TomeList.Count > 0 Then
        TomeList.Add Item:=TomeX, Key:="T" & TomeX.Index, Before:=1
    Else
        TomeList.Add Item:=TomeX, Key:="T" & TomeX.Index
    End If
    ' Set to top
    TomeListTop = 1
    Screen.MousePointer = 0
    Exit Sub
ErrorHandler:
    Resume Next
End Sub

Private Sub CreatePCLoadWorlds()
    Dim c As Integer, i As Integer, k As Integer, n As Integer, rc As Integer, FileName As String
    Dim WorldCnt As Integer, WorldX As World, Text As String * 8192
    Dim Kingdoms As Integer, KingdomX As Kingdom, CreatureX
    Dim PictureFile As String, PictureX As Factoid
    Dim TomeFileName As String
    Screen.MousePointer = 11
    ' Fetch all Worlds *.ini files
    Set Worlds = New Collection
    WorldCnt = 0
    FileName = Dir(App.Path & "\roster\*.ini")
    Do Until FileName = ""
        FileName = App.Path & "\roster\" & FileName
        ' Create a new World
        Set WorldX = New World
        WorldCnt = WorldCnt + 1
        WorldX.Index = WorldCnt
        ' Fetch the WorldName from the *.ini file
        rc = GetPrivateProfileString("World", "Name", "Untitled", Text, 255, FileName)
        WorldX.Name = Left(Text, rc)
        ' Add the World to the collection Worlds
        Worlds.Add Item:=WorldX, Key:="W" & WorldX.Index
        ' Get the World's PictureFile name
        rc = GetPrivateProfileString("World", "PictureFile", "Untitled", Text, 255, FileName)
        WorldX.PictureFile = Left(Text, rc)
        ' Get the World's Tome name
        rc = GetPrivateProfileString("World", "Tome", "Untitled", Text, 255, FileName)
        WorldX.TomeName = Left(Text, rc)
        ' Read Tome
        Set WorldX.Tome = New Tome
        c = FreeFile
        Open App.Path & "\roster\" & WorldX.TomeName For Binary As c
        WorldX.Tome.ReadFromFile c
        Close #c
        ' Get Kingdoms in the World
        Kingdoms = GetPrivateProfileInt("World", "Kingdoms", 0, FileName)
        For c = 1 To Kingdoms
            ' Create a new Kingdom
            Set KingdomX = WorldX.AddKingdom
            ' Get the Kingdom Name
            rc = GetPrivateProfileString("Kingdom" & c, "Name", "Untitled", Text, 255, FileName)
            KingdomX.Name = Left(Text, rc)
            ' Map coordinates
            rc = GetPrivateProfileString("Kingdom" & c, "Location", "0", Text, 255, FileName)
            Text = Left(Text, rc) & ","
            i = InStr(1, Text, ","): k = 0: n = 0
            Do While i > 0
                Select Case n
                    Case 0  ' Left
                        KingdomX.Left = Mid(Text, k + 1, i - k - 1)
                    Case 1  ' Top
                        KingdomX.Top = Mid(Text, k + 1, i - k - 1)
                    Case 2  ' Width
                        KingdomX.Width = Mid(Text, k + 1, i - k - 1)
                    Case 3  ' Height
                        KingdomX.Height = Mid(Text, k + 1, i - k - 1)
                End Select
                k = i
                i = InStr(k + 1, Text, ",")
                n = n + 1
            Loop
            ' Get Kingdom Creature Template Name
            rc = GetPrivateProfileString("Kingdom" & c, "Template", "", Text, 1024, FileName)
            ' Find the template in the Tome
            Set KingdomX.Template = New Creature
            For Each CreatureX In WorldX.Tome.Creatures
                If CreatureX.Name = Left(Text, rc) Then
                    Set KingdomX.Template = CreatureX
                    Exit For
                End If
            Next CreatureX
            ' Get PictureFile names (parse up into text)
            rc = GetPrivateProfileString("Kingdom" & c, "PictureFiles", "", Text, 8192, FileName)
            Text = Left(Text, rc) & ","
            i = InStr(1, Text, ",")
            k = 0
            Do While i > 0
                Set PictureX = KingdomX.AddPictureFile
                PictureX.Text = Mid(Text, k + 1, i - k - 1)
                k = i
                i = InStr(k + 1, Text, ",")
            Loop
            ' Get NameSet Index
            rc = GetPrivateProfileString("Kingdom" & c, "NameSet", "", Text, 8, FileName)
            KingdomX.NameSet = CInt(Text)
        Next c
        FileName = Dir
    Loop
    Set WorldNow = Worlds(1)
    ScrollTop = 1
    Screen.MousePointer = 0
End Sub

Private Sub CreatePCKingdom(Index As Integer)
    Dim c As Integer, n As Integer, rc As Long
    TomeAction = bdCreatePCKingdom
    ' Show current Kingdom viewing
    Set KingdomNow = WorldNow.Kingdoms(Index)
    Set CreatureNow = KingdomNow.Template
    KingdomIndex = Index
    ' Show the Map
    picTomeNew.Cls
    rc = BitBlt(picTomeNew.hdc, 20, 63, 254, 265, _
        picTmp.hdc, Least(KingdomNow.Left, picTmp.ScaleWidth - 254), Least(KingdomNow.Top, picTmp.ScaleHeight - 265), SRCCOPY)
    ' Show the Name
    ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, "Where do you come from?", True, False
    ShowText picTomeNew, 19, 45, 273, 14, bdFontElixirWhite, WorldNow.Name, True, False
    ShowText picTomeNew, 332, 48, 217, 15, bdFontElixirBlack, KingdomNow.Name, True, False
    ShowText picTomeNew, 328, 108, 220, 190, bdFontNoxiousBlack, CreatureNow.Comments, False, False
    ' Show basic stats
    ShowText picTomeNew, 324, 84, 68, 14, bdFontNoxiousBlack, "Str " & CreatureNow.Strength, True, False
    ShowText picTomeNew, 409, 76, 68, 14, bdFontNoxiousBlack, "Int " & CreatureNow.Will, True, False
    ShowText picTomeNew, 486, 84, 68, 14, bdFontNoxiousBlack, "Agl " & CreatureNow.Agility, True, False
    ShowText picTomeNew, 328, 308, 220, 14, bdFontNoxiousBlack, "Health " & CreatureNow.HPNow & " (" & 100 * Int(Greatest(CreatureNow.HPNow, 0) / Greatest(CreatureNow.HPMax, 1)) & "%)", True, False
    ShowText picTomeNew, 328, 328, 220, 14, bdFontNoxiousBlack, "Defense " & CreatureNow.Defense, True, False
    ' Set up buttons
    ShowButton picTomeNew, 62, 331, "Back", False
    ShowButton picTomeNew, 158, 331, "More", False
    ShowButton picTomeNew, 380, 364, "Cancel", False
    ShowButton picTomeNew, 476, 364, "Next", False
    ' Refresh the screen
    picTomeNew.Top = (frmMain.ScaleHeight - picTomeNew.ScaleHeight) / 2
    picTomeNew.Left = (frmMain.ScaleWidth - picTomeNew.ScaleWidth) / 2
    picTomeNew.Refresh
    picTomeNew.ZOrder 0
    picTomeNew.Visible = True
End Sub

Private Sub CreatePCPicture(Index As Integer)
    Dim c As Integer, n As Integer, PictureFileX As Factoid
    Dim rc As Long, Size As Double, Width As Integer, Height As Integer
    Dim x As Integer, y As Integer
    Dim bmMons As BITMAPINFO, hMemMons As Long
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, TransparentRGB As Long

    Screen.MousePointer = 11
    TomeAction = bdCreatePCPicture
    CreatePictureIndex = Index
    picTomeNew.Cls
    ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, "What do you look like?", True, False
    ShowText picTomeNew, 19, 45, 273, 14, bdFontElixirWhite, "Available Portraits", True, False
    ' Show Kingdom Name
    ShowText picTomeNew, 332, 48, 217, 15, bdFontElixirBlack, CreatureNow.Name, True, False
    ' Show basic stats
    ShowText picTomeNew, 324, 84, 68, 14, bdFontNoxiousBlack, "Str " & CreatureNow.Strength, True, False
    ShowText picTomeNew, 409, 76, 68, 14, bdFontNoxiousBlack, "Int " & CreatureNow.Will, True, False
    ShowText picTomeNew, 486, 84, 68, 14, bdFontNoxiousBlack, "Agl " & CreatureNow.Agility, True, False
    ShowText picTomeNew, 328, 308, 220, 14, bdFontNoxiousBlack, "Health " & CreatureNow.HPNow & " (" & 100 * Int(Greatest(CreatureNow.HPNow, 0) / Greatest(CreatureNow.HPMax, 1)) & "%)", True, False
    ShowText picTomeNew, 328, 328, 220, 14, bdFontNoxiousBlack, "Defense " & CreatureNow.Defense, True, False
    ' Show Male/Female
    If CreatureNow.Male = True Then
        rc = BitBlt(picTomeNew.hdc, 52, 331, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
        rc = BitBlt(picTomeNew.hdc, 166, 331, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
    Else
        rc = BitBlt(picTomeNew.hdc, 52, 331, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
        rc = BitBlt(picTomeNew.hdc, 166, 331, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
    End If
    ShowText picTomeNew, 70, 331, 64, 14, bdFontElixirWhite, "Male", True, False
    ShowText picTomeNew, 186, 331, 80, 14, bdFontElixirWhite, "Female", True, False
    ' Show pictures
    For c = 1 To Least(KingdomNow.PictureFiles.Count, 9)
        CreatureNow.PictureFile = BreakText(KingdomNow.PictureFiles(c).Text, 1)
        If IsNumeric(BreakText(KingdomNow.PictureFiles(c).Text, 2)) Then
            CreatureNow.FaceLeft = BreakText(KingdomNow.PictureFiles(c).Text, 2)
        End If
        If IsNumeric(BreakText(KingdomNow.PictureFiles(c).Text, 3)) Then
            CreatureNow.FaceTop = BreakText(KingdomNow.PictureFiles(c).Text, 3)
        End If
        LoadCreaturePic CreatureNow
        ' Load and show picture
        rc = BitBlt(picTomeNew.hdc, 25 + (n Mod 3) * 84, Int(n / 3) * 86 + 70, 71, 80, _
            picMisc.hdc, 0, 36, SRCCOPY)
        rc = BitBlt(picTomeNew.hdc, 28 + (n Mod 3) * 84, Int(n / 3) * 86 + 73, 66, 76, _
            picFaces.hdc, bdFaceMin + CreatureNow.Pic * 66, 0, SRCCOPY)
        ' Show selector
        If c = CreatePictureIndex Then
            rc = BitBlt(picTomeNew.hdc, 28 + (n Mod 3) * 84, Int(n / 3) * 86 + 73, 66, 76, picFaces.hdc, bdFaceSelect + 66, 0, SRCAND)
            rc = BitBlt(picTomeNew.hdc, 28 + (n Mod 3) * 84, Int(n / 3) * 86 + 73, 66, 76, picFaces.hdc, bdFaceSelect, 0, SRCPAINT)
        End If
        n = n + 1
    Next c
    ' Load Clean Creature Picture (full size miniature)
    CreatureNow.PictureFile = BreakText(KingdomNow.PictureFiles(Index).Text, 1)
    If IsNumeric(BreakText(KingdomNow.PictureFiles(Index).Text, 2)) Then
        CreatureNow.FaceLeft = BreakText(KingdomNow.PictureFiles(Index).Text, 2)
    End If
    If IsNumeric(BreakText(KingdomNow.PictureFiles(Index).Text, 3)) Then
        CreatureNow.FaceTop = BreakText(KingdomNow.PictureFiles(Index).Text, 3)
    End If
    ReadBitmapFile App.Path & "\data\graphics\creatures\" & CreatureNow.PictureFile, bmMons, hMemMons, TransparentRGB
    ' Make a copy of the current palette for the picture
    bmBlack = bmMons
    ' Then change Pure Blue to Pure Black
    ChangeColor bmBlack, TransparentRGB, 0, 0, 0
    MakeMask bmMons, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemMons)
    Width = bmMons.bmiHeader.biWidth
    Height = bmMons.bmiHeader.biHeight
    Size = 1
    If Width > 175 Or Height > 175 Then
        Size = 175 / Width
        If Height * Size > 175 Then
            Size = 175 / Height
        End If
    End If
    x = 336 + (200 - Width * Size) / 2: y = 104 + (188 - Height * Size) / 2
    rc = SetStretchBltMode(picTomeNew.hdc, 3)
    rc = StretchDIBits(picTomeNew.hdc, x, y, Width * Size, Height * Size, 0, 0, Width, Height, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCAND)
    rc = StretchDIBits(picTomeNew.hdc, x, y, Width * Size, Height * Size, 0, 0, Width, Height, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCPAINT)
    ' Release memory
    rc = GlobalUnlock(hMemMons)
    rc = GlobalFree(hMemMons)
    ' Set up buttons
    ShowButton picTomeNew, 380, 364, "Back", False
    ShowButton picTomeNew, 476, 364, "Next", False
    ' Refresh the screen
    picTomeNew.Refresh
    picTomeNew.ZOrder 0
    picTomeNew.Visible = True
    Screen.MousePointer = 0
End Sub

Private Sub CreatePCSkills(Index As Integer)
    Dim c As Integer, n As Integer, SkillPointsUsed As Integer, TriggerX As Trigger
    Dim Found As Integer
    Dim rc As Long
    TomeAction = bdCreatePCSkills
    CreateSkillsIndex = Index
    picTomeNew.Cls
    ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, "What skills do you have?", True, False
    ShowText picTomeNew, 32, 45, 156, 14, bdFontElixirWhite, KingdomNow.Name & " Skills", False, False
    ShowText picTomeNew, 217, 45, 50, 14, bdFontElixirWhite, "Cost", True, False
    ' Total up cost of Skills picked
    SkillPointsUsed = 0
    For c = 1 To KingdomNow.Skills.Count
        If KingdomNow.Skills(c).TempSkill > 0 Then
            SkillPointsUsed = SkillPointsUsed + KingdomNow.Skills(c).TempSkill
        End If
    Next c
    ' List available and selected skills
    n = 0: Found = False
    For c = ScrollTop To Least(ScrollTop + 9, KingdomNow.Skills.Count)
        ' Show clicked if chosen for Creature
        If KingdomNow.Skills(c).TempSkill > 0 Then
            rc = BitBlt(picTomeNew.hdc, 26, 73 + n * 25, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
        Else
            rc = BitBlt(picTomeNew.hdc, 26, 73 + n * 25, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
        End If
        ' Show Skill text
        If c = Index Then
            ShowText picTomeNew, 53, 76 + n * 25, 156, 14, bdFontNoxiousGold, KingdomNow.Skills(c).Name, False, False
            ShowText picTomeNew, 217, 76 + n * 25, 50, 14, bdFontNoxiousGold, KingdomNow.Skills(c).Turns, True, False
        Else
            ShowText picTomeNew, 53, 76 + n * 25, 156, 14, bdFontNoxiousWhite, KingdomNow.Skills(c).Name, False, False
            ShowText picTomeNew, 217, 76 + n * 25, 50, 14, bdFontNoxiousWhite, KingdomNow.Skills(c).Turns, True, False
        End If
        n = n + 1
    Next c
    ' Show clicked Skill description
    If Index > 0 And Index <= KingdomNow.Skills.Count Then
        ShowText picTomeNew, 332, 48, 217, 15, bdFontElixirBlack, KingdomNow.Skills(Index).Name, True, False
        ShowText picTomeNew, 328, 80, 220, 190, bdFontNoxiousBlack, KingdomNow.Skills(Index).Comments, False, False
    End If
    ' Show Skill Points Left
    ShowText picTomeNew, 32, 332, 232, 15, bdFontElixirWhite, "Skill Points " & CreatureNow.SkillPoints - SkillPointsUsed, True, False
    ' Set up buttons
    ScrollBarShow picTomeNew, 276, 62, 267, ScrollTop, KingdomNow.Skills.Count - 9, 0
    ShowButton picTomeNew, 380, 364, "Back", False
    ShowButton picTomeNew, 476, 364, "Next", False
    ' Refresh the screen
    picTomeNew.Refresh
    picTomeNew.ZOrder 0
    picTomeNew.Visible = True
End Sub

Private Sub CreatePCNameEnter(KeyAscii As Integer)
    Select Case KeyAscii
        Case vbKeyBack, vbKeyLeft  ' BackSpace
            If Len(CreateNameNew) > 0 Then
                CreateNameNew = Left(CreateNameNew, Len(CreateNameNew) - 1)
            End If
        Case 32 ' Space
            If Len(CreateNameNew) < 20 Then
                CreateNameNew = CreateNameNew & " "
            End If
        Case 48 To 57, 65 To 90, 97 To 122
            If Len(CreateNameNew) < 20 Then
                CreateNameNew = CreateNameNew & Chr(KeyAscii)
            End If
    End Select
    picCreateName.Cls
    ShowText picCreateName, 6, 7, picCreateName.Width - 12, 14, bdFontElixirWhite, CreateNameNew & "\", False, False
    picCreateName.SetFocus
End Sub

Private Sub CreatePCName(Index As Integer)
    Dim c As Integer, n As Integer
    Dim rc As Long, Size As Double, Width As Integer, Height As Integer
    Dim x As Integer, y As Integer
    Dim bmMons As BITMAPINFO, hMemMons As Long
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, TransparentRGB As Long

    TomeAction = bdCreatePCName
    CreateNameIndex = Index
    picTomeNew.Cls
    ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, "Name and Save your character", True, False
    ShowText picTomeNew, 19, 45, 273, 14, bdFontElixirWhite, "Suggested Names", True, False
    ShowText picTomeNew, 332, 48, 217, 15, bdFontElixirBlack, CreatureNow.Name, True, False
    ' List Suggested Names
    For c = 0 To 11
        If c = Index Then
            ShowText picTomeNew, 24, 68 + c * 22, 245, 22, bdFontNoxiousGold, KingdomNames(c), True, False
        Else
            ShowText picTomeNew, 24, 68 + c * 22, 245, 22, bdFontNoxiousWhite, KingdomNames(c), True, False
        End If
    Next c
    ' Show basic stats
    ShowText picTomeNew, 324, 84, 68, 14, bdFontNoxiousBlack, "Str " & CreatureNow.Strength, True, False
    ShowText picTomeNew, 409, 76, 68, 14, bdFontNoxiousBlack, "Int " & CreatureNow.Will, True, False
    ShowText picTomeNew, 486, 84, 68, 14, bdFontNoxiousBlack, "Agl " & CreatureNow.Agility, True, False
    ShowText picTomeNew, 328, 308, 220, 14, bdFontNoxiousBlack, "Health " & CreatureNow.HPNow & " (" & 100 * Int(Greatest(CreatureNow.HPNow, 0) / Greatest(CreatureNow.HPMax, 1)) & "%)", True, False
    ShowText picTomeNew, 328, 328, 220, 14, bdFontNoxiousBlack, "Defense " & CreatureNow.Defense, True, False
    ' Load Clean Creature Picture
    ReadBitmapFile App.Path & "\data\graphics\creatures\" & CreatureNow.PictureFile, bmMons, hMemMons, TransparentRGB
    ' Make a copy of the current palette for the picture
    bmBlack = bmMons
    ' Then change Pure Blue to Pure Black
    ChangeColor bmBlack, TransparentRGB, 0, 0, 0
    MakeMask bmMons, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemMons)
    Width = bmMons.bmiHeader.biWidth
    Height = bmMons.bmiHeader.biHeight
    Size = 1
    If Width > 175 Or Height > 175 Then
        Size = 175 / Width
        If Height * Size > 175 Then
            Size = 175 / Height
        End If
    End If
    x = 336 + (200 - Width * Size) / 2: y = 104 + (188 - Height * Size) / 2
    rc = SetStretchBltMode(picTomeNew.hdc, 3)
    rc = StretchDIBits(picTomeNew.hdc, x, y, _
        Width * Size, Height * Size, 0, 0, Width, Height, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCAND)
    rc = StretchDIBits(picTomeNew.hdc, x, y, _
        Width * Size, Height * Size, 0, 0, Width, Height, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCPAINT)
    ' Release memory
    rc = GlobalUnlock(hMemMons)
    rc = GlobalFree(hMemMons)
    ' Set up buttons
    ShowButton picTomeNew, 380, 364, "Back", False
    ShowButton picTomeNew, 476, 364, "Save", False
    ' Refresh the screen
    CreatePCNameEnter 0
    picTomeNew.Refresh
    picTomeNew.ZOrder 0
    picTomeNew.Visible = True
End Sub

Private Sub CreatePCPickKingdom(AtX As Integer, AtY As Integer)
    Dim c As Integer, rc As Long
    Dim KingdomX As Kingdom
    For c = 1 To WorldNow.Kingdoms.Count
        Set KingdomX = WorldNow.Kingdoms(c)
        If PointIn(AtX, AtY, KingdomX.Left, KingdomX.Top, KingdomX.Width, KingdomX.Height) Then
            Exit For
        End If
    Next c
    If c <= WorldNow.Kingdoms.Count Then
        PlayClick
        CreatePCKingdom c
    End If
End Sub

Private Sub CreatePCSave()
    Dim FileName As String, c As Integer, NoFail As Integer
    Dim CreatureX As Creature, TriggerX As Trigger
    On Error GoTo ErrorHandler
    Screen.MousePointer = 11
    Set CreatureX = New Creature
    CreatureX.Copy CreatureNow
    c = 0
    For Each TriggerX In CreatureX.Triggers
        If TriggerX.TempSkill = 0 And TriggerX.TriggerType <> bdPostNewCharacter Then
            CreatureX.RemoveTrigger "T" & TriggerX.Index
        Else
            c = c + TriggerX.TempSkill
        End If
    Next TriggerX
    ' Fire Post-NewCharacter Triggers
    Set CreatureNow = CreatureX
    NoFail = FireTriggers(CreatureX, bdPostNewCharacter)
    For Each TriggerX In CreatureX.Triggers
        Set CreatureNow = CreatureX
        NoFail = FireTriggers(TriggerX, bdPostNewCharacter)
    Next TriggerX
    CreatureX.SkillPoints = CreatureX.SkillPoints - c
    CreatureX.Name = Proper(CreateNameNew)
    CreatureX.FaceTop = CreatureNow.FaceTop
    CreatureX.FaceLeft = CreatureNow.FaceLeft
    On Error Resume Next
    FileName = App.Path & "\roster\" & CreatureX.Name & ".rsc"
    c = FreeFile
    Kill FileName
    Open FileName For Binary As c
    CreatureX.SaveToFile c
    Close #c
    Screen.MousePointer = 0
    Exit Sub
ErrorHandler:
    Resume Next
End Sub

Private Sub CreatePCClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer, n As Integer, k As Integer, rc As Long
    Dim TriggerX As Trigger, KingdomX As Kingdom
    If PointIn(AtX, AtY, 380, 364, 90, 18) Then
        ' Cancel/Back
        If ButtonDown Then
            If TomeAction = bdCreatePCKingdom Then
                ShowButton picTomeNew, 380, 364, "Cancel", True
            Else
                ShowButton picTomeNew, 380, 364, "Back", True
            End If
            picTomeNew.Refresh
        Else
            PlayClick
            If TomeAction = bdCreatePCKingdom Then
                ShowButton picTomeNew, 380, 364, "Cancel", False
            Else
                ShowButton picTomeNew, 380, 364, "Back", False
            End If
            Select Case TomeAction
                Case bdCreatePCKingdom
                    picTomeNew.Refresh
                    ' Either return to Gather or Main Menu
                    If CreatePCReturn = True Then
                        TomeGatherList
                    Else
                        picTomeNew.Visible = False
                    End If
                Case bdCreatePCSkills
                    ' Clear the Skills
                    For Each TriggerX In KingdomNow.Skills
                        TriggerX.TempSkill = 0
                    Next TriggerX
                    CreatePCKingdom KingdomIndex
                Case bdCreatePCPicture
                    CreatureNow.Male = True
                    CreatePCSkills 1
                Case bdCreatePCName
                    picCreateName.Visible = False
                    CreatePCPicture CreatePictureIndex
            End Select
            picTomeNew.Refresh
        End If
    ElseIf PointIn(AtX, AtY, 476, 364, 90, 18) Then
        ' Next
        If ButtonDown Then
            If TomeAction = bdCreatePCName Then
                ShowButton picTomeNew, 476, 364, "Save", True
            Else
                ShowButton picTomeNew, 476, 364, "Next", True
            End If
            picTomeNew.Refresh
        Else
            If TomeAction = bdCreatePCName Then
                ShowButton picTomeNew, 476, 364, "Save", False
            Else
                ShowButton picTomeNew, 476, 364, "Next", False
            End If
            picTomeNew.Refresh
            PlayClick
            Select Case TomeAction
                Case bdCreatePCKingdom
                    ScrollTop = 1
                    CreatePCSkills 1
                Case bdCreatePCSkills
                    CreatePCPicture 1
                Case bdCreatePCPicture
                    For c = 0 To 11
                        KingdomNames(c) = MakeCreatureName(KingdomNow.NameSet)
                    Next c
                    CreateNameNew = KingdomNames(0)
                    picCreateName.Visible = True
                    CreatePCName 0
                    CreatePCNameEnter 0
                Case bdCreatePCName
                    ' Save Creature
                    CreatePCSave
                    ' Clear Skills
                    For Each TriggerX In KingdomNow.Skills
                        TriggerX.TempSkill = 0
                    Next TriggerX
                    ' Either return to Gather or Main Menu
                    picCreateName.Visible = False
                    If CreatePCReturn = True Then
                        ' Reload the Roster
                        TomeLoadRoster
                        TomeGatherList
                    Else
                        picTomeNew.Visible = False
                    End If
            End Select
        End If
    ElseIf PointIn(AtX, AtY, 62, 331, 90, 18) And TomeAction = bdCreatePCKingdom Then
        ' Back Kingdoms
        If ButtonDown Then
            ShowButton picTomeNew, 62, 331, "Back", True
            picTomeNew.Refresh
        Else
            PlayClick
            ShowButton picTomeNew, 62, 331, "Back", False
            picTomeNew.Refresh
            KingdomIndex = LoopNumber(1, WorldNow.Kingdoms.Count, KingdomIndex, -1)
            Set KingdomX = WorldNow.Kingdoms(KingdomIndex)
            CreatePCKingdom KingdomIndex
        End If
    ElseIf PointIn(AtX, AtY, 158, 331, 90, 18) And TomeAction = bdCreatePCKingdom Then
        ' More Kingdoms
        If ButtonDown Then
            ShowButton picTomeNew, 158, 331, "More", True
            picTomeNew.Refresh
        Else
            PlayClick
            ShowButton picTomeNew, 158, 331, "More", False
            picTomeNew.Refresh
            KingdomIndex = LoopNumber(1, WorldNow.Kingdoms.Count, KingdomIndex, 1)
            Set KingdomX = WorldNow.Kingdoms(KingdomIndex)
            CreatePCKingdom KingdomIndex
        End If
    ElseIf PointIn(AtX, AtY, 52, 331, 82, 18) And TomeAction = bdCreatePCPicture And ButtonDown = True Then
        ' Male
        CreatureNow.Male = True
        CreatePCPicture CreatePictureIndex
        PlayClick
    ElseIf PointIn(AtX, AtY, 166, 331, 98, 18) And TomeAction = bdCreatePCPicture And ButtonDown = True Then
        ' Female
        CreatureNow.Male = False
        CreatePCPicture CreatePictureIndex
        PlayClick
    ElseIf PointIn(AtX, AtY, 25, 70, 272, 271) And TomeAction = bdCreatePCPicture And ButtonDown = True Then
        ' Choose Picture
        CreatePCPicture Least(Int((AtX - 25) / 84) + Int((AtY - 70) / 86) * 3 + 1, KingdomNow.PictureFiles.Count)
        PlayClick
    ElseIf PointIn(AtX, AtY, 24, 68, 245, 260) And TomeAction = bdCreatePCName And ButtonDown = False Then
        ' Select Name from List
        c = Int((AtY - 68) / 22)
        If IsBetween(c, 0, 11) Then
            CreateNameNew = KingdomNames(c)
            CreatePCName c
            PlayClick
        End If
    ElseIf PointIn(AtX, AtY, 276, 62, 18, 267) And TomeAction = bdCreatePCSkills Then
        ' ScrollBar Click
        If ScrollBarClick(AtX, AtY, ButtonDown, picTomeNew, 276, 62, 267, ScrollTop, KingdomNow.Skills.Count, 9) = True Then
            CreatePCSkills CreateSkillsIndex
        End If
    ElseIf PointIn(AtX, AtY, 26, 73, 18, 250) And TomeAction = bdCreatePCSkills And ButtonDown = True Then
        ' Select Skills (check box)
        c = Int((AtY - 73) / 25) + ScrollTop
        If c <= KingdomNow.Skills.Count Then
            If KingdomNow.Skills(c).TempSkill > 0 Then
                KingdomNow.Skills(c).TempSkill = 0
                PlayClick
            Else
                ' Count Total selected and total Skill Points Left
                For Each TriggerX In KingdomNow.Skills
                    If TriggerX.TempSkill > 0 Then
                        k = k + TriggerX.TempSkill
                    End If
                Next TriggerX
                ' Check for limits
                If CreatureNow.SkillPoints - k - KingdomNow.Skills(c).Turns > -1 Then
                    KingdomNow.Skills(c).TempSkill = KingdomNow.Skills(c).Turns
                    PlayClick
                Else
                    PlayClickPass
                End If
            End If
            CreatePCSkills c
        End If
    ElseIf PointIn(AtX, AtY, 53, 73, 276, 250) And TomeAction = bdCreatePCSkills And ButtonDown = True Then
        ' Describe Skills
        c = Int((AtY - 73) / 25) + ScrollTop
        If c <= KingdomNow.Skills.Count Then
            CreatePCSkills c
            PlayClick
        End If
    End If
End Sub

Private Sub CreatePCLoadMap(WorldX As World)
    Set picTmp.Picture = LoadPicture(App.Path & "\roster\" & WorldX.PictureFile)
End Sub

Private Sub JournalClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim rc As Long
    If PointIn(AtX, AtY, 268, 350, 90, 18) Then
        ' Done
        ShowButton picJournal, 268, 350, "Done", ButtonDown
        picJournal.Refresh
        If ButtonDown = False Then
            PlayClick
            picJournal.Visible = False
            picMap.SetFocus
        End If
    ElseIf PointIn(AtX, AtY, 36, 42, 102, 18) And ButtonDown = True Then
        ' Journal
        JournalMode = 0
        PlayClick
        JournalEntryLoad
        JournalShow
    ElseIf PointIn(AtX, AtY, 138, 42, 102, 18) And ButtonDown = True Then
        ' Quests
        JournalMode = 1
        PlayClick
        JournalQuestsLoad
        JournalShow
    ElseIf PointIn(AtX, AtY, 240, 42, 102, 18) And ButtonDown = True Then
        ' Map
        JournalMode = 2
        PlayClick
        JournalShow
    ElseIf PointIn(AtX, AtY, 317, 81, 18, 218) Then
        If ScrollBarClick(AtX, AtY, ButtonDown, picJournal, 317, 81, 218, JournalTop, JournalList.Count + 1, 1) = True Then
            JournalShow
        End If
    End If
End Sub

Public Sub JournalShow()
    Dim rc As Long, c As Integer
    picJournal.Cls
    ShowText picJournal, 0, 12, picJournal.Width, 14, bdFontElixirWhite, "Journal Entries", True, False
    For c = 0 To 2
        If c = JournalMode Then
            rc = BitBlt(picJournal.hdc, 48 + c * 102, 42, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
        Else
            rc = BitBlt(picJournal.hdc, 48 + c * 102, 42, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
        End If
    Next c
    ShowText picJournal, 72, 45, 102, 14, bdFontNoxiousBlack, "Journal", False, False
    ShowText picJournal, 174, 45, 102, 14, bdFontNoxiousBlack, "Quests", False, False
    ShowText picJournal, 274, 45, 102, 14, bdFontNoxiousBlack, "Map", False, False
    ShowButton picJournal, 268, 350, "Done", False
    ' Show stuff
    Select Case JournalMode
        Case 1  ' Quests
            picMicroBox.Visible = False
            ShowText picJournal, 36, 81, 276, 28, bdFontElixirBlack, BreakText(JournalList(JournalTop).Text, 2), False, False
            ShowText picJournal, 36, 118, 276, 202, bdFontNoxiousBlack, BreakText(JournalList(JournalTop).Text, 3), False, False
            ShowText picJournal, 0, 318, picJournal.Width, 18, bdFontNoxiousBlack, "Quest " & JournalTop & " of " & JournalList.Count, True, False
            ScrollBarShow picJournal, 317, 81, 218, JournalTop, JournalList.Count, 0
        Case 2  ' Map
            picMicroBox.Visible = True
            JournalShowMap
        Case Else  ' Journal
            picMicroBox.Visible = False
            ShowText picJournal, 36, 81, 276, 220, bdFontNoxiousBlack, JournalList(JournalTop).Text, False, False
            ShowText picJournal, 0, 318, picJournal.Width, 18, bdFontNoxiousBlack, "Entry " & JournalTop & " of " & JournalList.Count, True, False
            ScrollBarShow picJournal, 317, 81, 218, JournalTop, JournalList.Count, 0
    End Select
    picJournal.ZOrder 0
    picJournal.Visible = True
    picJournal.Refresh
End Sub

Private Sub SetMicroMapCursor(ByVal ScreenX As Integer, ByVal ScreenY As Integer, MapLeft As Integer, MapTop As Integer, ToScreenX As Integer, ToScreenY As Integer, ByRef ToMapX As Integer, ByRef ToMapY As Integer)
    ' Converts any ScreenX, ScreenY to true blue MapX and MapY
    Dim TileY8 As Integer, TileY24 As Integer, TileY48 As Integer
    Dim TileX24 As Integer, TileX48 As Integer
    TileY8 = bdTileHeight / 9: TileY24 = TileY8 * 3: TileY48 = TileY8 * 6
    TileX24 = bdTileWidth / 4: TileX48 = TileX24 * 2
    If Int(ScreenY / (TileY8 * 2)) Mod 3 = 1 _
        Or (Int(ScreenY / TileY8) Mod 3 = 1 And Int((ScreenX - TileX24) / TileX48) Mod 2 = 0) Then
        ToMapX = MapLeft + Int(ScreenX / bdTileWidth) - Int(ScreenY / TileY48)
        ToMapY = MapTop + Int(ScreenX / bdTileWidth) + Int(ScreenY / TileY48)
        ToScreenX = Int(ScreenX / bdTileWidth) * bdTileWidth
        ToScreenY = Int(ScreenY / TileY48) * TileY48
    Else
        ToMapX = MapLeft + Int((ScreenX - TileX48) / bdTileWidth) - Int((ScreenY - TileY24) / TileY48)
        ToMapY = MapTop + Int((ScreenX + TileX48) / bdTileWidth) + Int((ScreenY - TileY24) / TileY48)
        ToScreenX = Int((ScreenX - TileX48) / bdTileWidth) * bdTileWidth + TileX48
        ToScreenY = Int((ScreenY - TileY24) / TileY48) * TileY48 + TileY24
    End If
End Sub

Private Sub SetMicroMapScale(Dir As Integer)
    Dim c As Integer
End Sub

Private Sub LayerTileMicro(Layer As Integer, XMap As Integer, YMap As Integer, AtX As Integer, AtY As Integer, _
    AtWidth As Integer, AtHeight As Integer, AtOffX As Integer, AtOffY As Integer, Gray As Integer)
    Dim c As Integer, Flip As Integer
    Select Case Layer
        Case bdMapBottom
            c = Map.BottomTile(XMap, YMap)
            If c > 0 And Map.Hidden(XMap, YMap) = False Then
                c = Map.Tiles("L" & c).Pic
            Else
                c = -1
            End If
            Flip = Map.BottomFlip(XMap, YMap)
            PlotTileMicro c, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip
        Case bdMapMiddle
            c = Map.MiddleTile(XMap, YMap)
            If c > 0 And (Map.Hidden(XMap, YMap) = False Or Map.Hidden(Least(XMap + 1, Map.Width), YMap) = False Or Map.Hidden(XMap, Greatest(YMap - 1, 0)) = False) Then
                c = Map.Tiles("L" & c).Pic
                Flip = Map.MiddleFlip(XMap, YMap)
                PlotTileMicro c, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip
            End If
        Case bdMapTop
            c = Map.TopTile(XMap, YMap)
            If c > 0 And (Map.Hidden(XMap, YMap) = False Or Map.Hidden(Least(XMap + 1, Map.Width), YMap) = False Or Map.Hidden(XMap, Greatest(YMap - 1, 0)) = False) Then
                c = Map.Tiles("L" & c).Pic
                Flip = Map.TopFlip(XMap, YMap)
                PlotTileMicro c, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip
            End If
    End Select
End Sub

Private Sub DrawTileMicro(AtX As Integer, AtY As Integer, Side As Integer)
    ' AtX is a Pixel / (bdTileWidth/ 2), AtY is Pixel / (bdTileHeight / 3)
    Dim c As Integer, mx As Integer, my As Integer
    Dim x As Integer, y As Integer, rc As Long
    Dim OffX As Integer, OffY As Integer
    Dim Width As Integer, Height As Integer
    Dim XMap As Integer, YMap As Integer
    ' Convert AtX and AtY to Map Coordinates
    XMap = MicroMapLeft + AtX - Int(AtY / 2)
    YMap = MicroMapTop + AtX + Int((AtY + 1) / 2) - 1
    x = (AtX * 2 - 1 + (AtY Mod 2)) * (bdTileWidth / 2)
    y = (AtY - 2) * (bdTileHeight / 3)
    ' The calc above is spot on. I've double checked it.
    OffX = 0: OffY = 0
    Height = bdTileHeight: Width = bdTileWidth
    ' Set Offsets and Width/Height
    If (Side And bdSideTop) > 0 Then
        OffY = (bdTileHeight / 3) * 2: Height = (bdTileHeight / 3)
    End If
    If (Side And bdSideLeft) > 0 Then
        OffX = (bdTileWidth / 2): Width = (bdTileWidth / 2)
    End If
    If (Side And bdSideFirstBottom) > 0 Then
        Height = (bdTileHeight / 3) * 2
    End If
    If (Side And bdSideSecondBottom) > 0 Then
        Height = (bdTileHeight / 3)
    End If
    If (Side And bdSideRight) > 0 Then
        Width = (bdTileWidth / 2)
    End If
    ' LayerTile: XMap, YMap, x, y, width, height, offx, offy
    ' Plot blank tile if out of bounds
    If XMap < 0 Or YMap < 0 Or XMap > Map.Width Or YMap > Map.Height Then
        PlotTileMicro bdTileBlack, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
    Else
        LayerTileMicro bdMapBottom, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        LayerTileMicro bdMapMiddle, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        LayerTileMicro bdMapTop, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        DrawTileAnnotate XMap, YMap
    End If
End Sub

Private Sub PlotTileMicro(TileToPlot As Integer, x As Integer, y As Integer, _
    XWidth As Integer, YWidth As Integer, XSrcOff As Integer, YSrcOff As Integer, _
    XFlip As Integer)
    Dim rc As Integer
    Dim MaxHeight As Integer, MaxWidth As Integer
    Dim TileX As Integer, TileY As Integer
    ' Draw tile
    If TileToPlot < 0 Then
        rc = BitBlt(picMicroMap.hdc, x, y, XWidth, YWidth, picBlack.hdc, _
            bdBlackWidth + XSrcOff, YSrcOff, SRCAND)
        rc = BitBlt(picMicroMap.hdc, x, y, XWidth, YWidth, picBlack.hdc, _
            bdBlackWidth + XSrcOff, picBlackHeightSmall + YSrcOff, SRCPAINT)
    Else
        ' Set height, width and location of tile in bmp
        MaxHeight = (picTSmall.Height / (bdTileHeight * 2))
        MaxWidth = (picTSmall.Width / (bdTileWidth * 2))
        TileX = bdTileWidth * Int(TileToPlot / MaxHeight)
        TileY = bdTileHeight * (TileToPlot Mod MaxHeight)
        If XFlip = True Then
            TileX = picTSmall.Width - bdTileWidth * (TileX / bdTileWidth) - bdTileWidth
        End If
        rc = BitBlt(picMicroMap.hdc, x, y, XWidth, YWidth, picTSmall.hdc, _
            TileX + XSrcOff, TileY + YSrcOff + (picTSmall.Height / 2), SRCAND)
        rc = BitBlt(picMicroMap.hdc, x, y, XWidth, YWidth, picTSmall.hdc, _
            TileX + XSrcOff, TileY + YSrcOff, SRCPAINT)
    End If
End Sub
Private Sub JournalShowMap()
    Dim x As Integer, y As Integer, Side As Integer, i As Integer
    Dim rc As Integer
    Dim mx As Integer, my As Integer, XMap As Integer, YMap As Integer
    Dim sx As Integer, sy As Integer
    Dim FromY As Integer, ToY As Integer
    Dim FromX As Integer, ToX As Integer
    ' Limit of MicroMap Picture
    SetMicroMapCursor 0, 0, MicroMapLeft, MicroMapTop, FromX, FromY, XMap, YMap
    SetMicroMapCursor bdMicroSizeWidth + 24, bdMicroSizeHeight, MicroMapLeft, MicroMapTop, ToX, ToY, XMap, YMap
    FromX = Int(FromX / bdTileWidth): FromY = Int(FromY / (bdTileHeight / 3)) + (XMap + YMap) Mod 2
    ToX = Int(ToX / bdTileWidth) + 1: ToY = Int(ToY / (bdTileHeight / 3))
    ' Draw Top of Region
    picMicroMap.Cls
    y = FromY
    For x = FromX To ToX - 1
        Side = bdSideTop
        If x = FromX Then
            Side = Side Or bdSideLeft
        End If
        If x = ToX Then
            Side = Side Or bdSideRight
        End If
        DrawTileMicro x, y, Side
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
            DrawTileMicro x, y, Side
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
            DrawTileMicro x, y, Side
        Next x
    Next y
    picMicroMap.Refresh
End Sub

Private Sub JournalMoveMap()
    Dim c As Integer
    MicroMapLeft = MicroMapLeft - Int(picMicroMap.Left / 24)
    MicroMapTop = MicroMapTop - Int(picMicroMap.Left / 24)
    MicroMapLeft = MicroMapLeft + Int(picMicroMap.Top / 18)
    MicroMapTop = MicroMapTop - Int(picMicroMap.Top / 18)
    picMicroMap.Visible = False
    picMicroMap.Top = 0: picMicroMap.Left = 0
    picMicroMap.Visible = True
    JournalShowMap
End Sub

Public Sub JournalQuestsLoad()
    Dim c As Integer, Found As Integer, JournalX As Journal
    Set JournalList = New Collection
    Found = False
    For Each JournalX In Tome.Journals
        If Left(BreakText(JournalX.Text, 1), 5) = "Quest" Then
            JournalList.Add Item:=JournalX
            Found = True
        End If
    Next JournalX
    If Found = False Then
        Set JournalX = New Journal
        JournalX.Text = "Quest|No Quests.|"
        JournalList.Add Item:=JournalX
    End If
    JournalTop = 1
End Sub

Public Sub JournalEntryLoad()
    Dim c As Integer, Found As Integer, JournalX As Journal
    Set JournalList = New Collection
    Found = False
    For Each JournalX In Tome.Journals
        If Left(BreakText(JournalX.Text, 1), 5) <> "Quest" And Left(BreakText(JournalX.Text, 1), 3) <> "Map" Then
            JournalList.Add Item:=JournalX
            Found = True
        End If
    Next JournalX
    If Found = False Then
        Set JournalX = New Journal
        JournalX.Text = "No Journal Entries."
        JournalList.Add Item:=JournalX
    End If
    JournalTop = 1
End Sub

Private Sub MenuSkillPostRaise()
    Dim TriggerX As Trigger, c As Integer
    Dim NoFail As Integer
    For Each TriggerX In CreatureWithTurn.Triggers
        ' For each Skill which has gone up a level, fire Triggers
        If TriggerX.Style(0) = True And TriggerX.SkillPoints > TriggerX.TempSkill Then
            For c = Int(TriggerX.TempSkill / TriggerX.Turns) + 1 To Int(TriggerX.SkillPoints / TriggerX.Turns)
                GlobalSkillLevel = c
                Set CreatureNow = CreatureWithTurn
                NoFail = FireTriggers(TriggerX, bdPostRaiseSkill)
            Next c
        End If
    Next TriggerX
End Sub

Private Sub MenuSkillClose()
    MenuSkillPostRaise
    picTomeNew.Visible = False
    Frozen = False
    If picGrid.Visible = True Then
        picGrid.SetFocus
    Else
        picMap.SetFocus
    End If
End Sub

Private Sub MenuSkillClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer, rc As Long, TriggerX As Trigger

    If PointIn(AtX, AtY, picTomeNew.ScaleWidth - 102, 364, 90, 18) Then
        ' Done
        If ButtonDown Then
            ShowButton picTomeNew, picTomeNew.ScaleWidth - 102, 364, "Done", True
            picTomeNew.Refresh
        Else
            ShowButton picTomeNew, picTomeNew.ScaleWidth - 102, 364, "Done", False
            picTomeNew.Refresh
            PlayClick
            MenuSkillClose
        End If
    ElseIf PointIn(AtX, AtY, picTomeNew.ScaleWidth - 198, 364, 90, 18) And ScrollList.Count > 0 And CreateSkillsIndex > 0 Then
        ' Use
        c = ScrollList(CreateSkillsIndex).TriggerType
        Select Case c
            Case bdOnCast, bdOnSkillUse, bdOnCastTarget, bdOnSkillTarget
                If ButtonDown Then
                    ShowButton picTomeNew, picTomeNew.ScaleWidth - 198, 364, "Use", True
                    picTomeNew.Refresh
                Else
                    ShowButton picTomeNew, picTomeNew.ScaleWidth - 198, 364, "Use", False
                    picTomeNew.Refresh
                    PlayClick
                    picTomeNew.Visible = False
                    ' If targeting, acquire target
                    Select Case c
                        Case bdOnCastTarget, bdOnSkillTarget
                            ' Range is 99, you can target anything, yes-dead too
                            If TargetCreature(CreatureTarget, 99, 0, 1) = False Then
                                Frozen = False
                                Exit Sub
                            End If
                    End Select
                    Frozen = False
                    MenuSkillUse False
                End If
        End Select
    ElseIf PointIn(AtX, AtY, 60, 331, 90, 18) And CreateSkillsIndex > 0 Then
        ' Lower Skill
        If CreatureWithTurn.SkillPoints >= ScrollList(CreateSkillsIndex).Turns Or ScrollList(CreateSkillsIndex).SkillPoints <> ScrollList(CreateSkillsIndex).TempSkill Then
            If ButtonDown Then
                ShowButton picTomeNew, 60, 331, "Lower", True
                picTomeNew.Refresh
            Else
                ShowButton picTomeNew, 60, 331, "Lower", False
                picTomeNew.Refresh
                PlayClick
                MenuSkillSpend False
            End If
        End If
    ElseIf PointIn(AtX, AtY, 156, 331, 90, 18) And CreateSkillsIndex > 0 Then
        ' Raise Skill
        If CreatureWithTurn.SkillPoints >= ScrollList(CreateSkillsIndex).Turns Or ScrollList(CreateSkillsIndex).SkillPoints <> ScrollList(CreateSkillsIndex).TempSkill Then
            If ButtonDown Then
                ShowButton picTomeNew, 156, 331, "Raise", True
                picTomeNew.Refresh
            Else
                ShowButton picTomeNew, 156, 331, "Raise", False
                picTomeNew.Refresh
                PlayClick
                MenuSkillSpend True
            End If
        End If
    ElseIf PointIn(AtX, AtY, 276, 62, 18, 267) Then
        ' ScrollBar Click
        If ScrollBarClick(AtX, AtY, ButtonDown, picTomeNew, 276, 62, 267, ScrollTop, ScrollList.Count, 9) = True Then
            MenuSkillShow CreateSkillsIndex
        End If
    ElseIf PointIn(AtX, AtY, 26, 73, 276, 250) And ButtonDown = True Then
        ' Describe Skills
        c = Int((AtY - 73) / 25) + ScrollTop
        If c <= ScrollList.Count Then
            CombatAction1 = ScrollList(c).Index
            CombatAction2 = ScrollList2(c)
            PlayClick
            MenuSkillShow c
        End If
    ElseIf PointIn(AtX, AtY, 358, 325, 160, 18) And ButtonDown = True Then
        ' Click the Right-Click Action check box
        Select Case ScrollList(CreateSkillsIndex).TriggerType
            Case bdOnCastTarget, bdOnCast, bdOnSkillUse, bdOnSkillTarget
                ' Set Right-Click Action or clear
                If CreatureWithTurn.CombatAction1 = ScrollList(CreateSkillsIndex).Index And CreatureWithTurn.CombatAction2 = ScrollList2(CreateSkillsIndex) Then
                    CreatureWithTurn.CombatAction1 = 0
                    CreatureWithTurn.CombatAction2 = 0
                Else
                    CreatureWithTurn.CombatAction1 = ScrollList(CreateSkillsIndex).Index
                    CreatureWithTurn.CombatAction2 = ScrollList2(CreateSkillsIndex)
                End If
        End Select
        PlayClick
        MenuSkillShow CreateSkillsIndex
    End If
End Sub

Private Sub MenuSkillLoad()
    Dim TriggerX As Trigger, TriggerZ As Trigger
    ' Load up the current creature's skills into our ScrollList.
    ' ScrollList2 holds the Trigger's Index. TempSkill = -1 if the "Skill" is really a Spell.
    Set ScrollList = New Collection
    Set ScrollList2 = New Collection
    ScrollTop = 1
    For Each TriggerX In CreatureWithTurn.Triggers
        If TriggerX.TriggerType = bdOnSkillUse Or TriggerX.TriggerType = bdOnSkillTarget Or TriggerX.IsSkill = True Then
            ScrollList.Add Item:=TriggerX
            ScrollList2.Add Item:=0
            TriggerX.TempSkill = TriggerX.SkillPoints
        End If
    Next TriggerX
    ' Load up the current creature's spells
    For Each TriggerX In CreatureWithTurn.Triggers
        ' Show Creature based spells
        If TriggerX.TriggerType = bdOnCast Or TriggerX.TriggerType = bdOnCastTarget Then
            ScrollList.Add Item:=TriggerX
            ScrollList2.Add Item:=0
            TriggerX.TempSkill = 0
        End If
        ' Show Skill based spells
        If TriggerX.IsSkill = True Then
            For Each TriggerZ In TriggerX.Triggers
                If TriggerZ.TriggerType = bdOnCast Or TriggerZ.TriggerType = bdOnCastTarget Then
                    ScrollList.Add Item:=TriggerZ
                    ScrollList2.Add Item:=TriggerX.Index
                    TriggerZ.TempSkill = 0
                End If
            Next TriggerZ
        End If
    Next TriggerX
    ' Default to first in list
    If ScrollList.Count > 0 Then
        CombatAction1 = ScrollList(1).Index
        CombatAction2 = ScrollList2(1)
    End If
End Sub

Private Sub MenuSkillUse(WithTarget As Integer)
    Dim Action1 As Integer, Action2 As Integer, Found As Integer, c As Integer
    Dim TriggerX As Trigger, TriggerZ As Trigger, StatementX As Statement
    Const bdRuneStatement As Integer = 23
    ' Check if CreatureWithTurn is dead
    If CreatureWithTurn.AllowedTurn = False Then
        DialogDM CreatureWithTurn.Name & " can't use any skills!"
        Exit Sub
    End If
    ' Use either Right-Click Action or last selection
    If CreatureWithTurn.CombatAction1 > 0 And WithTarget = True Then
        If CreatureWithTurn.CombatAction2 > 0 Then
            Action1 = CreatureWithTurn.CombatAction2
            Action2 = CreatureWithTurn.CombatAction1
        Else
            Action1 = CreatureWithTurn.CombatAction1
            Action2 = CreatureWithTurn.CombatAction2
        End If
    ElseIf CombatAction1 > 0 And WithTarget = False Then
        If CombatAction2 > 0 Then
            Action1 = CombatAction2
            Action2 = CombatAction1
        Else
            Action1 = CombatAction1
            Action2 = CombatAction2
        End If
    Else
        Action1 = 0
        Action2 = 0
    End If
    ' If not doing default then execute Trigger
    If Action1 > 0 Then
        Found = False
        For Each TriggerX In CreatureWithTurn.Triggers
            If TriggerX.Index = Action1 Then
                Found = True
                Exit For
            End If
        Next TriggerX
        If Found = True Then
            If Action2 > 0 Then
                Found = False
                For Each TriggerZ In TriggerX.Triggers
                    If TriggerZ.Index = Action2 Then
                        Set TriggerX = TriggerZ
                        Found = True
                        Exit For
                    End If
                Next TriggerZ
            End If
            ' Fire Skill if non-targeting type
            Select Case TriggerX.TriggerType
                Case bdOnSkillUse, bdOnSkillTarget
                    Set CreatureNow = CreatureWithTurn
                    Set ItemNow = CreatureWithTurn.ItemInHand
                    FireTrigger CreatureWithTurn, TriggerX
                Case bdOnCast, bdOnCastTarget
                    ' Acquire Runes to match
                    Found = False
                    Dim Runes(5) As Byte
                    For Each StatementX In TriggerX.Statements
                        If StatementX.Statement = bdRuneStatement Then
                            For c = 0 To 5
                                Runes(c) = StatementX.B(c)
                            Next c
                            Found = True
                            Exit For
                        End If
                    Next StatementX
                    ' If found Runes, then invoke it
                    If Found = True Then
                        ' If Targeting, check for Saving Throw
                        If TriggerX.TriggerType = bdOnCastTarget And WithTarget = False Then
                            ' Set GlobalSaveStyle value if the Trigger has the Rune Statement with Save Checked
                            If (StatementX.B(6) And &H2) > 0 Then
                                GlobalSaveStyle = TriggerX.Styles
                            Else
                                GlobalSaveStyle = 0
                            End If
                            Found = Not TargetCreatureSave(CreatureTarget)
                        End If
                        If Found = True Then
                            ' If have Runes, then Cast it. Else declare no match.
                            If SorceryMatchRunes(CreatureWithTurn, Runes(), False) = 0 Then
                                SorceryMatchRunes CreatureWithTurn, Runes(), True
                            Else
                                MessageShow "No Runes!", 0
                            End If
                        End If
                    Else
                        ' This is a non-Rune Spell Trigger
                        Set CreatureNow = CreatureWithTurn
                        Set ItemNow = CreatureWithTurn.ItemInHand
                        FireTrigger CreatureWithTurn, TriggerX
                    End If
            End Select
        Else
            ' Previous default no longer exists
            DialogDM "No Skill Selected! Click the Skill button to choose a Skill."
        End If
    Else
        ' Do default action (none was selected)
    End If
    ' Clear last selection
    CombatAction1 = 0
    CombatAction2 = 0
    ' If out of Action Points in Combat, next turn
    If picGrid.Visible = True And CreatureWithTurn.ActionPoints < 1 Then
        CombatNextTurn
    End If
End Sub

Private Sub MenuSkillShow(Index As Integer)
    Dim c As Integer, n As Integer, i As Integer, SkillLevel As Integer, SkillLevelName As String
    Dim StatementX As Statement, TriggerX As Trigger, rc As Long
    Const bdRuneStatement As Integer = 23
    Frozen = True
    picTomeNew.Cls
    TomeAction = bdMenuSkill
    CreateSkillsIndex = Index
    picTomeNew.Cls
    ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, CreatureWithTurn.Name & " Skills", True, False
    ShowText picTomeNew, 28, 45, 255, 14, bdFontElixirWhite, "Skill Points " & CreatureWithTurn.SkillPoints, False, False
    ShowText picTomeNew, 212, 45, 64, 14, bdFontElixirWhite, "Level", True, False
    ' List available and selected skills
    n = 0
    For c = 1 To ScrollList.Count
        ' Show selected Skill
        If c = Index Then
            ShowText picTomeNew, 332, 48, 217, 15, bdFontElixirBlack, ScrollList(c).Name, True, False
            ShowText picTomeNew, 328, 80, 220, 190, bdFontNoxiousBlack, ScrollList(c).Comments, False, False
            If ScrollList(c).IsSkill = True Then
                ShowText picTomeNew, 328, 300, 220, 14, bdFontNoxiousBlack, "Cost: " & ScrollList(c).Turns, True, False
            End If
            ' Show Right-Click Action check box
            Select Case ScrollList(c).TriggerType
                Case bdOnCast, bdOnSkillUse, bdOnCastTarget, bdOnSkillTarget
                    ShowText picTomeNew, 358, 328, 220, 18, bdFontNoxiousBlack, "Right-Click Action?", False, False
                    If CreatureWithTurn.CombatAction1 = ScrollList(c).Index And CreatureWithTurn.CombatAction2 = ScrollList2(c) Then
                        rc = BitBlt(picTomeNew.hdc, 500, 325, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
                    Else
                        rc = BitBlt(picTomeNew.hdc, 500, 325, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
                    End If
                    ShowButton picTomeNew, picTomeNew.ScaleWidth - 198, 364, "Use", False
                Case Else
                    ShowText picTomeNew, 332, 328, 217, 18, bdFontNoxiousBlack, "Always On", True, False
            End Select
            ' Show Runes (if a Spell)
            If ScrollList(c).TriggerType = bdOnCast Or ScrollList(c).TriggerType = bdOnCastTarget Then
                ' Find a Rune Statement (if exists)
                For Each StatementX In ScrollList(c).Statements
                    If StatementX.Statement = bdRuneStatement Then
                        For i = 0 To 5
                            If StatementX.B(i) > 0 Then
                                ' If available in Map.Runes, show it. Else, show it grey
                                If Map.Runes(StatementX.B(i) - 1) > 0 Then
                                    rc = BitBlt(picTomeNew.hdc, 340 + i * 32, 272, 32, 32, _
                                        picRuneSet.hdc, StatementX.B(i) * 32 - Abs(StatementX.B(i) > 10) * 320 - 32, Abs(StatementX.B(i) > 10) * 32 + 128, SRCCOPY)
                                ElseIf CreatureWithTurn.ActionPoints > 9 Then
                                    rc = BitBlt(picTomeNew.hdc, 340 + i * 32, 272, 32, 32, _
                                        picRuneSet.hdc, StatementX.B(i) * 32 - Abs(StatementX.B(i) > 10) * 320 - 32, Abs(StatementX.B(i) > 10) * 32 + 64, SRCCOPY)
                                    ShowText picTomeNew, 328, 308, 220, 15, bdFontNoxiousBlack, "Not Enough Runes!", True, False
                                End If
                            End If
                        Next i
                        Exit For
                    End If
                Next StatementX
                ' If out of Action Points, say so
                If CreatureWithTurn.ActionPoints < 10 Then
                    ShowText picTomeNew, 328, 308, 220, 15, bdFontNoxiousBlack, "Not Enough Action Points!", True, False
                End If
            Else
                ' Show Raise/Lower if applicable
                If CreatureWithTurn.SkillPoints >= ScrollList(c).Turns Or ScrollList(c).SkillPoints <> ScrollList(c).TempSkill Then
                    ShowButton picTomeNew, 60, 331, "Lower", False
                    ShowButton picTomeNew, 156, 331, "Raise", False
                End If
            End If
        End If
        If IsBetween(c, ScrollTop, Least(ScrollTop + 9, ScrollList.Count)) Then
            ' Set Skill Level
            If ScrollList(c).Turns > 0 Then
                SkillLevel = Int(ScrollList(c).SkillPoints / ScrollList(c).Turns)
                Select Case SkillLevel
                    Case 0, 1: SkillLevelName = "Novice"
                    Case 2: SkillLevelName = "Adept"
                    Case 3: SkillLevelName = "Expert"
                    Case 4: SkillLevelName = "Master"
                    Case Else: SkillLevelName = "Master+" & SkillLevel - 4
                End Select
            ElseIf ScrollList(c).TriggerType = bdOnCast Or ScrollList(c).TriggerType = bdOnCastTarget Then
                SkillLevelName = "*"
            Else
                SkillLevelName = "Weakness"
            End If
            If c = Index Then
                ShowText picTomeNew, 26, 76 + n * 25, 240, 14, bdFontNoxiousGold, ScrollList(c).Name, False, False
                ShowText picTomeNew, 26, 76 + n * 25, 240, 14, bdFontNoxiousGold, SkillLevelName, 1, False
            Else
                ShowText picTomeNew, 26, 76 + n * 25, 240, 14, bdFontNoxiousWhite, ScrollList(c).Name, False, False
                ShowText picTomeNew, 26, 76 + n * 25, 240, 14, bdFontNoxiousWhite, SkillLevelName, 1, False
            End If
            n = n + 1
        End If
    Next c
    ' Set up buttons
    ScrollBarShow picTomeNew, 276, 62, 267, ScrollTop, ScrollList.Count - 9, 0
    ShowButton picTomeNew, picTomeNew.ScaleWidth - 102, 364, "Done", False
    ' Refresh the screen
    picTomeNew.Refresh
    picTomeNew.ZOrder 0
    picTomeNew.Top = frmMain.ScaleHeight - picMenu.ScaleHeight - picTomeNew.ScaleHeight - 48
    picTomeNew.Left = frmMain.ScaleWidth - picTomeNew.ScaleWidth
    picTomeNew.Visible = True
End Sub

Private Sub MenuAction(x As Integer, y As Integer, IsDown As Integer)
    Dim c As Integer, Button As Integer
    ' If Frozen or not in game, then exit
    If Frozen = True Or picMap.Visible = False Then
        Exit Sub
    End If
    ' Else you can try to click
    c = frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 3 + 7
    If IsBetween(y, c, c + 32) Then
        Select Case x
            Case 0 To 24    ' Menu
                Button = 7
            Case 40 To 130  ' Inventory
                Button = 1
            Case 138 To 228 ' Talk
                Button = 2
            Case 236 To 326 ' Search/Defend
                Button = 3
            Case 334 To 424 ' Listen/Wait
                Button = 4
            Case 432 To 522 ' Open/Flee
                Button = 5
            Case frmMain.ScaleWidth - 130 To frmMain.ScaleWidth - 40 ' Skills
                Button = 6
            Case frmMain.ScaleWidth - 24 To frmMain.ScaleWidth  ' Journal
                Button = 8
            Case Else
                Button = 0
        End Select
        If IsDown = True Then
            BorderDrawButtons Button
            frmMain.Refresh
        ElseIf Button > 0 Then
            BorderDrawButtons 0
            frmMain.Refresh
            PlayClick
            Select Case Button
                Case 1  ' Inventory
                    InvTopIndex = 0
                    InventoryShow InvNowShow
                    picInventory.Visible = True
                    picInventory.ZOrder 0
                    picInventory.SetFocus
                Case 2  ' Talk
                    TalkSetup
                Case 3  ' Search/Defend
                    If picGrid.Visible = True Then
                        CombatDefend
                    Else
                        Search
                    End If
                Case 4  ' Listen/Wait
                    If picGrid.Visible = True Then
                        CombatWait
                    Else
                        DoorListen
                    End If
                Case 5  ' Open/Flee
                    If picGrid.Visible = True Then
                        CombatFlee
                    Else
                        DoorOpen Tome.MapX, Tome.MapY
                    End If
                Case 6  ' Skills
                    If CreatureWithTurn.HPNow > 0 Then
                        MenuSkillLoad
                        MenuSkillShow 1
                    Else
                        DialogDM CreatureWithTurn.Name & " is dead."
                    End If
                Case 7  ' Menu
                    MenuShow
                Case 8  ' Journal
                    Select Case JournalMode
                        Case 1      ' Quests
                            JournalQuestsLoad
                        Case 2      ' Map
                        Case Else   ' Journal Entries
                            JournalEntryLoad
                    End Select
                    JournalShow
            End Select
        End If
    Else
        BorderDrawButtons 0
        frmMain.Refresh
    End If
End Sub

Public Sub DoAction(Action As Integer)
    Dim c As Integer, ButtonCnt As Integer, TriggerX As Trigger
    Dim SkipTurn As Integer
    SkipTurn = False
    Select Case MenuNow
        Case bdMenuInventory
            If Action = bdMenuActionDefault Then
                InvTopIndex = 0
                InventoryShow bdInvItems
                picInventory.Visible = True
                picInventory.ZOrder 0
                picInventory.SetFocus
            End If
        Case bdMenuSearch
            Search
        Case bdMenuEncounter
            For c = 0 To 4
                If ButtonList(c) <> "" Then
                    ButtonCnt = c
                End If
            Next c
            Select Case ButtonList(ButtonCnt - Action)
                Case "Talk"
                    TalkSetup
                Case "Flee"
                    CombatFlee
                Case "Fight"
                    CombatStart
                Case "Ignore"
                    EncounterIgnore
                Case "Done"
            End Select
    End Select
    ' Show action menu if count is there
    If CreatureWithTurn.ActionPoints < 1 Or SkipTurn = True Then
        ' If in combat then take a turn
        If picGrid.Visible = True And Frozen = False Then
            CombatNextTurn
        End If
        ' If outside of combat, count as a step
        If picGrid.Visible = False Then
            TotalStepsTaken = TotalStepsTaken + 1
            If TotalStepsTaken > 9 Then
                Do Until TotalStepsTaken < 10
                    TurnCycle
                    TotalStepsTaken = TotalStepsTaken - 10
                Loop
            End If
        End If
    End If
End Sub

Private Sub MenuShow()
    Dim rc As Long
    Frozen = True
    picMainMenu.Cls
    TomeMenu = bdTomeOptions
    rc = BitBlt(picMainMenu.hdc, 122, 103, 288, 195, picBlack.hdc, 0, 340, SRCCOPY)
    picMainMenu.Visible = True
    picMainMenu.ZOrder 0
    TomeAction = 1
    picMainMenu_MouseMove 0, 0, 0, 128
End Sub

Private Sub OptionsShow(Index As Integer)
    Dim c As Integer, n As Integer, Status As Integer, rc As Long
    Dim Text As String, Explain As String
    TomeAction = bdTomeOptions
    ScrollSelect = Index
    ' Center picTome picture
    picTomeNew.Top = (frmMain.ScaleHeight - picTomeNew.ScaleHeight) / 2
    picTomeNew.Left = (frmMain.ScaleWidth - picTomeNew.ScaleWidth) / 2
    picTomeNew.Cls
    ShowText picTomeNew, 30, 12, 519, 14, bdFontElixirWhite, "Set Game Options", True, False
    ShowText picTomeNew, 19, 45, 273, 14, bdFontElixirWhite, "Options", True, False
    n = 0
    For c = 1 To bdOptionsCount
        Select Case c
            Case 1  ' Music
                Text = "Play Music"
                Explain = "Turn this on if you want to hear music play during the adventure and combat. The default mode is ON." & Chr(13) & Chr(13) & "Music Playing Now: " & Chr(13) & GlobalMusicName
                Status = GlobalMusicState
            Case 2  ' Right-Click Menu
                Text = "Right-Click Skills"
                Explain = "Turn this on if you want to be able to right-click and hold to select an option. OFF means you have to right click, release and then choose an option. The default mode is ON."
                Status = GlobalRightClick
            Case 3  ' Game Speed
                Text = "Set Game Speed"
                Explain = "Click this option to cycle through the game speeds. Slow is 1, Fast is 20. The default speed is 12." & Chr(13) & Chr(13) & "Game Speed now is " & GlobalGameSpeed
                Status = GlobalGameSpeed
            Case 4  ' Dice Rolling
                Text = "Show Dice Rolling"
                Explain = "Turn this option on if you want to see dice rolling during combat. Turning it off will speed up combat slightly. Either way you'll still see the resulting amount of damage. The default is ON."
                Status = GlobalDiceRolling
            Case 5  ' Sound Effects
                Text = "Play Sound Effects"
                Explain = "Turn this on to hear sound effects in combat and while adventuring. This does not effect the audible click when using the mouse. The default is ON."
                Status = GlobalWAVState
            Case 6  ' Debug Mode
                Text = "Use Debug Mode"
                Explain = "Turn this on if you want to see the Trigger Statements right after they fire. This helps in debugging what is happening in your Tome. The default is OFF."
                Status = GlobalDebugMode
            Case 7  ' Overswing
                Text = "Overswing Penalty"
                Explain = "Turning this on means your characters get a parting shot in combat which ends their turn even if they don't have enough Action Points. There is a penalty to their ToHit roll, however. The default is ON."
                Status = GlobalOverSwing
            Case 8  ' Mouse Click
                Text = "Play MouseClick Sound"
                Explain = "Turning this on means you'll hear a sound when you click the mouse. The default is ON."
                Status = GlobalMouseClick
            Case 9  ' Auto End Turn
                Text = "Auto End Turn"
                Explain = "Turning this on means a Character's turn will automatically end when there is no one left in weapon range. The default is OFF."
                Status = GlobalAutoEndTurn
            Case 10  ' Fast Move
                Text = "Fast Move"
                Explain = "Fast Move ON means the party on the map will move faster than normal (skipping frames of animation). Default is OFF."
                Status = GlobalFastMove
            Case 11 ' Interface
                Text = "Interface Settings"
                Explain = "You can change the look of the interface to one of several selections. Default Interface is WOOD WEAVE." & Chr(13) & Chr(13) & "Interface: " & UCase(GlobalInterfaceName)
                Status = 0
            Case 12 ' Dice Set
                Text = "Dice Set"
                Explain = "You can change the look of the dice to one of several selections. Default Interface is BONE WHITE." & Chr(13) & Chr(13) & "Dice Set: " & UCase(Left(GlobalDiceName, Len(GlobalDiceName) - 4))
                Status = 0
        End Select
        If c = Index Then
            ' Show text
            ShowText picTomeNew, 332, 48, 217, 15, bdFontElixirBlack, Text, True, False
            ShowText picTomeNew, 328, 80, 220, 190, bdFontNoxiousBlack, Explain, False, False
            If Index = 11 Or Index = 12 Then
                ShowButton picTomeNew, 340, 200, "Back", False
                ShowButton picTomeNew, 435, 200, "Next", False
            End If
        End If
        If IsBetween(c, ScrollTop, Least(ScrollTop + 9, bdOptionsCount)) Then
            If c = Index Then
                ShowText picTomeNew, 53, 76 + n * 25, 176, 14, bdFontNoxiousGold, Text, False, False
            Else
                ShowText picTomeNew, 53, 76 + n * 25, 176, 14, bdFontNoxiousWhite, Text, False, False
            End If
            ' Show clicked if ON
            If Status > 0 Then
                rc = BitBlt(picTomeNew.hdc, 26, 73 + n * 25, 18, 18, picMisc.hdc, 18, 18, SRCCOPY)
            Else
                rc = BitBlt(picTomeNew.hdc, 26, 73 + n * 25, 18, 18, picMisc.hdc, 0, 18, SRCCOPY)
            End If
            n = n + 1
        End If
    Next c
    ' Set up buttons
    ScrollBarShow picTomeNew, 276, 62, 267, ScrollTop, bdOptionsCount - 9, 0
    ShowButton picTomeNew, 380, 364, "Default", False
    ShowButton picTomeNew, 476, 364, "Done", False
    ' Refresh the screen
    picTomeNew.Refresh
    picTomeNew.ZOrder 0
    picTomeNew.Visible = True
End Sub

Private Sub OptionsChange(Index As Integer, Direction As Integer)
    Dim rc As Long, Found As Integer, FileName As String, CreatureX As Creature
    Select Case Index
        Case 1  ' Music
            GlobalMusicState = LoopNumber(0, 1, GlobalMusicState, 1)
            If GlobalMusicState = 0 Then
                MediaPlayerMusic.Stop
'                rc = mciSendString("close songnow", 0&, 0, 0)
            Else
                PlayMusicAdventure
            End If
        Case 2  ' Right-Click Menu
            GlobalRightClick = LoopNumber(0, 1, GlobalRightClick, 1)
        Case 3  ' Game Speed
            GlobalGameSpeed = LoopNumber(1, 20, GlobalGameSpeed, 1)
        Case 4  ' Dice Rolling
            GlobalDiceRolling = LoopNumber(0, 1, GlobalDiceRolling, 1)
        Case 5  ' Sound Effects
            GlobalWAVState = LoopNumber(0, 1, GlobalWAVState, 1)
        Case 6  ' Debug Mode
            GlobalDebugMode = LoopNumber(0, 1, GlobalDebugMode, 1)
        Case 7  ' Overswing
            GlobalOverSwing = LoopNumber(0, 1, GlobalOverSwing, 1)
        Case 8  ' Mouse Click
            GlobalMouseClick = LoopNumber(0, 1, GlobalMouseClick, 1)
        Case 9  ' Auto End Turn
            GlobalAutoEndTurn = LoopNumber(0, 1, GlobalAutoEndTurn, 1)
        Case 10 ' Fast Move
            GlobalFastMove = LoopNumber(0, 1, GlobalFastMove, 1)
        Case 11 ' Interface
            Screen.MousePointer = 11
            GlobalInterfaceIndex = LoopNumber(1, GlobalInterfaceList.Count, GlobalInterfaceIndex, Direction)
            GlobalInterfaceName = GlobalInterfaceList(GlobalInterfaceIndex)
            ' Reload and refesh the entire screen
            GameInterfaceLoad True
            OptionsShow ScrollSelect
            BorderDrawAll False
            If picMenu.Visible = True Or picToHit.Visible = True Then
                BorderDrawSides True, -1
                BorderDrawButtons 0
                frmMain.Refresh
                picMainMenu.Cls
                rc = BitBlt(picMainMenu.hdc, 122, 103, 288, 195, picBlack.hdc, 0, 340, SRCCOPY)
                rc = BitBlt(picMainMenu.hdc, 122, 103 + 0 * 39, 288, 39, picBlack.hdc, 0, 536 + 0 * 39, SRCCOPY)
                picMainMenu.Refresh
                If picGrid.Visible = False Then
                    MenuDrawParty
                Else
                    CombatDrawAttack CreatureWithTurn, CreatureWithTurn, False
                    For Each CreatureX In EncounterNow.Creatures
                        LoadCreaturePic CreatureX
                    Next CreatureX
                End If
                picMenu.Refresh
            End If
            frmMain.Refresh
            Screen.MousePointer = 0
        Case 12 ' Dice
            GlobalDiceIndex = LoopNumber(1, GlobalDiceList.Count, GlobalDiceIndex, Direction)
            GlobalDiceName = GlobalDiceList(GlobalDiceIndex)
            LoadDicePic GlobalDiceName
            OptionsShow ScrollSelect
    End Select
End Sub

Private Sub OptionsClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim rc As Long, c As Integer
    If PointIn(AtX, AtY, 380, 364, 90, 18) Then
        ' Default
        If ButtonDown Then
            ShowButton picTomeNew, 380, 364, "Default", True
        Else
            PlayClick
            ShowButton picTomeNew, 380, 364, "Default", False
            GlobalMusicState = 1
            GlobalRightClick = 1
            GlobalGameSpeed = 12
            GlobalDiceRolling = 1
            GlobalWAVState = 1
            GlobalDebugMode = 0
            GlobalOverSwing = 1
            GlobalMouseClick = 1
            GlobalAutoEndTurn = 0
            GlobalFastMove = 0
            ScrollTop = 1
            OptionsShow 1
            GlobalInterfaceName = "WoodWeave"
            GlobalDiceName = "Bone White.bmp"
            GameInterfaceLoad True
            OptionsShow ScrollSelect
        End If
        picTomeNew.Refresh
    ElseIf PointIn(AtX, AtY, 476, 364, 90, 18) Then
        ' Done
        If ButtonDown Then
            ShowButton picTomeNew, 476, 364, "Done", True
            picTomeNew.Refresh
        Else
            ShowButton picTomeNew, 476, 364, "Done", False
            picTomeNew.Refresh
            PlayClick
            picTomeNew.Visible = False
            ' Save the new Options
            OptionsSave
            Frozen = False
        End If
    ElseIf PointIn(AtX, AtY, 276, 62, 18, 267) Then
        If ScrollBarClick(AtX, AtY, ButtonDown, picTomeNew, 276, 62, 267, ScrollTop, bdOptionsCount, 9) = True Then
            OptionsShow ScrollSelect
        End If
    ElseIf PointIn(AtX, AtY, 26, 73, 18, 250) And ButtonDown = True Then
        c = CInt((AtY - 76) / 25)
        If IsBetween(c, 0, 9) Then
            OptionsChange ScrollTop + c, 0
            OptionsShow ScrollTop + c
            PlayClick
        End If
    ElseIf PointIn(AtX, AtY, 53, 73, 276, 250) And ButtonDown = True Then
        ' Item in ListBox
        c = CInt((AtY - 76) / 25)
        If IsBetween(c, 0, 9) Then
            OptionsShow ScrollTop + c
            PlayClick
        End If
    ElseIf PointIn(AtX, AtY, 340, 200, 90, 18) And (ScrollSelect = 11 Or ScrollSelect = 12) Then
        ' Back Interface or Dice Set
        If ButtonDown Then
            ShowButton picTomeNew, 340, 200, "Back", True
            picTomeNew.Refresh
        Else
            ShowButton picTomeNew, 340, 200, "Back", False
            picTomeNew.Refresh
            PlayClick
            OptionsChange ScrollSelect, -1
        End If
    ElseIf PointIn(AtX, AtY, 435, 200, 90, 18) And (ScrollSelect = 11 Or ScrollSelect = 12) Then
        ' Next Interface or Dice Set
        If ButtonDown Then
            ShowButton picTomeNew, 435, 200, "Next", True
            picTomeNew.Refresh
        Else
            ShowButton picTomeNew, 435, 200, "Next", False
            picTomeNew.Refresh
            PlayClick
            OptionsChange ScrollSelect, 1
        End If
    End If
End Sub

Private Sub TurnCycleCreatureClear(CreatureX As Creature)
    Dim c As Integer
    ' If Frozen, then Frozen no longer
    CreatureX.Frozen = False
    CreatureX.Afraid = False
    ' Rest the Creature
    CreatureX.ActionPoints = CreatureX.ActionPointsMax
    ' Clear all Bonuses
    CreatureX.StrengthBonus = 0
    CreatureX.AgilityBonus = 0
    CreatureX.WillBonus = 0
    CreatureX.AttackBonus = 0
    CreatureX.DamageBonus = 0
    CreatureX.DefenseBonus = 0
    CreatureX.MovementCostBonus = 0
    CreatureX.CombatAttitude = 0
    CreatureX.OpportunityAttack = False
    For c = 0 To 8
        CreatureX.ResistanceBonus(c) = 0
    Next c
End Sub

Private Sub TurnCycleCreature(CreatureX As Creature)
    Dim NoFail As Integer, c As Integer
    If picGrid.Visible = False Then
        ' Fire Post-Turn Trigger on CreatureWithTurn
        If CreatureX.HPNow > 0 Then
            Set CreatureNow = CreatureX
            Set ItemNow = CreatureX.ItemInHand
            NoFail = FireTriggers(CreatureX, bdPostTurn)
            For Each ItemNow In CreatureX.Items
                If ItemNow.IsReady = True Then
                    Set CreatureNow = CreatureX
                    NoFail = FireTriggers(ItemNow, bdPostTurn)
                End If
            Next ItemNow
        End If
        ' Clear all their statuses
        TurnCycleCreatureClear CreatureX
        ' Fire Pre-Turn Trigger on CreatureWithTurn
        If CreatureX.HPNow > 0 Then
            Set CreatureNow = CreatureX
            Set ItemNow = CreatureX.ItemInHand
            NoFail = FireTriggers(CreatureX, bdPreTurn)
            For Each ItemNow In CreatureX.Items
                If ItemNow.IsReady = True Then
                    Set CreatureNow = CreatureX
                    NoFail = FireTriggers(ItemNow, bdPreTurn)
                End If
            Next ItemNow
        End If
    End If
    ' Fire up Post-TurnCycle Triggers on CreatureWithTurn
    If CreatureX.HPNow > 0 Then
        Set CreatureNow = CreatureX
        Set ItemNow = CreatureX.ItemInHand
        NoFail = FireTriggers(CreatureX, bdPostTurnCycle)
        For Each ItemNow In CreatureX.Items
            If ItemNow.IsReady Then
                Set CreatureNow = CreatureX
                NoFail = FireTriggers(ItemNow, bdPostTurnCycle)
            End If
        Next ItemNow
    End If
    CreatureX.HadTurn = False
    ' Remove Timed Triggers
    TurnCycleTimedTriggers CreatureX
    For Each ItemNow In CreatureX.Items
        TurnCycleTimedTriggers ItemNow
    Next ItemNow
End Sub

Private Sub TurnCycle()
    Dim NoFail As Integer, CreatureX As Creature, c As Integer
    ' Change the time first
    TurnCycleTime
    ' Cycle the Rune Pool
    TurnCycleRunes
    ' Remove Timed Triggers
    TurnCycleTimedTriggers Tome
    ' Cycle through entire Party
    For Each CreatureX In Tome.Creatures
        TurnCycleCreature CreatureX
    Next CreatureX
    ' Fire Post-TurnCycle Triggers on Encounter
    NoFail = FireTriggers(EncounterNow, bdPostTurnCycle)
    ' Remove Timed Triggers
    TurnCycleTimedTriggers EncounterNow
    ' Cycle through all Creatures in the Encounter
    For Each CreatureX In EncounterNow.Creatures
        TurnCycleCreature CreatureX
    Next CreatureX
    If picGrid.Visible = False Then
        MessageShow "", 0
    End If
    ' End Demo?
    If bdBeta = 1 Then
        TurnCycleDemo
    End If
End Sub

Private Sub TurnCycleDemo()
    Dim rc As Long
    Tome.Version = Tome.Version + 1
    If Tome.Version > bdBetaLimit Then
        DialogDM "You've reached the demo limit of " & bdBetaLimit & " Turns for this Tome."
        DialogDemo
        GameEnd False
    End If
End Sub

Private Sub TurnCycleRunes()
    Dim c As Integer, Found As Integer
    If Int(Rnd * 10) > 8 Then
        For c = 0 To 19
            Found = False
            Select Case c Mod 4
                Case 0      ' Very Rare
                    If Int(Rnd * 10) < 1 - Map.Runes(c) Then
                        Found = True
                    End If
                Case 1, 2   ' Rare
                    If Int(Rnd * 10) < 2 - Map.Runes(c) Then
                        Found = True
                    End If
                Case 3      ' Common
                    If Int(Rnd * 10) < 3 - Map.Runes(c) Then
                        Found = True
                    End If
            End Select
            If Found = True Then
                Screen.MousePointer = 11
                BorderDrawSides True, c
                BorderDrawButtons 0
                frmMain.Refresh
                PlayClickCast
                Map.Runes(c) = Map.Runes(c) + 1
            End If
        Next c
        BorderDrawSides True, -1
        BorderDrawButtons 0
        frmMain.Refresh
        Screen.MousePointer = 0
    End If
End Sub

Private Sub TurnCycleTime()
    Dim c As Integer, rc As Long
    Dim SunChange As Integer, NoFail As Integer
    ' Update the Turn, Cycle, Moon, and Year
    Tome.Turn = Tome.Turn + 1
    If Tome.Turn > 200 Then
        Tome.Turn = 1
        Tome.Cycle = Tome.Cycle + 1
        If Tome.Cycle > 50 Then
            Tome.Cycle = 1
            Tome.Moon = Tome.Moon + 1
            If Tome.Moon > 10 Then
                Tome.Moon = 1
                Tome.Year = Tome.Year + 1
                If Tome.Year > 10000 Then
                    Tome.Year = 1
                End If
            End If
        End If
    End If
    ' Update the darkness
    SunChange = 0
    If (Tome.Turn > 169 Or Tome.Turn < 31) Then
        Select Case Tome.Turn
            Case 30 ' Daylight
                SunChange = 0
            Case 23 To 29
                SunChange = 20
                If Tome.Turn = 23 Then
                    MessageShow "It's dawn....", 0
                End If
            Case 170 To 176
                SunChange = 20
                If Tome.Turn = 170 Then
                    MessageShow "It's dusk....", 0
                End If
            Case 177 To 185, 18 To 22
                SunChange = 40
            Case 186 To 199, 10 To 17
                SunChange = 60
            Case 200, 0 To 9
                SunChange = 80
                If Tome.Turn = 200 Then
                    MessageShow "It's midnight....", 0
                End If
        End Select
        If SunChange <> Darker Then
            Darker = SunChange
            LoadTileSet Darker, True
            DrawMapAll
            MessageClear
        End If
    ElseIf Darker <> 0 Then
        Darker = 0
        LoadTileSet Darker, True
        DrawMapAll
        MessageClear
    End If
    ' Show current Date at the top of the screen
    GlobalTurnName = "Turn " & Tome.Turn
    GlobalDayName = "Day " & Tome.Cycle
    GlobalMoonName = "of Moon " & Tome.Moon
    GlobalYearName = "in the Year " & Tome.Year
    ' Fire Post-TurnCycle Triggers on Party
    NoFail = FireTriggers(Tome, bdPostTurnCycle)
    BorderDrawTop
    ShowText frmMain, 0, 2, frmMain.ScaleWidth, 14, bdFontSmallWhite, _
        " ( " & GlobalTurnName & " ) ( " & GlobalDayName & " " & GlobalMoonName & " " & GlobalYearName & " ) ", True, False
    frmMain.Refresh
End Sub

Private Sub TurnCycleTimedTriggers(ObjectX As Object)
    Dim TriggerX As Trigger
    ' Subtract Charges from Timed Triggers (and Destroy if < 1)
    For Each TriggerX In ObjectX.Triggers
        If TriggerX.IsTimed And TriggerX.Turns > 0 And Not TriggerX.IsSkill Then
            TriggerX.Turns = TriggerX.Turns - 1
            If TriggerX.Turns < 1 Then
                ObjectX.RemoveTrigger "T" & TriggerX.Index
            End If
        End If
    Next TriggerX
End Sub

Private Function DoorNearBy(AtX As Integer, AtY As Integer)
    Dim c As Integer, i As Integer, x As Integer, y As Integer
    ' Look in all directions for a locked/door Tile
    DoorNearBy = False
    For c = 1 To 3
        If c > 1 Then
            x = Greatest(Least(AtX + DirX(c), Map.Width), 0)
            y = Greatest(Least(AtY + DirY(c), Map.Height), 0)
        Else
            x = AtX
            y = AtY
        End If
        ' Check all layers for a door
        For i = 0 To 2
            If DoorNearByTile(Map.Tile(i, x, y)) = True Then
                DoorNearBy = True
                Exit For
            End If
        Next i
        If DoorNearBy = True Then
            Exit For
        End If
    Next c
End Function

Private Function DoorNearByTile(Index As Integer) As Integer
    DoorNearByTile = False
    If Index > 0 Then
        If Map.Tiles("L" & Index).Chance > 0 Or Map.Tiles("L" & Index).KeyBits > 0 Then
            DoorNearByTile = True
        End If
    End If
End Function

Private Sub DoorOpen(AtX As Integer, AtY As Integer)
    Dim c As Integer, i As Integer, x As Integer, y As Integer, Found As Integer
    Dim NoFail As Integer, OpenIt As Integer, EntryPointX As EntryPoint
    Dim TileX As Tile, ItemX As Item
    Screen.MousePointer = 11
    ' Look in all directions for a locked/door Tile
    Found = False
    For c = 1 To 3
        If c > 1 Then
            x = Greatest(Least(AtX + DirX(c), Map.Width), 0)
            y = Greatest(Least(AtY + DirY(c), Map.Height), 0)
        Else
            x = AtX
            y = AtY
        End If
        ' Look at all levels
        For i = 0 To 2
            If DoorNearByTile(Map.Tile(i, x, y)) = True Then
                Set TileX = Map.Tiles("L" & Map.Tile(i, x, y))
                Found = True
                Exit For
            End If
        Next i
        If Found = True Then
            Exit For
        End If
    Next c
    ' If Found a door, then attempt to Open/Unlock it
    If Found = True Then
        ' If Locked, then attempt to unlock. Else, attempt to unstick it. Else open it.
        OpenIt = False
        If TileX.KeyBits > 0 Then
            ' Try all keys on the current Creature
            Found = False
            For Each ItemX In CreatureWithTurn.Items
                If ItemX.KeyBits > 0 Then
                    If (ItemX.KeyBits And TileX.KeyBits) = ItemX.KeyBits Then
                        Found = True
                        Exit For
                    End If
                End If
            Next ItemX
            ' If found a key, then unlock it
            If Found = True Then
                PlaySound "DoorUnlock", False
                DialogSetUp bdDlgNoReply
                DialogShow CreatureWithTurn, CreatureWithTurn.Name & " unlocked the door with the " & ItemX.Name & "."
                DialogHide
                OpenIt = True
            Else
                ' Attempt a lock pick
                GlobalPickLockChance = 0
                Set CreatureNow = CreatureWithTurn
                NoFail = FireTriggers(CreatureWithTurn, bdPrePickLock)
                For Each ItemNow In CreatureWithTurn.Items
                    If ItemNow.IsReady = True Then
                        NoFail = FireTriggers(ItemNow, bdPrePickLock)
                    End If
                Next ItemNow
                NoFail = FireTriggers(EncounterNow, bdPreUnlock)
                If Int(Rnd * 100) < GlobalPickLockChance Then
                    PlaySound "DoorUnlock", False
                    DialogSetUp bdDlgNoReply
                    DialogShow CreatureWithTurn, CreatureWithTurn.Name & " picked the lock on the door."
                    DialogHide
                    OpenIt = True
                ElseIf GlobalPickLockChance > 0 Then
                    If Int(Rnd * 100) > GlobalPickLockChance Then
                        DialogDM CreatureWithTurn.Name & " attempted to pick the lock, but jammed it shut instead!"
                        TileX.Chance = 0
                    Else
                        DialogDM CreatureWithTurn.Name & " failed to pick the lock on the door."
                    End If
                Else
                    DialogDM "The door is locked."
                End If
            End If
        ElseIf IsBetween(TileX.Chance, 1, 99) Then
            ' Try to open a stuck door
            If Int(Rnd * 100) - CreatureWithTurn.Strength < TileX.Chance Then
                PlaySound "Door", False
                DialogSetUp bdDlgNoReply
                DialogShow CreatureWithTurn, CreatureWithTurn.Name & " bashed the door open."
                DialogHide
                OpenIt = True
            Else
                DialogDM "The door is stuck shut."
            End If
        Else
            ' Open a plain door (not locked or stuck)
            PlaySound "Door", False
            OpenIt = True
        End If
        If OpenIt = True Then
            NoFail = FireTriggers(EncounterNow, bdPreOpen)
            If NoFail Then
                Map.Tile(i, x, y) = TileX.SwapTile
                MovePartySet 0, 0, Tome.MapX, Tome.MapY
            End If
        End If
    Else    ' Look for EntryPoint to Exit
        MovePartyExit
    End If
    Screen.MousePointer = 0
End Sub

Private Sub KeyBoardShortCuts(KeyCode As Integer, Shift As Integer)
    If (Shift And vbCtrlMask) > 0 Then
        Select Case KeyCode
            Case vbKeyD
                GlobalDebugMode = 1
            Case vbKeyQ
                GameEnd True
            Case vbKeyS
                TomeSavesLoad
                TomeAction = bdTomeSaveAs
                TomeSavesList 0
            Case vbKeyL
                TomeSavesLoad
                TomeAction = bdTomeSaves
                TomeSavesList 1
            Case vbKeyM
                PlayMusicState
            Case vbKeyW
                PlaySoundState
            Case vbKeyX
                GameEnd True
            Case vbKeyZ
                GameSpeed 1
        End Select
    ElseIf Shift Then
        Select Case KeyCode
            Case vbKeyLeft
                ScrollMap -1, -1
            Case vbKeyRight
                ScrollMap 1, 1
            Case vbKeyUp
                ScrollMap 1, -1
            Case vbKeyDown
                ScrollMap -1, 1
        End Select
    Else
        Select Case KeyCode
            Case vbKeyLeft
                MovePartySet 0, 0, Tome.MapX - 1, Tome.MapY
            Case vbKeyRight
                MovePartySet 0, 0, Tome.MapX + 1, Tome.MapY
            Case vbKeyUp
                MovePartySet 0, 0, Tome.MapX, Tome.MapY - 1
            Case vbKeyDown
                MovePartySet 0, 0, Tome.MapX, Tome.MapY + 1
            Case vbKeyW ' Wait
                If picGrid.Visible = True Then
                    CombatWait
                End If
            Case vbKeyL ' Listen
                If picGrid.Visible = False Then
                    DoorListen
                End If
            Case vbKeyT ' Talk
                TalkSetup
            Case vbKeyK ' Skills
                If CreatureWithTurn.HPNow > 0 Then
                    MenuSkillLoad
                    MenuSkillShow 1
                Else
                    DialogDM CreatureWithTurn.Name & " is dead."
                End If
            Case vbKeyZ ' Status
                InvTopIndex = 0
                InventoryShow bdInvStatus
                picInventory.Visible = True
                picInventory.ZOrder 0
                picInventory.SetFocus
            Case vbKeyE ' Equip
                InvTopIndex = 0
                InventoryShow bdInvItems
                picInventory.Visible = True
                picInventory.ZOrder 0
                picInventory.SetFocus
            Case vbKeyS
                MenuNow = bdMenuSearch
                DoAction bdMenuActionDefault
            Case vbKeyI
                MenuNow = bdMenuInventory
                DoAction bdMenuActionDefault
            Case vbKeyJ
                Select Case JournalMode
                    Case 1      ' Quests
                        JournalQuestsLoad
                    Case 2      ' Map
                    Case Else   ' Journal Entries
                        JournalEntryLoad
                End Select
                JournalShow
            Case vbKeyO
                DoorOpen Tome.MapX, Tome.MapY
            Case vbKeyD
            Case vbKeyReturn
                If ButtonList(0) = "Save" Then
                    ConvoAction = 1
                Else
                    ConvoAction = 0
                End If
            Case vbKeyEscape
                If picGrid.Visible = True And (MenuNow = bdMenuTargetCreature Or MenuNow = bdMenuTargetAny Or MenuNow = bdMenuTargetParty) Then
                    ConvoAction = 0
                    MenuNow = bdMenuDefault
                    CombatDraw
                Else
                    MenuShow
                End If
        End Select
    End If
End Sub

Private Sub ExamineItem(ItemX As Item)
    Dim NoFail As Integer, TriggerX As Trigger, ItemZ As Item, Found As Integer
    Dim Text As String, c As Integer
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = ItemX
    NoFail = FireTriggers(CreatureNow, bdPreExamine)
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = ItemX
    NoFail = FireTriggers(ItemX, bdPreExamine)
    If NoFail Then
        If ItemX.UseDescription = True Then
            DialogItem ItemX, ItemX.Comments
        ElseIf ItemX.WearType < 10 Then   ' Potential Armor
            Select Case ItemX.WearType
                Case 0  ' Body
                    Text = "on the body"
                Case 1  ' Helm
                    Text = "on the head"
                Case 2  ' Glove
                    Text = "on the hand"
                Case 3 ' Bracelet
                    Text = "on the wrist"
                Case 4  ' BackPack
                    Text = "on the back"
                Case 5  ' Shield
                    Text = "on the arm"
                Case 6  ' Boots
                    Text = "on the feet"
                Case 7 ' Necklace
                    Text = "around the neck"
                Case 8 ' Belt
                    Text = "around the waist"
                Case 9 ' Ring
                    Text = "on a finger"
            End Select
            DialogItem ItemX, "This " & ItemX.Name & " is worn " & Text & " and absorbs up to " & ItemX.Resistance & "% damage."
        ElseIf ItemX.Damage > 0 Then    ' Potential Weapon
            Text = (ItemX.Damage - 1) Mod 5 + 1 & "d" & Int(((ItemX.Damage - 1) Mod 25) / 5) * 2 + 4
            If ItemX.Damage - 1 > 24 Then
                Text = Text & "+" & Int((ItemX.Damage - 1) / 25)
            End If
            If ItemX.WearType = 11 Then    ' Two-Handed
                DialogItem ItemX, "This " & ItemX.NameText & " requires two hands to use and does " & Text & " in damage."
            Else
                DialogItem ItemX, "This " & ItemX.NameText & " does " & Text & " in damage."
            End If
        ElseIf ItemX.Capacity = 0 Then
            DialogItem ItemX, CreatureWithTurn.Name & " sees nothing unusual about the " & ItemX.Name & "."
        End If
        ' Open the Item (if applicable)
        If ItemX.Capacity > 0 Then
            ' Unlock the Item if Locked
            If SetUpItemFamily(ItemX.Family) = "Locked" Or SetUpItemFamily(ItemX.Family) = "Jammed Shut" Then
                ' Try to find a key on the CreatureWithTurn
                Found = False
                For Each ItemZ In CreatureWithTurn.Items
                    If ItemZ.KeyBits > 0 Then
                        ' Make sure KeyBits match, not the same Item and the Key does not have Capacity (so is not another chest with same lock).
                        If (ItemZ.KeyBits And ItemX.KeyBits) = ItemZ.KeyBits And (ItemZ.Index <> ItemX.Index Or ItemZ.Name <> ItemX.Name) And ItemZ.Capacity = 0 Then
                            Found = True
                            Exit For
                        End If
                    End If
                Next ItemZ
                ' If found a key, open the Item
                If Found = True Then
                    ItemX.Family = bdNone
                    DialogDM CreatureWithTurn.Name & " unlocked the " & ItemX.Name & " with the " & ItemZ.Name & "."
                Else
                    ' Else try to pick the lock or bash it open
                    GlobalPickLockChance = 0
                    ' If Jammed Shut, then chance is -100
                    If SetUpItemFamily(ItemX.Family) = "Jammed Shut" Then
                        GlobalPickLockChance = -100
                    End If
                    Set CreatureNow = CreatureWithTurn
                    Set ItemNow = CreatureWithTurn.ItemInHand
                    Set ItemTarget = ItemX
                    NoFail = FireTriggers(CreatureNow, bdPrePickLock)
                    For Each ItemNow In CreatureWithTurn.Items
                        If ItemNow.IsReady = True Then
                            NoFail = FireTriggers(ItemNow, bdPrePickLock)
                        End If
                    Next ItemNow
                    Set CreatureNow = CreatureWithTurn
                    Set ItemNow = ItemX
                    NoFail = FireTriggers(ItemNow, bdPreUnlock)
                    If GlobalPickLockChance > 0 Then
                        DialogSetUp bdDlgNoReply
                        DialogSetButton 3, "Bash"
                        DialogSetButton 2, "Pick"
                        DialogSetButton 1, "Done"
                    Else
                        DialogSetUp bdDlgNoReply
                        DialogSetButton 2, "Bash"
                        DialogSetButton 1, "Done"
                    End If
                    DialogShow "DM", "The " & ItemX.Name & " is locked."
                    If ConvoAction = 0 Then
                        ' If you attempt to bash, then you could damage the contents
                        For Each ItemZ In ItemX.Items
                            If Mid(ItemX.Name, 1, 7) = "Damaged" Then
                                ItemX.RemoveItem "I" & ItemZ.Index
                                ItemX.AddItem.Name = "Damaged Junk"
                            ElseIf SetUpItemFamily(ItemZ.Family) = "Fragile" Then
                                If Int(Rnd * 100) < 50 Then
                                    ItemZ.Value = 1
                                    ItemZ.Name = "Damaged " & ItemZ.Name
                                End If
                            ElseIf SetUpItemFamily(ItemZ.Family) <> "Durable" And ItemZ.IsMoney = False Then
                                If Int(Rnd * 100) < 10 Then
                                    ItemZ.Value = 1
                                    ItemZ.Name = "Damaged " & ItemZ.NameText
                                End If
                            End If
                        Next ItemZ
                        If Int(Rnd * 100) < CreatureWithTurn.Strength * 2 Then
                            DialogDM CreatureWithTurn.Name & " sucessfully bashed open the " & ItemX.Name & "."
                            ItemX.Family = bdNone
                        Else
                            DialogDM CreatureWithTurn.Name & " failed to bash open the " & ItemX.Name & "."
                        End If
                    ElseIf GlobalPickLockChance > 0 And ConvoAction = 1 Then
                        If Int(Rnd * 100) < GlobalPickLockChance Then
                            DialogDM CreatureWithTurn.Name & " sucessfully picked the lock on the " & ItemX.Name & "."
                            ItemX.Family = bdNone
                        ElseIf Int(Rnd * 100) > GlobalPickLockChance Then
                            DialogDM CreatureWithTurn.Name & " failed to pick the lock and jams shut the " & ItemX.Name & "!"
                            ItemX.Family = 16   ' Jammed Shut
                        Else
                            DialogDM CreatureWithTurn.Name & " failed to pick the lock on the " & ItemX.Name & "."
                        End If
                    End If
                End If
            End If
            ' Open the Item if not Locked
            If SetUpItemFamily(ItemX.Family) <> "Locked" And SetUpItemFamily(ItemX.Family) <> "Jammed Shut" Then
                NoFail = FireTriggers(ItemX, bdPreOpen)
                If NoFail Then
                    InventoryContainerShow ItemX
                End If
            End If
        End If
        DialogHide
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = ItemX
        NoFail = FireTriggers(ItemX, bdPostExamine)
        Set CreatureNow = CreatureWithTurn
        Set ItemNow = ItemX
        NoFail = FireTriggers(CreatureNow, bdPostExamine)
    End If
End Sub

Private Sub InventoryContainerShow(ContainerX As Item)
    Dim c As Integer, rc As Long, ItemX As Item, yOffSet As Integer
    Dim x As Integer, y As Integer, Width As Integer, Height As Integer
    Screen.MousePointer = 11
    ' If a Container is already open, close it first
    If picContainer.Visible = True Then
        InventoryContainerClose
    End If
    ' Set up the new container
    Set InvContainer = ContainerX
    InvContainer.Selected = True
    picContainer.Cls
    ' Show header
    ShowText picContainer, 0, 12, picContainer.Width, 14, bdFontElixirWhite, InvContainer.Name, True, False
    ' Clear current locations
    For c = 0 To 80
        InvC(c) = -1
    Next c
    ' Show all Items (those with a spot first, without a spot second)
    InvTooMany = False
    For Each ItemX In InvContainer.Items
        If ItemX.Selected = False Then
            LoadItemPic ItemX
            InventoryFindSpot ItemX, 1, 80, 8, InvC()
            ' Draw Item in Inventory (if have a spot to display)
            If ItemX.InvSpot > 0 Then
                ' Configure Width and Height
                Width = ItemPicWidth(ItemX.Pic)
                Height = ItemPicHeight(ItemX.Pic)
                ' Set location on Search box
                x = 23 + ((ItemX.InvSpot - 1) Mod 8) * 34
                y = 45 + Int((ItemX.InvSpot - 1) / 8) * 34
                ' Paint the Item picture
                rc = BitBlt(picContainer.hdc, x, y, Width, Height - yOffSet, _
                    picItem.hdc, 64 * ItemX.Pic - 64, 96, SRCAND)
                rc = BitBlt(picContainer.hdc, x, y, Width, Height - yOffSet, _
                    picItem.hdc, 64 * ItemX.Pic - 64, 0, SRCPAINT)
                If ItemX.Capacity > 0 And yOffSet = 0 Then
                    ShowText picContainer, x, y, Width, 10, bdFontSmallWhite, "(" & ItemX.Items.Count & ")", 1, False
                End If
                If ItemX.Count > 1 Then
                    ShowText picContainer, x, y + Height - 10, Width, 10, bdFontSmallWhite, ItemX.Count, True, False
                End If
            Else
                InvTooMany = True
            End If
        End If
    Next ItemX
    ' Show Buttons
    If InvTooMany = True Then
        ShowButton picContainer, picSearch.ScaleWidth - 294, picSearch.ScaleHeight - 30, "More", False
    End If
    ShowButton picContainer, picSearch.ScaleWidth - 198, picSearch.ScaleHeight - 30, "Empty", False
    ShowButton picContainer, picSearch.ScaleWidth - 102, picSearch.ScaleHeight - 30, "Done", False
    picContainer.Left = 0
    picContainer.Top = frmMain.ScaleHeight - 48 - picMenu.ScaleHeight - picContainer.ScaleHeight
    ' Search gets the focus however
    picContainer.Visible = True
    picContainer.ZOrder 0
    picContainer.SetFocus
    Screen.MousePointer = 0
 End Sub

Private Function DropItem(FromChar As Creature, FromList As Integer, FromContainer As Integer, ItemToDrop As Item) As Integer
    Dim c As Integer, NoFail As Integer, ItemX As Item
    ' Set up for Triggers
    Set CreatureNow = FromChar
    Set ItemNow = ItemToDrop
    ' Unready (if necessary)
    DropItem = UnReadyItem(FromChar, ItemToDrop)
    If DropItem = False Then
        Exit Function
    End If
    Set CreatureNow = FromChar
    Set ItemNow = ItemToDrop
    NoFail = FireTriggers(ItemToDrop, bdPreDropItem)
    If NoFail Then
        ' If above checks ok, drop item between characters/lists
        If FromList = bdInvContainer Then
'            Containers("I" & FromContainer - 1).ItemX.RemoveItem "I" & ItemToDrop.Index
        Else
            FromChar.RemoveItem "I" & ItemToDrop.Index
        End If
        ' Create encounter on map if necessary
        If Map.EncPointer(Tome.MapX, Tome.MapY) = 0 Then
            Set EncounterNow = Map.AddEncounter
            Map.EncPointer(Tome.MapX, Tome.MapY) = EncounterNow.Index
        End If
        Set ItemX = EncounterNow.AddItem
        ItemX.Copy ItemToDrop
        PositionItem Map, EncounterNow, ItemX
        NoFail = FireTriggers(ItemToDrop, bdPostDropItem)
        DropItem = True
    Else
        DropItem = False
    End If
End Function

Private Function DestroyItem(FromChar As Creature, ItemToDestroy As Item) As Integer
    ' Unready (if necessary)
    If UnReadyItem(FromChar, ItemToDestroy) Then
        ' If above checks ok, drop item between characters/lists
        FromChar.RemoveItem "I" & ItemToDestroy.Index
        DestroyItem = True
    Else
        DestroyItem = False
    End If
End Function

Private Sub GameEnd(AskToEnd As Integer)
    Dim c As Integer
    ' Ask if really wish to stop
    picMainMenu.Visible = False
    If AskToEnd = True Then
        DialogSetUp bdDlgNoReply
        DialogSetButton 1, "No"
        DialogSetButton 2, "Yes"
        DialogShow "DM", "Do you really wish to quit this game?"
        DialogHide
    End If
    If ConvoAction = 0 Or AskToEnd = False Then
        GameClear
        ' Back to Main Menu
        Screen.MousePointer = 0
        picMenu.Visible = False
        Frozen = True
        frmMain.Cls
        BorderDrawAll False
        TomeMenu = bdNone
        picMainMenu.Visible = True
        frmMain.Refresh
    Else
        Frozen = False
    End If
End Sub

Private Sub GameClear()
    Dim c As Integer
    ' If in Combat, then End it
    If picGrid.Visible = True Then
        CombatEnd False
    End If
    ' Stop current song that is playing
    Screen.MousePointer = 11
    MessageShow "Clearing Map.", 0
    MediaPlayerMusic.Stop
'    c = mciSendString("close songnow", 0&, 0, 0)
    ' Clear Map and CreatureWithTurn Pics
    picMap.Cls
    ' Hide any stray DialogBrief
    picDialogBrief.Visible = False
    tmrDialogBrief.Enabled = False
    ' Reset Tome, Area and Map
    Set Tome = New Tome
    MessageShow "Clearing Map..", 0
    Set Area = New Area
    MessageShow "Clearing Map...", 0
    Set Map = New Map
    MessageShow "Clearing Map....", 0
    Set EncounterNow = New Encounter
End Sub

Public Sub PlaySFXItem(CreatureX As Creature)
    Dim ItemX As Item
    Set ItemX = CreatureX.ItemInHand
    If ItemX.IsShooter = True And CreatureX.ItemMaxRange > 1 Then
        If ItemX.ShootType = 0 Or ItemX.ShootType = 1 Then       ' Arrow (Short/Long) for Ammo
            PlaySound "arrow.wav", False
            PlaySFX "arrow.bmp", bdSFXFromCenter, bdSFXFling, bdSFXFast, 0
        ElseIf ItemX.ShootType = 2 Or ItemX.ShootType = 3 Then   ' Sling/Illusion
        ElseIf ItemX.ShootType = 4 Or ItemX.ShootType = 5 Then   ' Gun/Bullet
        ElseIf ItemX.ShootType = 6 Or ItemX.ShootType = 7 Then  ' Energy High/Low
        End If
    End If
End Sub

Public Sub PlaySFX(PictureFile As String, FromLoc As Integer, _
    WithStyle As Integer, Speed As Integer, Frames As Integer)
    ' Plays SFX in Combat. Flip = 0 if left to right, Or 1 if right to left
    ' Speed is 0 (Fast), 1 (Medium) or 2 (Slow)
    Dim c As Integer, i As Integer, rc As Integer, Pic As Integer
    Dim Width As Integer, Height As Integer, Flip As Integer
    Dim FromX As Integer, FromY As Integer, ToX As Integer, ToY As Integer
    Dim FromWidth As Double, ToWidth As Double
    Dim Cels As Integer, RateX As Integer, RateY As Integer
    ' If not in Combat, then return immediately
    If picGrid.Visible = False Then
        Exit Sub
    End If
    ' Load SFX picture file. If can't find it, then exit.
    Pic = LoadSFXPic(PictureFile)
    If Pic < 0 Then
        Exit Sub
    End If
    ' Set animate parameters
    Frames = Greatest(Frames, 1)
    Width = (picSFXPic(Pic).Width / Frames) / 2: Height = picSFXPic(Pic).Height / 2
    picTmp.Width = Width: picTmp.Height = Height
    ' Compute FromX,Y and ToX,Y
    GridToCursor FromX, FromY, CreatureWithTurn.Row, CreatureWithTurn.Col, FromWidth
    GridToCursor ToX, ToY, CreatureTarget.Row, CreatureTarget.Col, ToWidth
    ToY = ToY - (picCPic(CreatureTarget.Pic).Height + Height) / 4
    ToX = ToX + (ToWidth - Width) / 2
    If FromLoc = bdSFXFromHead Then
        FromY = FromY - (picCPic(CreatureWithTurn.Pic).Height / 2) + CreatureWithTurn.FaceTop * PicSize
        FromX = FromX + CreatureWithTurn.FaceLeft * PicSize - Width
    Else
        FromY = FromY - Int(picCPic(CreatureWithTurn.Pic).Height / 4)
        FromX = FromX + (FromWidth - Width) / 2
    End If
    Cels = Greatest(CInt(Sqr((ToX - FromX) ^ 2 + (ToY - FromY) ^ 2) / Width) * 2, 1) * 2
    RateX = (ToX - FromX) / Cels
    RateY = (ToY - FromY) / Cels
    ' If CreatureTarget to the left of CreatureWithTurn, then Flip
    If CreatureTarget.Col < CreatureWithTurn.Col Then
        Flip = picSFXPic(Pic).Width / 2
    Else
        Flip = 0
    End If
    ' Animate to Combat screen
    Select Case WithStyle
        Case bdSFXFling
            i = 0
            Cels = Cels / 2: RateX = RateX * 2: RateY = RateY * 2
            For c = 0 To Cels
                rc = BitBlt(picTmp.hdc, 0, 0, Width, Height, _
                    picGrid.hdc, FromX + c * RateX, FromY + c * RateY, SRCCOPY)
                picTmp.Refresh
                i = LoopNumber(0, Frames - 1, i, 1)
                rc = BitBlt(picGrid.hdc, FromX + c * RateX, FromY + c * RateY, _
                    Width, Height, picSFXPic(Pic).hdc, i * Width + Flip, Height, SRCAND)
                rc = BitBlt(picGrid.hdc, FromX + c * RateX, FromY + c * RateY, _
                    Width, Height, picSFXPic(Pic).hdc, i * Width + Flip, 0, SRCPAINT)
                picGrid.Refresh
                Select Case Speed
                    Case 0  ' Fast
                        GameDelay 5000
                    Case 1  ' Medium
                        GameDelay 1700
                    Case 2  ' Slow
                        GameDelay 500
                End Select
                rc = BitBlt(picGrid.hdc, FromX + c * RateX, FromY + c * RateY, _
                    Width, Height, picTmp.hdc, 0, 0, SRCCOPY)
            Next c
        Case bdSFXStream
            i = 0
            For c = 0 To Cels
                i = LoopNumber(0, Frames - 1, i, 1)
                rc = BitBlt(picGrid.hdc, FromX + c * RateX, FromY + c * RateY, _
                    Width, Height, picSFXPic(Pic).hdc, i * Width + Flip, Height, SRCAND)
                rc = BitBlt(picGrid.hdc, FromX + c * RateX, FromY + c * RateY, _
                    Width, Height, picSFXPic(Pic).hdc, i * Width + Flip, 0, SRCPAINT)
                picGrid.Refresh
                Select Case Speed
                    Case 0  ' Fast
                        GameDelay 3000
                    Case 1  ' Medium
                        GameDelay 1000
                    Case 2  ' Slow
                        GameDelay 300
                End Select
            Next c
            CombatDraw
        Case bdSFXDown
            FromX = ToX: FromY = 0: Flip = 0
            Cels = Greatest(CInt(Sqr((ToX - FromX) ^ 2 + (ToY - FromY) ^ 2) / Width) * 2, 1)
            Cels = Cels * (Speed + 1)
            RateX = (ToX - FromX) / Cels
            RateY = (ToY - FromY) / Cels
            i = 0
            For c = 0 To Cels
                i = LoopNumber(0, Frames - 1, i, 1)
                rc = BitBlt(picGrid.hdc, FromX + c * RateX, FromY + c * RateY, _
                    Width, Height, picSFXPic(Pic).hdc, i * Width + Flip, Height, SRCAND)
                rc = BitBlt(picGrid.hdc, FromX + c * RateX, FromY + c * RateY, _
                    Width, Height, picSFXPic(Pic).hdc, i * Width + Flip, 0, SRCPAINT)
                picGrid.Refresh
                Select Case Speed
                    Case 0  ' Fast
                        GameDelay 1000
                    Case 1  ' Medium
                        GameDelay 300
                    Case 2  ' Slow
                        GameDelay 100
                End Select
            Next c
            CombatDraw
        Case bdSFXBurstHere
            For i = 0 To Frames - 1
                rc = BitBlt(picTmp.hdc, 0, 0, Width, Height, picGrid.hdc, FromX, FromY, SRCCOPY)
                picTmp.Refresh
                rc = BitBlt(picGrid.hdc, FromX, FromY, Width, Height, _
                    picSFXPic(Pic).hdc, i * Width + Flip, Height, SRCAND)
                rc = BitBlt(picGrid.hdc, FromX, FromY, Width, Height, _
                    picSFXPic(Pic).hdc, i * Width + Flip, 0, SRCPAINT)
                picGrid.Refresh
                Select Case Speed
                    Case 0  ' Fast
                        GameDelay 1000
                    Case 1  ' Medium
                        GameDelay 300
                    Case 2  ' Slow
                        GameDelay 100
                End Select
                rc = BitBlt(picGrid.hdc, FromX, FromY, Width, Height, _
                    picTmp.hdc, 0, 0, SRCCOPY)
            Next i
        Case bdSFXBurstThere
            For i = 0 To Frames - 1
                rc = BitBlt(picTmp.hdc, 0, 0, Width, Height, _
                    picGrid.hdc, ToX, ToY, SRCCOPY)
                picTmp.Refresh
                rc = BitBlt(picGrid.hdc, ToX, ToY, Width, Height, _
                    picSFXPic(Pic).hdc, i * Width + Flip, Height, SRCAND)
                rc = BitBlt(picGrid.hdc, ToX, ToY, Width, Height, _
                    picSFXPic(Pic).hdc, i * Width + Flip, 0, SRCPAINT)
                picGrid.Refresh
                Select Case Speed
                    Case 0  ' Fast
                        GameDelay 1000
                    Case 1  ' Medium
                        GameDelay 300
                    Case 2  ' Slow
                        GameDelay 100
                End Select
                rc = BitBlt(picGrid.hdc, ToX, ToY, Width, Height, _
                    picTmp.hdc, 0, 0, SRCCOPY)
            Next i
    End Select
    picGrid.Refresh
    Screen.MousePointer = 0
End Sub

Private Sub ResizeForm()
    Dim x As Integer, y As Integer
    ' Size and Place Menu
    picMenu.Width = 32 + 5 * (90 + 32): picMenu.Height = 84
    picMenu.Top = frmMain.ScaleHeight - picMenu.Height - 16
    picMenu.Left = (frmMain.ScaleWidth - picMenu.Width) / 2
    picMenu.Visible = False
    ' Load the Interface
    OptionsLoad True
    GameInterfaceLoad True
    ' Place and Size Borders (Not in Game)
    BorderDrawAll False
    ' Place and Size Map
    picBox.Top = 16: picBox.Left = 32
    picBox.Height = frmMain.ScaleHeight - picMenu.Height - 64
    picBox.Width = frmMain.ScaleWidth - 64
    picMap.Top = 0: picMap.Left = 0
    picMap.Height = Int(picBox.Height / 48) * 48 + 48
    picMap.Width = Int(picBox.Width / 96) * 96 + 96
    ' Place Combat Boxes
    picGrid.Top = 0: picGrid.Left = 0
    picGrid.Height = picBox.Height: picGrid.Width = picBox.Width
    picToHit.Top = frmMain.ScaleHeight - picToHit.Height - 16
    picToHit.Left = (frmMain.ScaleWidth - picToHit.Width) / 2
    ' Place Inventory Box
    picInventory.Top = (picBox.ScaleHeight - picInventory.ScaleHeight) / 2
    picInventory.Left = (frmMain.ScaleWidth - picInventory.ScaleWidth) / 2
    ' Place Search box
    picSearch.Top = (picBox.ScaleHeight - picSearch.ScaleHeight) / 2
    picSearch.Left = (frmMain.ScaleWidth - picSearch.ScaleWidth) / 2
    ' Place Talk box
    picTalk.Top = (picBox.ScaleHeight - picTalk.ScaleHeight) / 2
    picTalk.Left = (frmMain.ScaleWidth - picTalk.ScaleWidth) / 2
    ' Place Convo box
    picConvo.Left = (frmMain.ScaleWidth - picConvo.ScaleWidth) / 2
    ' Place BuySell box
    picBuySell.Top = (picBox.ScaleHeight - picBuySell.ScaleHeight) / 2
    picBuySell.Left = (frmMain.ScaleWidth - picBuySell.ScaleWidth) / 2
    ' Place Journal Box
    picJournal.Top = (picBox.ScaleHeight - picJournal.ScaleHeight) / 2
    picJournal.Left = (frmMain.ScaleWidth - picJournal.ScaleWidth) / 2
    ' Place Main Menu
    picMainMenu.Top = (frmMain.ScaleHeight - picMainMenu.Height) / 2
    picMainMenu.Left = (frmMain.ScaleWidth - picMainMenu.Width) / 2
    picMainMenu.ZOrder 0
    ' Place New Tome
    picTomeNew.Top = (frmMain.ScaleHeight - picTomeNew.ScaleHeight) / 2
    picTomeNew.Left = (frmMain.ScaleWidth - picTomeNew.Width) / 2
    picTomeNew.ZOrder 0
    ' Refresh
    frmMain.Refresh
End Sub

Public Sub DrawMapAll()
    ' If TileSet is not loaded, load it now
    If TileSetLoaded <> Map.PictureFile Then
        LoadTileSet Darker, False
        LoadTileSetMicro
        MicroMapLeft = Map.Left: MicroMapTop = Map.Top
    End If
    ' Draw map
    Screen.MousePointer = 11
    DrawMapRegion 0, 0, picMap.ScaleHeight, picMap.ScaleWidth
    picMap.SetFocus
    Screen.MousePointer = 0
End Sub

Private Sub BorderDrawTop()
    Dim rc As Long, c As Integer
    ' Top
    For c = 0 To Int(frmMain.ScaleWidth / bdIntWidth)
        rc = BitBlt(frmMain.hdc, c * bdIntWidth, 0, _
            bdIntWidth, bdIntHeight, picMisc.hdc, 38, 180, SRCCOPY)
    Next c
    ' Top Corners
    rc = BitBlt(frmMain.hdc, 0, 0, _
        bdIntHeight * 2, bdIntHeight, picMisc.hdc, 139, 180, SRCCOPY)
    rc = BitBlt(frmMain.hdc, frmMain.ScaleWidth - bdIntHeight * 2, 0, _
        bdIntHeight * 2, bdIntHeight, picMisc.hdc, 139, 180, SRCCOPY)
End Sub

Private Sub BorderDrawBottom()
    Dim rc As Long, c As Integer
    ' Bottom
    For c = 0 To Int(frmMain.ScaleWidth / bdIntWidth)
        rc = BitBlt(frmMain.hdc, c * bdIntWidth, frmMain.ScaleHeight - bdIntHeight, _
            bdIntWidth, bdIntHeight, picMisc.hdc, 38, 180, SRCCOPY)
    Next c
    ' Bottom Corners
    rc = BitBlt(frmMain.hdc, 0, frmMain.ScaleHeight - bdIntHeight, _
        bdIntHeight * 2, bdIntHeight, picMisc.hdc, 139, 180, SRCCOPY)
    rc = BitBlt(frmMain.hdc, frmMain.ScaleWidth - bdIntHeight * 2, frmMain.ScaleHeight - bdIntHeight, _
        bdIntHeight * 2, bdIntHeight, picMisc.hdc, 139, 180, SRCCOPY)
End Sub

Private Sub BorderDrawSides(InGame As Integer, ShowRune As Integer)
    Dim rc As Long, c As Integer, x As Integer, y As Integer, fx As Integer, fy As Integer
    ' Left and Right
    For c = 0 To Int(frmMain.ScaleHeight / bdIntWidth)
        rc = BitBlt(frmMain.hdc, 0, 16 + c * bdIntWidth, _
            bdIntHeight * 2, Width, picMisc.hdc, 139, 89, SRCCOPY)
        rc = BitBlt(frmMain.hdc, frmMain.ScaleWidth - bdIntHeight * 2, 16 + c * bdIntWidth, _
            bdIntHeight * 2, bdIntWidth, picMisc.hdc, 139, 89, SRCCOPY)
    Next c
    ' If InGame then Draw Rune Pool
    If InGame = True And Map.IsNoRunes = False Then
        ' Draw number of Runes available
        For c = 0 To 19
            If c > 9 Then
                x = frmMain.ScaleWidth - 32: y = (c - 10) * 32 + 16
                fx = c * 32 - 320
                fy = 32
            Else
                x = 0: y = c * 32 + 16
                fx = c * 32
                fy = 0
            End If
            If c = ShowRune Then
                rc = BitBlt(frmMain.hdc, x, y, 32, 32, _
                    picRuneSet.hdc, fx, fy + 128, SRCCOPY)
                ShowText frmMain, x, y + 22, 32, 10, bdFontSmallWhite, Format(Map.Runes(c)), True, False
            ElseIf Map.Runes(c) > 0 Then
                rc = BitBlt(frmMain.hdc, x, y, 32, 32, _
                    picRuneSet.hdc, fx, fy, SRCCOPY)
                ShowText frmMain, x, y + 22, 32, 10, bdFontSmallWhite, Format(Map.Runes(c)), True, False
            Else
                rc = BitBlt(frmMain.hdc, x, y, 32, 32, _
                    picRuneSet.hdc, fx, fy + 64, SRCCOPY)
                ShowText frmMain, x, y + 22, 32, 10, bdFontSmallWhite, "-", True, False
            End If
        Next c
    End If
    ' Bottom Corners
    rc = BitBlt(frmMain.hdc, 0, frmMain.ScaleHeight - bdIntHeight, _
        bdIntHeight * 2, bdIntHeight, picMisc.hdc, 139, 180, SRCCOPY)
    rc = BitBlt(frmMain.hdc, frmMain.ScaleWidth - bdIntHeight * 2, frmMain.ScaleHeight - bdIntHeight, _
        bdIntHeight * 2, bdIntHeight, picMisc.hdc, 139, 180, SRCCOPY)
End Sub

Private Sub BorderDrawButtons(ButtonDown As Integer)
    Dim rc As Long, c As Integer, y As Integer, Text As String
    ' Middle
    For c = 0 To Int(frmMain.ScaleWidth / bdIntWidth)
        rc = BitBlt(frmMain.hdc, c * bdIntWidth, frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 3, _
            bdIntWidth, bdIntHeight, picMisc.hdc, 38, 180, SRCCOPY)
        rc = BitBlt(frmMain.hdc, c * bdIntWidth, frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 2, _
            bdIntWidth, bdIntHeight, picMisc.hdc, 38, 180, SRCCOPY)
    Next c
    ' Draw Buttons
    y = frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 3 + 7
    ' Display an Item Hint if needed
    If ButtonDown = -1 Then
        ShowText frmMain, 40, y, picInventory.ScaleWidth - 80, 14, bdFontNoxiousWhite, ItemNow.Hint, True, False
    ElseIf ButtonDown < -1 Then
        Select Case Abs(ButtonDown + 2)
            Case 0: Text = "Blood"
            Case 1: Text = "Bile"
            Case 2: Text = "Oil"
            Case 3: Text = "Nectar"
            Case 4: Text = "Fire"
            Case 5: Text = "Earth"
            Case 6: Text = "Water"
            Case 7: Text = "Air"
            Case 8: Text = "Time"
            Case 9: Text = "Moon"
            Case 10: Text = "Sun"
            Case 11: Text = "Space"
            Case 12: Text = "Insect"
            Case 13: Text = "Man"
            Case 14: Text = "Animal"
            Case 15: Text = "Fish"
            Case 16: Text = "Twilight"
            Case 17: Text = "Abyss"
            Case 18: Text = "Eternium"
            Case 19: Text = "Dreams"
        End Select
        ShowText frmMain, 40, y, picInventory.ScaleWidth - 80, 14, bdFontNoxiousWhite, Map.Runes(Abs(ButtonDown + 2)) & " " & Text & " Rune for Spells", True, False
    Else
        If picGrid.Visible = True Then
            ShowButton frmMain, 40, y, "Equip", (ButtonDown = 1)
            ShowButton frmMain, 138, y, "Talk", (ButtonDown = 2)
            ShowButton frmMain, 236, y, "Defend", (ButtonDown = 3)
            ShowButton frmMain, 334, y, "Wait", (ButtonDown = 4)
            ShowButton frmMain, 432, y, "Flee", (ButtonDown = 5)
        Else
            ShowButton frmMain, 40, y, "Equip", (ButtonDown = 1)
            ShowButton frmMain, 138, y, "Talk", (ButtonDown = 2)
            ShowButton frmMain, 236, y, "Search", (ButtonDown = 3)
            ShowButton frmMain, 334, y, "Listen", (ButtonDown = 4)
            ShowButton frmMain, 432, y, "Open", (ButtonDown = 5)
        End If
    End If
    ' Draw skill buttons
    ShowText frmMain, 528, y, frmMain.ScaleWidth - 136 - 528, 14, bdFontElixirWhite, CreatureWithTurn.Name, 1, False
    ShowButton frmMain, frmMain.ScaleWidth - 130, y, "Skills", (ButtonDown = 6)
    ' Draw the Menu (Button 7) and Journal (Button 8) Orbs
    If ButtonDown = 7 Then
        rc = BitBlt(frmMain.hdc, 0, frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 3, 32, 32, _
            picMisc.hdc, 32, 147, SRCCOPY)
        rc = BitBlt(frmMain.hdc, frmMain.ScaleWidth - 32, frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 3, 32, 32, _
            picMisc.hdc, 64, 147, SRCCOPY)
    ElseIf ButtonDown = 8 Then
        rc = BitBlt(frmMain.hdc, 0, frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 3, 32, 32, _
            picMisc.hdc, 0, 147, SRCCOPY)
        rc = BitBlt(frmMain.hdc, frmMain.ScaleWidth - 32, frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 3, 32, 32, _
            picMisc.hdc, 96, 147, SRCCOPY)
    Else
        rc = BitBlt(frmMain.hdc, 0, frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 3, 32, 32, _
            picMisc.hdc, 0, 147, SRCCOPY)
        rc = BitBlt(frmMain.hdc, frmMain.ScaleWidth - 32, frmMain.ScaleHeight - picMenu.ScaleHeight - bdIntHeight * 3, 32, 32, _
            picMisc.hdc, 64, 147, SRCCOPY)
    End If
    ' Fill in around menu sides
    If picGrid.Visible = False Then
        rc = BitBlt(frmMain.hdc, 32, frmMain.ScaleHeight - picMenu.ScaleHeight - 16, (frmMain.ScaleWidth - picMenu.ScaleWidth - 64) / 2, picMenu.ScaleHeight, picConvoBottom.hdc, 0, 6, SRCCOPY)
        rc = BitBlt(frmMain.hdc, 32 + (frmMain.ScaleWidth - picMenu.ScaleWidth - 64) / 2 + picMenu.ScaleWidth, frmMain.ScaleHeight - picMenu.ScaleHeight - 16, (frmMain.ScaleWidth - picMenu.ScaleWidth - 64) / 2, picMenu.ScaleHeight, picConvoBottom.hdc, 0, 6, SRCCOPY)
    Else
        rc = BitBlt(frmMain.hdc, 32, frmMain.ScaleHeight - picToHit.ScaleHeight - 16, (frmMain.ScaleWidth - picToHit.ScaleWidth - 64) / 2, picToHit.ScaleHeight, picConvoBottom.hdc, 0, 6, SRCCOPY)
        rc = BitBlt(frmMain.hdc, 32 + (frmMain.ScaleWidth - picToHit.ScaleWidth - 64) / 2 + picToHit.ScaleWidth, frmMain.ScaleHeight - picToHit.ScaleHeight - 16, (frmMain.ScaleWidth - picToHit.ScaleWidth - 64) / 2, picToHit.ScaleHeight, picConvoBottom.hdc, 0, 6, SRCCOPY)
    End If
End Sub

Private Sub BorderDrawAll(InGame As Integer)
    Dim i As Integer, rc As Long, x As Integer, y As Integer
    Dim Width As Integer, Height As Integer
    BorderDrawTop
    BorderDrawBottom
    BorderDrawSides InGame, -1
    Width = 90: Height = 16
    If InGame = True Then
        BorderDrawButtons 0
        picMenu.Visible = True
    End If
    frmMain.Refresh
End Sub

Private Sub GameInterfaceLoad(Refresh As Integer)
    Dim c As Integer, rc As Long, CreatureX As Creature
    On Error GoTo ErrorHandler
    ' Misc has borders and face stuff
    picSteps.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\Steps.bmp")
    picMisc.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\Misc.bmp")
    picFonts.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\Fonts.bmp")
    picRuneSet.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\RuneSet.bmp")
    ' Combat stuff
    picToHit.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\CombatRoll.bmp")
    ' Load dice
    LoadDicePic GlobalDiceName
    ' Clear out any existing Creature Faces
    For c = 1 To bdMaxMonsPics
        PicFile(c) = ""
        If PicFileTime(c) > 0 Then
            Unload picCPic(c)
            Unload picCMap(c)
        End If
        PicFileTime(c) = 0
    Next c
    For Each CreatureX In EncounterNow.Creatures
        CreatureX.Pic = 0
    Next CreatureX
    For Each CreatureX In Tome.Creatures
        CreatureX.Pic = 0
    Next CreatureX
    picFaces.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogFace.bmp")
    picFaces.AutoSize = True: picFaces.AutoSize = False
    picMainMenu.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\MainMenu.bmp")
    picBlack.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\MainMenuRollOver.bmp")
    picTomeNew.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\TomeMenu.bmp")
    picCreateName.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogAcceptText.bmp")
    picInventory.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogInventory.bmp")
    ' DialogShow
    picConvo.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogShow.bmp")
    picConvoBottom.Width = picConvo.Width: picConvoBottom.Height = 6 + picMenu.ScaleHeight
    rc = BitBlt(picConvoBottom.hdc, 0, 0, picConvo.ScaleWidth, picConvo.ScaleHeight, picConvo.hdc, 0, picConvo.Height - 6, SRCCOPY)
    rc = BitBlt(picConvoBottom.hdc, 0, 6, picConvo.ScaleWidth, picConvo.ScaleHeight, picConvo.hdc, 6, 64, SRCCOPY)
    picConvoBottom.Refresh
    picConvoEnter.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogAcceptText.bmp")
    picConvoList.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogListBox.bmp")
    picTalk.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogTalk.bmp")
    picJournal.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogJournal.bmp")
    picSearch.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogSearch.bmp")
    picContainer.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogSearch.bmp")
    picBuySell.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogBuySell.bmp")
    picDialogBrief.Picture = LoadPicture(App.Path & "\data\interface\" & GlobalInterfaceName & "\DialogBrief.bmp")
    
    Exit Sub
ErrorHandler:
    MsgBox "Error in GameInterfaceLoad(): " & Err.Description & " (" & Err.Number & ")"
    Resume Next
End Sub

Private Sub GameInitInventory(StartAt As Integer, EndAt As Integer, Width As Integer)
    Dim c As Integer
    For c = 1 To EndAt - StartAt
        InvX(StartAt + c) = InvX(StartAt) + 34 * (c Mod Width)
        InvY(StartAt + c) = InvY(StartAt) + 34 * Int(c / Width)
    Next c
End Sub

Private Sub GameInitVariables()
    ' Initialize Inventory Tile Positions
    InvX(1) = 22: InvY(1) = 44      ' LeftBack
    GameInitInventory 1, 6, 2
    InvX(7) = 190: InvY(7) = 44     ' RightBack
    GameInitInventory 7, 12, 2
    InvX(13) = 106: InvY(13) = 44   ' Head
    GameInitInventory 13, 16, 2
    InvX(17) = 22: InvY(17) = 160   ' LeftHandOther
    GameInitInventory 17, 20, 2
    InvX(21) = 190: InvY(21) = 160  ' RightHandOther
    GameInitInventory 21, 24, 2
    InvX(25) = 106: InvY(25) = 120  ' Necklace
    GameInitInventory 25, 26, 2
    InvX(27) = 106: InvY(27) = 154  ' Body
    GameInitInventory 27, 30, 2
    InvX(31) = 106: InvY(31) = 222  ' Belt
    GameInitInventory 31, 32, 2
    InvX(33) = 22: InvY(33) = 244   ' LeftHand
    GameInitInventory 33, 38, 2
    InvX(39) = 190: InvY(39) = 244  ' RightHand
    GameInitInventory 39, 44, 2
    InvX(45) = 106: InvY(45) = 328  ' Boots
    GameInitInventory 45, 48, 2
    InvX(49) = 290: InvY(49) = 44   ' All Other Items
    GameInitInventory 49, 128, 8
   ' Initialize directions for find path routine
    DirX(0) = 0: DirY(0) = -1       ' up / Upper Left
    DirX(1) = 1: DirY(1) = 0        ' right / Upper Right
    DirX(2) = -1: DirY(2) = 0       ' left / Lower Left
    DirX(3) = 0: DirY(3) = 1        ' down / Lower Right
    DirX(4) = -1: DirY(4) = -1      ' up left
    DirX(5) = -1: DirY(5) = 1       ' down left
    DirX(6) = 1: DirY(6) = -1       ' up right
    DirX(7) = 1: DirY(7) = 1        ' down right
    ' Initialize directors for LineOfSite (LOS)
    ' 0 - up, 1 - right, 2 - left, 3 - down
    LosDir(0, 0) = 0: LosDir(0, 1) = 0: LosDir(0, 2) = 0: LosDir(0, 3) = 0: LosDir(0, 4) = -1: LosDir(0, 5) = -1
    LosDir(1, 0) = 0: LosDir(1, 1) = 0: LosDir(1, 2) = 1: LosDir(1, 3) = 0: LosDir(1, 4) = 0: LosDir(1, 5) = -1
    LosDir(2, 0) = 0: LosDir(2, 1) = 1: LosDir(2, 2) = 0: LosDir(2, 3) = 1: LosDir(2, 4) = 0: LosDir(2, 5) = 1
    LosDir(3, 0) = 1: LosDir(3, 1) = 0: LosDir(3, 2) = 1: LosDir(3, 3) = 0: LosDir(3, 4) = 1: LosDir(3, 5) = 0
    LosDir(4, 0) = 1: LosDir(4, 1) = 1: LosDir(4, 2) = 0: LosDir(4, 3) = 1: LosDir(4, 4) = 1: LosDir(4, 5) = -1
    LosDir(5, 0) = 1: LosDir(5, 1) = 1: LosDir(5, 2) = 1: LosDir(5, 3) = 1: LosDir(5, 4) = -1: LosDir(5, 5) = -1
    ' Initialize RuneMenuX and RuneMenuY
    RuneMenuX(0) = 12: RuneMenuY(0) = 66
    RuneMenuX(1) = 12: RuneMenuY(1) = 98
    RuneMenuX(2) = 44: RuneMenuY(2) = 66
    RuneMenuX(3) = 44: RuneMenuY(3) = 98
    RuneMenuX(4) = 82: RuneMenuY(4) = 50
    RuneMenuX(6) = 114: RuneMenuY(6) = 50
    RuneMenuX(5) = 82: RuneMenuY(5) = 88
    RuneMenuX(7) = 114: RuneMenuY(7) = 88
    RuneMenuX(8) = 152: RuneMenuY(8) = 34
    RuneMenuX(9) = 152: RuneMenuY(9) = 66
    RuneMenuX(10) = 184: RuneMenuY(10) = 34
    RuneMenuX(11) = 184: RuneMenuY(11) = 66
    RuneMenuX(12) = 222: RuneMenuY(12) = 50
    RuneMenuX(13) = 222: RuneMenuY(13) = 88
    RuneMenuX(14) = 254: RuneMenuY(14) = 50
    RuneMenuX(15) = 254: RuneMenuY(15) = 88
    RuneMenuX(16) = 292: RuneMenuY(16) = 66
    RuneMenuX(17) = 292: RuneMenuY(17) = 98
    RuneMenuX(18) = 324: RuneMenuY(18) = 66
    RuneMenuX(19) = 324: RuneMenuY(19) = 98
    ' Init Alpha (small font)
    aW(0, 32) = 8: aX(0, 32) = 0: aY(0, 32) = 0
    aW(0, 33) = 7: aX(0, 33) = 8: aY(0, 33) = 0
    aW(0, 34) = 7: aX(0, 34) = 15: aY(0, 34) = 0
    aW(0, 35) = 8: aX(0, 35) = 22: aY(0, 35) = 0
    aW(0, 36) = 8: aX(0, 36) = 30: aY(0, 36) = 0
    aW(0, 37) = 8: aX(0, 37) = 38: aY(0, 37) = 0
    aW(0, 38) = 8: aX(0, 38) = 46: aY(0, 38) = 0
    aW(0, 39) = 9: aX(0, 39) = 54: aY(0, 39) = 0
    aW(0, 40) = 8: aX(0, 40) = 63: aY(0, 40) = 0
    aW(0, 41) = 8: aX(0, 41) = 71: aY(0, 41) = 0
    aW(0, 42) = 7: aX(0, 42) = 79: aY(0, 42) = 0
    aW(0, 43) = 7: aX(0, 43) = 86: aY(0, 43) = 0
    aW(0, 44) = 10: aX(0, 44) = 93: aY(0, 44) = 0
    aW(0, 45) = 10: aX(0, 45) = 103: aY(0, 45) = 0
    aW(0, 46) = 9: aX(0, 46) = 113: aY(0, 46) = 0
    aW(0, 47) = 6: aX(0, 47) = 122: aY(0, 47) = 0
    aW(0, 48) = 10: aX(0, 48) = 128: aY(0, 48) = 0
    aW(0, 49) = 8: aX(0, 49) = 138: aY(0, 49) = 0
    aW(0, 50) = 9: aX(0, 50) = 146: aY(0, 50) = 0
    aW(0, 51) = 8: aX(0, 51) = 155: aY(0, 51) = 0
    aW(0, 52) = 9: aX(0, 52) = 163: aY(0, 52) = 0
    aW(0, 53) = 9: aX(0, 53) = 172: aY(0, 53) = 0
    aW(0, 54) = 12: aX(0, 54) = 181: aY(0, 54) = 0
    aW(0, 55) = 8: aX(0, 55) = 193: aY(0, 55) = 0
    aW(0, 56) = 8: aX(0, 56) = 201: aY(0, 56) = 0
    aW(0, 57) = 9: aX(0, 57) = 209: aY(0, 57) = 0
    aW(0, 16) = 6: aX(0, 16) = 0: aY(0, 16) = 10
    aW(0, 17) = 8: aX(0, 17) = 6: aY(0, 17) = 10
    aW(0, 18) = 7: aX(0, 18) = 14: aY(0, 18) = 10
    aW(0, 19) = 8: aX(0, 19) = 21: aY(0, 19) = 10
    aW(0, 20) = 8: aX(0, 20) = 29: aY(0, 20) = 10
    aW(0, 21) = 8: aX(0, 21) = 37: aY(0, 21) = 10
    aW(0, 22) = 8: aX(0, 22) = 45: aY(0, 22) = 10
    aW(0, 23) = 8: aX(0, 23) = 53: aY(0, 23) = 10
    aW(0, 24) = 8: aX(0, 24) = 61: aY(0, 24) = 10
    aW(0, 15) = 8: aX(0, 15) = 69: aY(0, 15) = 10
    aW(0, 10) = 6: aX(0, 10) = 77: aY(0, 10) = 10
    aW(0, 12) = 5: aX(0, 12) = 83: aY(0, 12) = 10
    aW(0, 0) = 4: aX(0, 0) = 88: aY(0, 0) = 10
    aW(0, 13) = 3: aX(0, 13) = 92: aY(0, 13) = 10
    aW(0, 11) = 4: aX(0, 11) = 95: aY(0, 11) = 10
    aW(0, 30) = 7: aX(0, 30) = 99: aY(0, 30) = 10
    aW(0, 1) = 6: aX(0, 1) = 106: aY(0, 1) = 10
    aW(0, 6) = 4: aX(0, 6) = 112: aY(0, 6) = 10
    aW(0, 7) = 6: aX(0, 7) = 116: aY(0, 7) = 10
    aW(0, 8) = 5: aX(0, 8) = 122: aY(0, 8) = 10
    aW(0, 5) = 8: aX(0, 5) = 127: aY(0, 5) = 10
    aW(0, 9) = 11: aX(0, 9) = 135: aY(0, 9) = 10
    aW(0, 27) = 0: aX(0, 27) = 146: aY(0, 27) = 10
    aW(0, 29) = 0: aX(0, 29) = 146: aY(0, 29) = 10
    aW(0, 4) = 0: aX(0, 4) = 146: aY(0, 4) = 10
    aW(0, 3) = 0: aX(0, 3) = 146: aY(0, 3) = 10
    aW(0, 25) = 0: aX(0, 25) = 146: aY(0, 25) = 10
    aW(0, 26) = 0: aX(0, 26) = 146: aY(0, 26) = 10
    aW(0, 64) = 8: aX(0, 64) = 0: aY(0, 64) = 0
    aW(0, 65) = 7: aX(0, 65) = 8: aY(0, 65) = 0
    aW(0, 66) = 7: aX(0, 66) = 15: aY(0, 66) = 0
    aW(0, 67) = 8: aX(0, 67) = 22: aY(0, 67) = 0
    aW(0, 68) = 8: aX(0, 68) = 30: aY(0, 68) = 0
    aW(0, 69) = 8: aX(0, 69) = 38: aY(0, 69) = 0
    aW(0, 70) = 8: aX(0, 70) = 46: aY(0, 70) = 0
    aW(0, 71) = 9: aX(0, 71) = 54: aY(0, 71) = 0
    aW(0, 72) = 8: aX(0, 72) = 63: aY(0, 72) = 0
    aW(0, 73) = 8: aX(0, 73) = 71: aY(0, 73) = 0
    aW(0, 74) = 7: aX(0, 74) = 79: aY(0, 74) = 0
    aW(0, 75) = 7: aX(0, 75) = 86: aY(0, 75) = 0
    aW(0, 76) = 10: aX(0, 76) = 93: aY(0, 76) = 0
    aW(0, 77) = 10: aX(0, 77) = 103: aY(0, 77) = 0
    aW(0, 78) = 9: aX(0, 78) = 113: aY(0, 78) = 0
    aW(0, 79) = 6: aX(0, 79) = 122: aY(0, 79) = 0
    aW(0, 80) = 10: aX(0, 80) = 128: aY(0, 80) = 0
    aW(0, 81) = 8: aX(0, 81) = 138: aY(0, 81) = 0
    aW(0, 82) = 9: aX(0, 82) = 146: aY(0, 82) = 0
    aW(0, 83) = 8: aX(0, 83) = 155: aY(0, 83) = 0
    aW(0, 84) = 9: aX(0, 84) = 163: aY(0, 84) = 0
    aW(0, 85) = 9: aX(0, 85) = 172: aY(0, 85) = 0
    aW(0, 86) = 12: aX(0, 86) = 181: aY(0, 86) = 0
    aW(0, 87) = 8: aX(0, 87) = 193: aY(0, 87) = 0
    aW(0, 88) = 8: aX(0, 88) = 201: aY(0, 88) = 0
    aW(0, 89) = 9: aX(0, 89) = 209: aY(0, 89) = 0
    ' Noxious
    aW(1, 32) = 11: aX(1, 32) = 0: aY(1, 32) = 0
    aW(1, 33) = 9: aX(1, 33) = 11: aY(1, 33) = 0
    aW(1, 34) = 10: aX(1, 34) = 20: aY(1, 34) = 0
    aW(1, 35) = 11: aX(1, 35) = 30: aY(1, 35) = 0
    aW(1, 36) = 8: aX(1, 36) = 41: aY(1, 36) = 0
    aW(1, 37) = 8: aX(1, 37) = 49: aY(1, 37) = 0
    aW(1, 38) = 10: aX(1, 38) = 57: aY(1, 38) = 0
    aW(1, 39) = 11: aX(1, 39) = 67: aY(1, 39) = 0
    aW(1, 40) = 5: aX(1, 40) = 78: aY(1, 40) = 0
    aW(1, 41) = 8: aX(1, 41) = 83: aY(1, 41) = 0
    aW(1, 42) = 10: aX(1, 42) = 91: aY(1, 42) = 0
    aW(1, 43) = 8: aX(1, 43) = 101: aY(1, 43) = 0
    aW(1, 44) = 12: aX(1, 44) = 109: aY(1, 44) = 0
    aW(1, 45) = 10: aX(1, 45) = 121: aY(1, 45) = 0
    aW(1, 46) = 11: aX(1, 46) = 131: aY(1, 46) = 0
    aW(1, 47) = 8: aX(1, 47) = 142: aY(1, 47) = 0
    aW(1, 48) = 13: aX(1, 48) = 150: aY(1, 48) = 0
    aW(1, 49) = 9: aX(1, 49) = 163: aY(1, 49) = 0 ' R
    aW(1, 50) = 8: aX(1, 50) = 172: aY(1, 50) = 0 ' S
    aW(1, 51) = 9: aX(1, 51) = 181: aY(1, 51) = 0
    aW(1, 52) = 10: aX(1, 52) = 190: aY(1, 52) = 0
    aW(1, 53) = 10: aX(1, 53) = 200: aY(1, 53) = 0
    aW(1, 54) = 13: aX(1, 54) = 210: aY(1, 54) = 0
    aW(1, 55) = 11: aX(1, 55) = 223: aY(1, 55) = 0
    aW(1, 56) = 9: aX(1, 56) = 234: aY(1, 56) = 0
    aW(1, 57) = 8: aX(1, 57) = 243: aY(1, 57) = 0 ' Z
    aW(1, 16) = 6: aX(1, 16) = 0: aY(1, 16) = 14
    aW(1, 17) = 10: aX(1, 17) = 6: aY(1, 17) = 14
    aW(1, 18) = 10: aX(1, 18) = 16: aY(1, 18) = 14
    aW(1, 19) = 9: aX(1, 19) = 26: aY(1, 19) = 14
    aW(1, 20) = 10: aX(1, 20) = 35: aY(1, 20) = 14
    aW(1, 21) = 9: aX(1, 21) = 45: aY(1, 21) = 14
    aW(1, 22) = 10: aX(1, 22) = 54: aY(1, 22) = 14
    aW(1, 23) = 9: aX(1, 23) = 64: aY(1, 23) = 14
    aW(1, 24) = 9: aX(1, 24) = 73: aY(1, 24) = 14
    aW(1, 15) = 10: aX(1, 15) = 82: aY(1, 15) = 14
    aW(1, 10) = 7: aX(1, 10) = 92: aY(1, 10) = 14
    aW(1, 12) = 5: aX(1, 12) = 99: aY(1, 12) = 14
    aW(1, 0) = 4: aX(1, 0) = 104: aY(1, 0) = 14
    aW(1, 13) = 4: aX(1, 13) = 108: aY(1, 13) = 14
    aW(1, 11) = 4: aX(1, 11) = 112: aY(1, 11) = 14
    aW(1, 30) = 7: aX(1, 30) = 116: aY(1, 30) = 14
    aW(1, 1) = 4: aX(1, 1) = 123: aY(1, 1) = 14
    aW(1, 6) = 5: aX(1, 6) = 127: aY(1, 6) = 14
    aW(1, 7) = 4: aX(1, 7) = 132: aY(1, 7) = 14
    aW(1, 8) = 4: aX(1, 8) = 136: aY(1, 8) = 14
    aW(1, 5) = 14: aX(1, 5) = 140: aY(1, 5) = 14
    aW(1, 9) = 11: aX(1, 9) = 154: aY(1, 9) = 14
    aW(1, 27) = 9: aX(1, 27) = 165: aY(1, 27) = 14
    aW(1, 29) = 9: aX(1, 29) = 174: aY(1, 29) = 14
    aW(1, 4) = 13: aX(1, 4) = 183: aY(1, 4) = 14
    aW(1, 3) = 9: aX(1, 3) = 196: aY(1, 3) = 14
    aW(1, 25) = 4: aX(1, 25) = 205: aY(1, 25) = 14
    aW(1, 26) = 6: aX(1, 26) = 209: aY(1, 26) = 14
    aW(1, 64) = 7: aX(1, 64) = 0: aY(1, 64) = 28
    aW(1, 65) = 10: aX(1, 65) = 7: aY(1, 65) = 28
    aW(1, 66) = 7: aX(1, 66) = 17: aY(1, 66) = 28
    aW(1, 67) = 10: aX(1, 67) = 24: aY(1, 67) = 28
    aW(1, 68) = 8: aX(1, 68) = 34: aY(1, 68) = 28
    aW(1, 69) = 6: aX(1, 69) = 42: aY(1, 69) = 28
    aW(1, 70) = 9: aX(1, 70) = 48: aY(1, 70) = 28
    aW(1, 71) = 9: aX(1, 71) = 57: aY(1, 71) = 28
    aW(1, 72) = 4: aX(1, 72) = 66: aY(1, 72) = 28
    aW(1, 73) = 6: aX(1, 73) = 70: aY(1, 73) = 28
    aW(1, 74) = 9: aX(1, 74) = 76: aY(1, 74) = 28
    aW(1, 75) = 4: aX(1, 75) = 85: aY(1, 75) = 28
    aW(1, 76) = 14: aX(1, 76) = 89: aY(1, 76) = 28
    aW(1, 77) = 9: aX(1, 77) = 103: aY(1, 77) = 28
    aW(1, 78) = 9: aX(1, 78) = 112: aY(1, 78) = 28
    aW(1, 79) = 10: aX(1, 79) = 121: aY(1, 79) = 28
    aW(1, 80) = 9: aX(1, 80) = 131: aY(1, 80) = 28
    aW(1, 81) = 5: aX(1, 81) = 140: aY(1, 81) = 28
    aW(1, 82) = 7: aX(1, 82) = 145: aY(1, 82) = 28
    aW(1, 83) = 6: aX(1, 83) = 152: aY(1, 83) = 28
    aW(1, 84) = 9: aX(1, 84) = 158: aY(1, 84) = 28
    aW(1, 85) = 8: aX(1, 85) = 167: aY(1, 85) = 28
    aW(1, 86) = 11: aX(1, 86) = 175: aY(1, 86) = 28
    aW(1, 87) = 9: aX(1, 87) = 186: aY(1, 87) = 28
    aW(1, 88) = 7: aX(1, 88) = 195: aY(1, 88) = 28
    aW(1, 89) = 7: aX(1, 89) = 202: aY(1, 89) = 28
    ' Elixir
    aW(2, 32) = 10: aX(2, 32) = 0: aY(2, 32) = 0
    aW(2, 33) = 11: aX(2, 33) = 10: aY(2, 33) = 0
    aW(2, 34) = 10: aX(2, 34) = 21: aY(2, 34) = 0
    aW(2, 35) = 11: aX(2, 35) = 31: aY(2, 35) = 0
    aW(2, 36) = 10: aX(2, 36) = 42: aY(2, 36) = 0
    aW(2, 37) = 11: aX(2, 37) = 52: aY(2, 37) = 0
    aW(2, 38) = 11: aX(2, 38) = 63: aY(2, 38) = 0
    aW(2, 39) = 11: aX(2, 39) = 74: aY(2, 39) = 0
    aW(2, 40) = 6: aX(2, 40) = 85: aY(2, 40) = 0
    aW(2, 41) = 6: aX(2, 41) = 91: aY(2, 41) = 0
    aW(2, 42) = 12: aX(2, 42) = 97: aY(2, 42) = 0
    aW(2, 43) = 10: aX(2, 43) = 109: aY(2, 43) = 0
    aW(2, 44) = 17: aX(2, 44) = 119: aY(2, 44) = 0
    aW(2, 45) = 14: aX(2, 45) = 136: aY(2, 45) = 0
    aW(2, 46) = 13: aX(2, 46) = 150: aY(2, 46) = 0
    aW(2, 47) = 13: aX(2, 47) = 163: aY(2, 47) = 0
    aW(2, 48) = 11: aX(2, 48) = 176: aY(2, 48) = 0
    aW(2, 49) = 12: aX(2, 49) = 187: aY(2, 49) = 0
    aW(2, 50) = 10: aX(2, 50) = 199: aY(2, 50) = 0
    aW(2, 51) = 9: aX(2, 51) = 209: aY(2, 51) = 0
    aW(2, 52) = 13: aX(2, 52) = 218: aY(2, 52) = 0
    aW(2, 53) = 11: aX(2, 53) = 231: aY(2, 53) = 0
    aW(2, 54) = 14: aX(2, 54) = 242: aY(2, 54) = 0
    aW(2, 55) = 13: aX(2, 55) = 256: aY(2, 55) = 0
    aW(2, 56) = 11: aX(2, 56) = 269: aY(2, 56) = 0
    aW(2, 57) = 9: aX(2, 57) = 280: aY(2, 57) = 0
    aW(2, 16) = 6: aX(2, 16) = 0: aY(2, 16) = 14
    aW(2, 17) = 9: aX(2, 17) = 6: aY(2, 17) = 14
    aW(2, 18) = 9: aX(2, 18) = 15: aY(2, 18) = 14
    aW(2, 19) = 8: aX(2, 19) = 24: aY(2, 19) = 14
    aW(2, 20) = 10: aX(2, 20) = 32: aY(2, 20) = 14
    aW(2, 21) = 8: aX(2, 21) = 42: aY(2, 21) = 14
    aW(2, 22) = 7: aX(2, 22) = 50: aY(2, 22) = 14
    aW(2, 23) = 8: aX(2, 23) = 57: aY(2, 23) = 14
    aW(2, 24) = 9: aX(2, 24) = 65: aY(2, 24) = 14
    aW(2, 15) = 11: aX(2, 15) = 74: aY(2, 15) = 14
    aW(2, 10) = 8: aX(2, 10) = 85: aY(2, 10) = 14
    aW(2, 12) = 7: aX(2, 12) = 93: aY(2, 12) = 14
    aW(2, 0) = 4: aX(2, 0) = 100: aY(2, 0) = 14
    aW(2, 13) = 4: aX(2, 13) = 104: aY(2, 13) = 14
    aW(2, 11) = 5: aX(2, 11) = 108: aY(2, 11) = 14
    aW(2, 30) = 7: aX(2, 30) = 113: aY(2, 30) = 14
    aW(2, 1) = 9: aX(2, 1) = 120: aY(2, 1) = 14
    aW(2, 6) = 8: aX(2, 6) = 129: aY(2, 6) = 14
    aW(2, 7) = 4: aX(2, 7) = 137: aY(2, 7) = 14
    aW(2, 8) = 4: aX(2, 8) = 141: aY(2, 8) = 14
    aW(2, 5) = 12: aX(2, 5) = 145: aY(2, 5) = 14
    aW(2, 9) = 10: aX(2, 9) = 157: aY(2, 9) = 14
    aW(2, 27) = 1: aX(2, 27) = 167: aY(2, 27) = 14
    aW(2, 29) = 1: aX(2, 29) = 168: aY(2, 29) = 14
    aW(2, 4) = 1: aX(2, 4) = 169: aY(2, 4) = 14
    aW(2, 3) = 1: aX(2, 3) = 170: aY(2, 3) = 14
    aW(2, 25) = 1: aX(2, 25) = 171: aY(2, 25) = 14
    aW(2, 26) = 1: aX(2, 26) = 172: aY(2, 26) = 14
    aW(2, 64) = 10: aX(2, 64) = 0: aY(2, 64) = 0
    aW(2, 65) = 11: aX(2, 65) = 10: aY(2, 65) = 0
    aW(2, 66) = 10: aX(2, 66) = 21: aY(2, 66) = 0
    aW(2, 67) = 11: aX(2, 67) = 31: aY(2, 67) = 0
    aW(2, 68) = 10: aX(2, 68) = 42: aY(2, 68) = 0
    aW(2, 69) = 11: aX(2, 69) = 52: aY(2, 69) = 0
    aW(2, 70) = 11: aX(2, 70) = 63: aY(2, 70) = 0
    aW(2, 71) = 11: aX(2, 71) = 74: aY(2, 71) = 0
    aW(2, 72) = 6: aX(2, 72) = 85: aY(2, 72) = 0
    aW(2, 73) = 6: aX(2, 73) = 91: aY(2, 73) = 0
    aW(2, 74) = 12: aX(2, 74) = 97: aY(2, 74) = 0
    aW(2, 75) = 10: aX(2, 75) = 109: aY(2, 75) = 0
    aW(2, 76) = 17: aX(2, 76) = 119: aY(2, 76) = 0
    aW(2, 77) = 14: aX(2, 77) = 136: aY(2, 77) = 0
    aW(2, 78) = 13: aX(2, 78) = 150: aY(2, 78) = 0
    aW(2, 79) = 13: aX(2, 79) = 163: aY(2, 79) = 0
    aW(2, 80) = 11: aX(2, 80) = 176: aY(2, 80) = 0
    aW(2, 81) = 12: aX(2, 81) = 187: aY(2, 81) = 0
    aW(2, 82) = 10: aX(2, 82) = 199: aY(2, 82) = 0
    aW(2, 83) = 9: aX(2, 83) = 209: aY(2, 83) = 0
    aW(2, 84) = 13: aX(2, 84) = 218: aY(2, 84) = 0
    aW(2, 85) = 11: aX(2, 85) = 231: aY(2, 85) = 0
    aW(2, 86) = 14: aX(2, 86) = 242: aY(2, 86) = 0
    aW(2, 87) = 13: aX(2, 87) = 256: aY(2, 87) = 0
    aW(2, 88) = 11: aX(2, 88) = 269: aY(2, 88) = 0
    aW(2, 89) = 9: aX(2, 89) = 280: aY(2, 89) = 0
    ' Large White Numbers
    aW(3, 16) = 13: aX(3, 16) = 0: aY(3, 16) = 0
    aW(3, 17) = 14: aX(3, 17) = 16: aY(3, 17) = 0
    aW(3, 18) = 16: aX(3, 18) = 30: aY(3, 18) = 0
    aW(3, 19) = 16: aX(3, 19) = 46: aY(3, 19) = 0
    aW(3, 20) = 18: aX(3, 20) = 62: aY(3, 20) = 0
    aW(3, 21) = 16: aX(3, 21) = 80: aY(3, 21) = 0
    aW(3, 22) = 14: aX(3, 22) = 96: aY(3, 22) = 0
    aW(3, 23) = 15: aX(3, 23) = 110: aY(3, 23) = 0
    aW(3, 24) = 16: aX(3, 24) = 125: aY(3, 24) = 0
    aW(3, 15) = 18: aX(3, 15) = 142: aY(3, 15) = 0
End Sub

Private Sub GameInit()
    Dim rc As Long, hCursor As Long, CreatureX As Creature, MapSketchX As MapSketch
    Dim FileName As String, StringX As String, c As Integer
    Dim bm As BITMAP
    Screen.MousePointer = 11
    GetObject Image, Len(bm), bm
    GlobalScreenX = GetSystemMetrics(SM_CXSCREEN)
    GlobalScreenY = GetSystemMetrics(SM_CYSCREEN)
    GlobalScreenColor = Format$(bm.bmBitsPixel)
'    ChangeScreenSettings 800, 600, 16
    ' Determine CommonScale for Pictures (default to 800x600)
    CommonScale = GlobalScreenX / 800
    PicSize = CommonScale * 0.6
    DarkDir = 1
    Randomize
    ' Set some variables
    SetUpBits
    MaxSFX = -1
    TotalStepsTaken = 0
    JournalMode = 0
    ' Load the Options for the Game
    OptionsLoad True
    ' Set TomeWizard
    TomeWizardParty = 2
    TomeWizardLevel = 0
    TomeWizardStory = 0
    TomeWizardSize = 1
    ' Set up default Item picture size (bdMaxItemPics Pictures)
    picItem.Width = 64 * bdMaxItemPics
    picItem.Height = 96 * 2 + 32
    ' Init all the game variables
    GameInitVariables
    ' Play the Intro music
    frmMain.Show
    picTPic.Width = frmMain.ScaleWidth - 64: picTPic.Height = 14
    picTPic.Left = 32: picTPic.Top = frmMain.ScaleHeight / 2
    picTPic.Visible = True
    If GlobalMusicState = 1 Then
        PlayMusic "VerdiDestinoA.mp3"
    End If
    ' Load bones picture for Creature
    Set CreatureX = New Creature
    CreatureX.PictureFile = "bones.bmp"
    LoadCreaturePic CreatureX
    ' Freeze Map and Menu actions
    Frozen = True
    ' Load up the tomes for selection
    picTPic.Cls
    ShowText picTPic, 0, 0, picTPic.ScaleWidth, 0, bdFontElixirWhite, "Loading .", True, True
    picTPic.Refresh
    TomeAction = -1
    ' Load up the Roster Defaults
    picTPic.Cls
    ShowText picTPic, 0, 0, picTPic.ScaleWidth, 0, bdFontElixirWhite, "Loading . .", True, True
    picTPic.Refresh
    CreatePCLoadWorlds
    Screen.MousePointer = 11
    ' Now load the Story Tomes for the Tome Wizard
    picTPic.Cls
    ShowText picTPic, 0, 0, picTPic.ScaleWidth, 0, bdFontElixirWhite, "Loading . . .", True, True
    picTPic.Refresh
    Set UberWizMaps = New UberWizard
    modDungeonMaker.InitUberWizMaps UberWizMaps
    picTPic.Cls
    ShowText picTPic, 0, 0, picTPic.ScaleWidth, 0, bdFontElixirWhite, "Loading . . . .", True, True
    picTPic.Refresh
    ' Load Interface List
    Set GlobalInterfaceList = New Collection
    FileName = Dir(App.Path & "/Data/Interface/*", vbDirectory)
    Do While FileName <> ""
        If FileName <> "." And FileName <> ".." And FileName <> "Dice" Then
            ' Find alphabetical spot in list
            For c = 1 To GlobalInterfaceList.Count
                If UCase(GlobalInterfaceList(c)) > UCase(FileName) Then
                    GlobalInterfaceList.Add Item:=FileName, Before:=c
                    Exit For
                End If
            Next c
            If c > GlobalInterfaceList.Count Then
                GlobalInterfaceList.Add Item:=FileName
            End If
        End If
        FileName = Dir
    Loop
    GlobalInterfaceIndex = 1
    ' Load Dice List
    Set GlobalDiceList = New Collection
    FileName = Dir(App.Path & "/Data/Interface/Dice/*.bmp", vbDirectory)
    Do While FileName <> ""
        If FileName <> "." And FileName <> ".." Then
            ' Find alphabetical spot in list
            For c = 1 To GlobalDiceList.Count
                If UCase(GlobalDiceList(c)) > UCase(FileName) Then
                    GlobalDiceList.Add Item:=FileName, Before:=c
                    Exit For
                End If
            Next c
            If c > GlobalDiceList.Count Then
                GlobalDiceList.Add Item:=FileName
            End If
        End If
        FileName = Dir
    Loop
    GlobalDiceIndex = 1
    picTPic.Cls
    ShowText picTPic, 0, 0, picTPic.ScaleWidth, 0, bdFontElixirWhite, "Loading . . . . .", True, True
    picTPic.Refresh
    ' Clean up any non-MainMap MapSketchs
    For Each MapSketchX In UberWizMaps.MapSketchs
        If MapSketchX.IsMainMap = False Or MapSketchX.TomeIndex = 0 Then
            UberWizMaps.MapSketchs.Remove "M" & MapSketchX.Index
        End If
    Next MapSketchX
    UberWizMaps.MainMapIndex = 0
    ' Load the splash logo
    picTPic.Visible = False
    LoadSplash
    Screen.MousePointer = 0
End Sub

Private Sub LoadSplash()
    Dim c As Integer, Width As Integer, Height As Integer
    Dim x As Integer, y As Integer, i As Integer, Size As Double
    Dim hMemSplash As Long, FileName As String
    Dim bmSplash As BITMAPINFO
    Dim bmFadeToBlack(255) As BITMAPINFO
    Dim lpMem As Long, rc As Long, TransparentRGB As Long
    SplashNow = True: KillSplash = False
    Screen.MousePointer = 0
    ' Load Shrapnel Logo
    If KillSplash = False Then
        ReadBitmapFile App.Path & "\data\stock\shrapnel.bmp", bmSplash, hMemSplash, TransparentRGB
        MakeFadeToBlack bmSplash, bmFadeToBlack()
        lpMem = GlobalLock(hMemSplash)
        rc = SetStretchBltMode(picMap.hdc, 3)
        Width = bmSplash.bmiHeader.biWidth
        Height = bmSplash.bmiHeader.biHeight
        y = (frmMain.ScaleHeight - Height - picMenu.Height) / 2
        x = (frmMain.ScaleWidth - Width - 64) / 2
        rc = StretchDIBits(picMap.hdc, x, y, Width, Height, _
            0, 0, Width, Height, _
            ByVal lpMem, bmSplash, DIB_RGB_COLORS, SRCCOPY)
        picMap.Refresh
        For c = 1 To 250
            Sleep 10
            DoEvents
            If KillSplash = True Then
                Exit For
            End If
        Next c
        For c = 255 To 0 Step -5
            rc = StretchDIBits(picMap.hdc, x, y, Width, Height, _
                0, 0, Width, Height, _
                ByVal lpMem, bmFadeToBlack(c), DIB_RGB_COLORS, SRCCOPY)
            picMap.Refresh
            Sleep 10
            DoEvents
            If KillSplash = True Then
                Exit For
            End If
        Next c
        rc = GlobalUnlock(hMemSplash)
        rc = GlobalFree(hMemSplash)
    End If
    ' Load CrossCut Logo
    If KillSplash = False Then
        ReadBitmapFile App.Path & "\data\stock\crosscut.bmp", bmSplash, hMemSplash, TransparentRGB
        MakeFadeToBlack bmSplash, bmFadeToBlack()
        lpMem = GlobalLock(hMemSplash)
        rc = SetStretchBltMode(picMap.hdc, 3)
        Width = bmSplash.bmiHeader.biWidth
        Height = bmSplash.bmiHeader.biHeight
        y = (frmMain.ScaleHeight - Height - picMenu.Height) / 2
        x = (frmMain.ScaleWidth - Width - 64) / 2
        rc = StretchDIBits(picMap.hdc, x, y, Width, Height, _
            0, 0, Width, Height, _
            ByVal lpMem, bmSplash, DIB_RGB_COLORS, SRCCOPY)
        picMap.Refresh
        For c = 1 To 250
            Sleep 10
            DoEvents
            If KillSplash = True Then
                Exit For
            End If
        Next c
        For c = 255 To 0 Step -5
            rc = StretchDIBits(picMap.hdc, x, y, Width, Height, _
                0, 0, Width, Height, _
                ByVal lpMem, bmFadeToBlack(c), DIB_RGB_COLORS, SRCCOPY)
            picMap.Refresh
            Sleep 10
            DoEvents
            If KillSplash = True Then
                Exit For
            End If
        Next c
        rc = GlobalUnlock(hMemSplash)
        rc = GlobalFree(hMemSplash)
    End If
    ' Load Splash bitmap
    If KillSplash = False Then
        ReadBitmapFile App.Path & "\data\stock\splash.bmp", bmSplash, hMemSplash, TransparentRGB
        MakeFadeToBlack bmSplash, bmFadeToBlack()
        ' Paint bitmap to picture box using converted palette
        lpMem = GlobalLock(hMemSplash)
        ' Fade in splash
        rc = SetStretchBltMode(picMap.hdc, 3)
        Width = bmSplash.bmiHeader.biWidth
        Height = bmSplash.bmiHeader.biHeight
        y = (frmMain.ScaleHeight - Height - picMenu.Height - 36) / 2
        x = (frmMain.ScaleWidth - (Width + 120)) / 2
        For c = 0 To 255
            rc = StretchDIBits(picMap.hdc, x, y, Width, Height, _
                0, 0, Width, Height, _
                ByVal lpMem, bmFadeToBlack(c), DIB_RGB_COLORS, SRCCOPY)
            picMap.Refresh
            DoEvents
            If KillSplash = True Then
                PlayClick
                Exit For
            End If
            Sleep 75
        Next c
    End If
    picMap.Cls
    rc = GlobalUnlock(hMemSplash)
    rc = GlobalFree(hMemSplash)
    SplashNow = False
    ' If Demo
    If bdBeta = 1 Then
        DialogDemo
    End If
    picMainMenu.Visible = True
End Sub

Public Sub DialogReplyAdd(Text As String)
    If DialogReplyTop < 16 Then
        DialogReplyTop = DialogReplyTop + 1
        DialogReplyList(DialogReplyTop) = Text
    End If
End Sub

Public Sub DialogReplyShow()
    Dim c As Integer, PosY As Integer
    ' List Reply or First/Second Talk
    PosY = 42 + 16 + ShowText(picConvo, 88, 34, 354, 430, bdFontNoxiousWhite, DialogReplyList(0), False, True)
    DialogReplyHeight(0) = PosY
    ' List Topics
    For c = 1 To DialogReplyTop
        If DialogReplySelect = c Then
            DialogReplyHeight(c) = ShowText(picConvo, 88, PosY, 354, 152, bdFontNoxiousGold, DialogReplyList(c), False, True)
        Else
            DialogReplyHeight(c) = ShowText(picConvo, 88, PosY, 354, 152, bdFontNoxiousGrey, DialogReplyList(c), False, True)
        End If
        PosY = PosY + DialogReplyHeight(c) + 4
    Next c
    picConvo.Height = PosY + 36
    picConvo.Refresh
End Sub

Public Sub DialogSetUp(Style As Integer)
    Dim c As Integer, rc As Long
    ' This makes for a cleaner resize of the dialog box
    picConvo.Cls: picConvoList.Cls: picConvoList.Visible = False
    picConvoEnter.Visible = False
    Select Case Style
        Case bdDlgNoReply, bdDlgItem
            picConvo.Height = 146
        Case bdDlgWithReply
            DialogReplyTop = 0
        Case bdDlgItemList, bdDlgCreatureList, bdDlgDebug
            picConvoList.Visible = True
            picConvo.Height = 348
        Case bdDlgReplyText
            picConvoEnter.Visible = True
        Case bdDlgSave
            picConvo.Height = 290
            picConvoEnter.Left = 106: picConvoEnter.Top = 224
            picConvoEnter.Visible = True
        Case bdDlgCredits
            picConvo.Height = 498
    End Select
    DialogStyle = Style
    ' Set up default buttons
    ButtonList(0) = "Done"
    For c = 1 To 4
        ButtonList(c) = ""
    Next c
End Sub

Public Sub DialogSetButton(ButtonNumber As Integer, Text As String)
    Dim c As Integer
    ' Paint the button
    ButtonList(ButtonNumber - 1) = Text
End Sub

Public Sub DialogAcceptText()
    DialogSetUp bdDlgReplyText
End Sub

Public Function DialogShow(CreatureX As Variant, Text As String) As Integer
    Dim OldPointer As Integer, c As Integer, PosY As Integer, rc As Long
    Dim OldFrozen As Integer
    OldPointer = Screen.MousePointer
    OldFrozen = Frozen
    Screen.MousePointer = 0
    ' Display Character shown by Character Name
    DialogShowFace CreatureX
    Select Case DialogStyle
        Case bdDlgNoReply, bdDlgItem
            ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, "Game Master", True, False
            PosY = ShowText(picConvo, 88, 34, 354, 430, bdFontNoxiousWhite, Text, False, True)
            picConvo.Height = Greatest(PosY + 70, 146)
        Case bdDlgWithReply
            ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, "Choose a Reply", True, False
            DialogReplyList(0) = Text
            DialogReplyShow
            DialogReplyShow
        Case bdDlgWithDice
            ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, "Roll Dice", True, False
        Case bdDlgItemList
            ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, Text, True, False
        Case bdDlgCreatureList
            ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, "Target Creature", True, False
        Case bdDlgDebug
            ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontSmallWhite, DebugHeader, True, False
        Case bdDlgReplyText
            ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, "Enter a Reply", True, False
            PosY = ShowText(picConvo, 88, 34, 354, 430, bdFontNoxiousWhite, Text, False, True)
            picConvoEnter.Top = PosY + 40
            picConvo.Height = Greatest(picConvoEnter.Height + picConvoEnter.Top + 40, 146)
            picConvo.Visible = True
            DialogEnter ""
    End Select
    ' Paint Buttons
    For c = 1 To 5
        If ButtonList(c - 1) <> "" Then
            ShowButton picConvo, picConvo.Width - 6 - 96 * c, picConvo.Height - 30, ButtonList(c - 1), False
        End If
    Next c
    ' Disable Talk (if visible)
    If picTalk.Visible = True Then
        picTalk.Enabled = False
    End If
    ' Paint bottom of picConvo
    rc = BitBlt(picConvo.hdc, 0, picConvo.Height - 6, picConvo.Width, 6, picConvoBottom.hdc, 0, 0, SRCCOPY)
    picConvo.Top = Greatest((picBox.ScaleHeight - picConvo.ScaleHeight) / 2, 0)
    picConvo.Refresh
    picConvo.Visible = True
    picConvo.ZOrder 0
    picConvo.SetFocus
    If DialogStyle = bdDlgReplyText Then
        picConvoEnter.SetFocus
    End If
    ConvoAction = -1
    Frozen = True
    Screen.MousePointer = 0
    Do Until ConvoAction > -1
        DoEvents
    Loop
    DialogShow = ConvoAction
    If picTalk.Visible = True Then
        picTalk.Enabled = True
    End If
    Frozen = OldFrozen
    Screen.MousePointer = OldPointer
End Function

Public Function DialogItem(ItemX As Item, Text As String) As Integer
    Dim OldPointer As Integer, rc As Long
    ' Show Item and description
    OldPointer = Screen.MousePointer
    Screen.MousePointer = 0
    DialogSetUp bdDlgItem
    ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, ItemX.Name, True, False
    ShowText picConvo, 56, 34, 380, 102, bdFontNoxiousGold, "Bulk " & ItemX.Bulk & " Weight " & ItemX.Weight, False, False
    ShowText picConvo, 56, 50, 380, 102, bdFontNoxiousWhite, Text, False, False
    picConvo.Top = (picBox.ScaleHeight - picConvo.ScaleHeight) / 2
    picConvo.Left = (frmMain.ScaleWidth - picConvo.ScaleWidth) / 2
    ' Show ItemX's picture
    LoadItemPic ItemX
    rc = BitBlt(picConvo.hdc, 20, 34, ItemPicWidth(ItemX.Pic) / 3, ItemPicHeight(ItemX.Pic) / 3, _
        picItem.hdc, 64 * ItemX.Pic - 32, 96 * 2, SRCAND)
    rc = BitBlt(picConvo.hdc, 20, 34, ItemPicWidth(ItemX.Pic) / 3, ItemPicHeight(ItemX.Pic) / 3, _
        picItem.hdc, 64 * ItemX.Pic - 64, 96 * 2, SRCPAINT)
    ' Paint Buttons
    DialogSetButton 1, "Done"
    ShowButton picConvo, picConvo.Width - 6 - 96, picConvo.Height - 30, "Done", False
    If picInventory.Visible = True Then
        If ItemX.Count > 1 Then
            DialogSetButton 2, "Split"
            ShowButton picConvo, picConvo.Width - 6 - 96 * 2, picConvo.Height - 30, "Split", False
        Else
            DialogSetButton 2, "Use"
            ShowButton picConvo, picConvo.Width - 6 - 96 * 2, picConvo.Height - 30, "Use", False
        End If
    End If
    ' Paint bottom of picConvo
    rc = BitBlt(picConvo.hdc, 0, picConvo.Height - 6, picConvo.Width, 6, picTomeNew.hdc, 0, picTomeNew.Height - 6, SRCCOPY)
    picConvo.Refresh
    picConvo.Visible = True
    picConvo.ZOrder 0
    picConvo.SetFocus
    ConvoAction = -1
    Frozen = True
    Screen.MousePointer = 0
    Do Until ConvoAction > -1
        DoEvents
    Loop
    ' Use Item?
    If ConvoAction = 0 And picInventory.Visible = True Then
        picConvo.Visible = False
        InventoryClose
        UseShow ItemX
    End If
    DialogItem = ConvoAction
    Screen.MousePointer = OldPointer
End Function

Public Sub DialogDice(CreatureX As Variant, Text As String, AsDice As Integer, ByRef TotalDie As Integer)
    Dim OldPointer As Integer, PosY As Integer, rc As Long
    OldPointer = Screen.MousePointer
    Screen.MousePointer = 0
    picConvoList.Visible = False
    ' Display Character portrait
    picConvo.Cls
    DialogShowFace CreatureX
    ShowText picConvo, 0, 12, picConvo.Width, 14, bdFontElixirWhite, "Roll Dice", True, False
    PosY = ShowText(picConvo, 88, 34, 354, 430, bdFontNoxiousWhite, Text, False, True)
    picConvo.Height = Greatest(PosY + 90, 146)
    ' Paint Buttons
    DialogSetButton 1, "Roll"
    ShowButton picConvo, picConvo.Width - 102, picConvo.Height - 30, ButtonList(0), False
    ' Paint bottom of picConvo
    rc = BitBlt(picConvo.hdc, 0, picConvo.Height - 6, picConvo.Width, 6, picConvoBottom.hdc, 0, 0, SRCCOPY)
    picConvo.Refresh
    ' Center picConvo
    picConvo.Top = (picBox.ScaleHeight - picConvo.ScaleHeight) / 2
    picConvo.Left = (frmMain.ScaleWidth - picConvo.ScaleWidth) / 2
    ConvoAction = -1
    picConvo.Visible = True
    picConvo.ZOrder 0
    picConvo.SetFocus
    Frozen = True
    Do Until ConvoAction > -1
        Do Until ConvoAction > -1
            DoEvents
        Loop
        If ButtonList(0) = "Roll" Then
            Screen.MousePointer = 11
            If AsDice < 24 Then
                TotalDie = DiceRoll(AsDice Mod 5 + 1, Int(AsDice / 5) * 2 + 4, 0, False, False)
            Else
                TotalDie = DiceRoll(1, 20, 0, False, False)
            End If
            Screen.MousePointer = 0
            DialogSetButton 1, "Ok"
            ShowButton picConvo, picConvo.Width - 102, picConvo.Height - 30, ButtonList(0), False
            picConvo.Refresh
            ConvoAction = -1
        End If
    Loop
    Frozen = False
    Screen.MousePointer = OldPointer
End Sub

Public Sub DialogClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer, rc As Long, ButtonCnt As Integer, PosY As Integer
    ' Count the available buttons (compatabiity issues here)
    For c = 0 To 4
        If ButtonList(c) <> "" Then
            ButtonCnt = c + 1
        End If
    Next c
    ' Check for button clicks
    For c = 1 To ButtonCnt
        If PointIn(AtX, AtY, picConvo.Width - 6 - 96 * c, picConvo.Height - 30, 90, 18) Then
            ShowButton picConvo, picConvo.Width - 6 - 96 * c, picConvo.Height - 30, ButtonList(c - 1), ButtonDown
            picConvo.Refresh
            If ButtonDown = False Then
                PlayClick
                ConvoAction = ButtonCnt - c
            End If
        End If
    Next c
    ' Check for DialogReply Clicks
    If DialogStyle = bdDlgWithReply Then
        If PointIn(AtX, AtY, 88, 34, 354, picConvo.Height - 70) And ButtonDown = False Then
            ' Choose a Reply
            PosY = DialogReplyHeight(0) - 4
            For c = 1 To DialogReplyTop
                If PointIn(AtX, AtY, 88, PosY, 354, DialogReplyHeight(c)) Then
                    PlayClick
                    ConvoAction = c - 1
                    Exit For
                End If
                PosY = PosY + DialogReplyHeight(c) + 4
            Next c
        End If
    End If
End Sub

Private Sub DialogReplyMove(AtX As Integer, AtY As Integer)
    Dim c As Integer, PosY As Integer
    PosY = DialogReplyHeight(0) - 4
    For c = 1 To DialogReplyTop
        If PointIn(AtX, AtY, 88, PosY, 354, DialogReplyHeight(c)) And c <> DialogReplySelect Then
            DialogReplySelect = c
            DialogReplyShow
            Exit For
        End If
        PosY = PosY + DialogReplyHeight(c) + 4
    Next c
End Sub

Public Sub DialogBrief(CreatureX As Variant, Text As String)
    Dim CreatureZ As Creature, Found As Integer, c As Integer
    Dim DialogX As DialogStack
    
    Found = False
    If IsObject(CreatureX) Then
        Found = True
    Else
        If CreatureX = "CreatureWithTurn" Then
            Set CreatureZ = CreatureWithTurn
            Found = True
        ElseIf CreatureX = "CreatureWithTurn" Then
            Set CreatureZ = CreatureWithTurn
            Found = True
        ElseIf CreatureX = "CreatureTarget" Then
            Set CreatureZ = CreatureTarget
            Found = True
        Else
            For c = 1 To Tome.Creatures.Count
                If InStr(Tome.Creatures(c).Name, CreatureX) > 0 Then
                    Set CreatureZ = Tome.Creatures(c)
                    Found = True
                    Exit For
                End If
            Next c
            If Not Found Then
                For c = 1 To EncounterNow.Creatures.Count
                    If InStr(EncounterNow.Creatures(c).Name, CreatureX) > 0 Then
                        Set CreatureZ = EncounterNow.Creatures(c)
                        Found = True
                        Exit For
                    End If
                Next c
            End If
        End If
    End If
    ' If not found then it's the DM Orb
    If Not Found Then
        Set CreatureZ = New Creature
        CreatureZ.Name = "DM"
    End If
    ' Find new available unused index idenifier
    c = 1
    For Each DialogX In DialogBriefSet
        If DialogX.Index >= c Then
            c = DialogX.Index + 1
        End If
    Next DialogX
    ' Set the index and add the Topic.
    Set DialogX = New DialogStack
    DialogX.Index = c
    DialogX.Text = Text
    Set DialogX.CreatureTalking = CreatureZ
    DialogBriefSet.Add Item:=DialogX, Key:="D" & DialogX.Index
    tmrDialogBrief.Enabled = True
End Sub

Private Sub DialogEnter(Text As String)
    picConvoEnter.Cls
    ShowText picConvoEnter, 6, 7, picConvoEnter.Width - 12, 14, bdFontNoxiousWhite, Text & "\", False, False
    DialogText = Text
    picConvoEnter.SetFocus
End Sub

Private Sub DialogShowFaceBrief(CreatureX As Creature)
    Dim rc As Long, x As Integer, y As Integer
    x = 14: y = 37
    rc = BitBlt(picDialogBrief.hdc, x - 4, y - 4, 74, 84, picMisc.hdc, 0, 36, SRCCOPY)
    If CreatureX.Name = "DM" Then
        ShowText picDialogBrief, 0, 12, picDialogBrief.Width, 14, bdFontElixirWhite, "Game Master", True, False
        rc = BitBlt(picDialogBrief.hdc, x, y, 66, 76, picFaces.hdc, bdFaceDM, 0, SRCCOPY)
    ElseIf CreatureX.Name = "CreatureWithTurn" Then
        ShowText picDialogBrief, 0, 12, picDialogBrief.ScaleWidth, 14, bdFontElixirWhite, CreatureWithTurn.Name, True, False
        rc = BitBlt(picDialogBrief.hdc, x, y, 66, 76, _
            picFaces.hdc, bdFaceMin + CreatureWithTurn.Pic * 66, 0, SRCCOPY)
    Else
        ShowText picDialogBrief, 0, 12, picDialogBrief.Width, 14, bdFontElixirWhite, CreatureX.Name, True, False
        rc = BitBlt(picDialogBrief.hdc, x, y, 66, 76, picFaces.hdc, bdFaceMin + CreatureX.Pic * 66, 0, SRCCOPY)
    End If
    picDialogBrief.Refresh
End Sub

Private Sub DialogShowFace(CreatureX As Variant)
    Dim rc As Long, c As Integer, Found As Integer
    Dim x As Integer, y As Integer
    x = 14: y = 37
    ' Paint frame
    rc = BitBlt(picConvo.hdc, x - 4, y - 4, 74, 84, picMisc.hdc, 0, 36, SRCCOPY)
    ' Paint Creature portrait
    If IsObject(CreatureX) Then
        rc = BitBlt(picConvo.hdc, x, y, 66, 76, picFaces.hdc, bdFaceMin + CreatureX.Pic * 66, 0, SRCCOPY)
    Else
        If CreatureX = "CreatureWithTurn" Then
            rc = BitBlt(picConvo.hdc, x, y, 66, 76, picFaces.hdc, bdFaceMin + CreatureWithTurn.Pic * 66, 0, SRCCOPY)
        ElseIf CreatureX = "CreatureNow" Then
            rc = BitBlt(picConvo.hdc, x, y, 66, 76, picFaces.hdc, bdFaceMin + CreatureWithTurn.Pic * 66, 0, SRCCOPY)
        ElseIf CreatureX = "CreatureTarget" Then
            rc = BitBlt(picConvo.hdc, x, y, 66, 76, picFaces.hdc, bdFaceMin + CreatureTarget.Pic * 66, 0, SRCCOPY)
        Else
            Found = False
            For c = 1 To Tome.Creatures.Count
                If InStr(Tome.Creatures(c).Name, CreatureX) > 0 Then
                    rc = BitBlt(picConvo.hdc, x, y, 66, 76, picFaces.hdc, bdFaceMin + Tome.Creatures(c).Pic * 66, 0, SRCCOPY)
                    Found = True
                    Exit For
                End If
            Next c
            If Not Found Then
                For c = 1 To EncounterNow.Creatures.Count
                    If InStr(EncounterNow.Creatures(c).Name, CreatureX) > 0 Then
                        rc = BitBlt(picConvo.hdc, x, y, 66, 76, picFaces.hdc, bdFaceMin + EncounterNow.Creatures(c).Pic * 66, 0, SRCCOPY)
                        Found = True
                        Exit For
                    End If
                Next c
                If Not Found Then
                    rc = BitBlt(picConvo.hdc, x, y, 66, 76, picFaces.hdc, bdFaceDM, 0, SRCCOPY)
                    Found = True
                End If
            End If
        End If
    End If
    picConvo.Refresh
End Sub

Private Sub DialogBuySellClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer
    If PointIn(AtX, AtY, picBuySell.ScaleWidth - 102, picBuySell.ScaleHeight - 30, 90, 18) Then
        ' Done
        ShowButton picBuySell, picBuySell.ScaleWidth - 102, picBuySell.ScaleHeight - 30, "Done", ButtonDown
        picBuySell.Refresh
        If ButtonDown = False Then
            PlayClick
            picBuySell.Visible = False
        End If
    ElseIf PointIn(AtX, AtY, 41, picBuySell.ScaleHeight - 30, 90, 18) And BuySelect > 0 Then
        ' Buy
        ShowButton picBuySell, 41, picBuySell.ScaleHeight - 30, "Buy", ButtonDown
        picBuySell.Refresh
        If ButtonDown = False Then
            PlayClick
            DialogBuySellTransaction True
        End If
    ElseIf PointIn(AtX, AtY, 351, picBuySell.ScaleHeight - 30, 90, 18) And SellSelect > 0 Then
        ' Sell
        ShowButton picBuySell, 351, picBuySell.ScaleHeight - 30, "Sell", ButtonDown
        picBuySell.Refresh
        If ButtonDown = False Then
            PlayClick
            DialogBuySellTransaction False
        End If
    ElseIf PointIn(AtX, AtY, 644, 44, 18, 312) And SellList.Count > 0 Then
        ' Sell ScrollBar
        If ScrollBarClick(AtX, AtY, ButtonDown, picBuySell, 644, 44, 312, SellTop, SellList.Count + 1, 3) = True Then
            DialogBuySellShow
        End If
    ElseIf PointIn(AtX, AtY, 357, 50, 278, 306) And ButtonDown = True And SellList.Count > 0 Then
        ' Select Item to Sell
        c = Int((AtY - 50) / 102)
        If IsBetween(c, 0, 2) Then
            SellSelect = SellTop + c
            DialogBuySellShow
            PlayClick
        End If
    ElseIf PointIn(AtX, AtY, 23, 44, 18, 312) And BuyList.Count > 0 Then
        ' Buy ScrollBar
        If ScrollBarClick(AtX, AtY, ButtonDown, picBuySell, 23, 44, 312, BuyTop, BuyList.Count + 1, 3) = True Then
            DialogBuySellShow
        End If
    ElseIf PointIn(AtX, AtY, 43, 50, 278, 306) And ButtonDown = False And BuyList.Count > 0 Then
        ' Select to Buy
        c = Int((AtY - 50) / 102)
        If IsBetween(c, 0, 2) Then
            BuySelect = BuyTop + c
            DialogBuySellShow
            PlayClick
        End If
    End If
End Sub

Private Sub DialogBuySellTransaction(IsBuying As Integer)
    Dim ItemX As Item, ItemZ As Item
    Dim CreatureFrom As Creature, CreatureTo As Creature
    Dim NoFail As Integer
    If IsBuying = True Then
        Set ItemX = BuyList(BuySelect)
        If ItemX.IsMoney = True Then
            GlobalOffer = CLng(ItemX.Value)
        Else
            GlobalOffer = CLng(ItemX.Value + ItemX.Value * BuyRate)
        End If
        Set CreatureFrom = CreatureSelling
        Set CreatureTo = CreatureWithTurn
    Else
        Set ItemX = SellList(SellSelect)
        If ItemX.IsMoney = True Then
            GlobalOffer = CLng(ItemX.Value)
        Else
            GlobalOffer = CLng(ItemX.Value - ItemX.Value * BuyRate)
        End If
        Set CreatureFrom = CreatureWithTurn
        Set CreatureTo = CreatureSelling
    End If
    ' Fire PreSell Triggers
    Set CreatureNow = CreatureFrom
    Set ItemNow = ItemX
    NoFail = FireTriggers(CreatureNow, bdPreSellItem)
    If NoFail = True Then
        Set CreatureNow = CreatureFrom
        Set ItemNow = ItemX
        NoFail = FireTriggers(ItemX, bdPreSellItem)
        ' Fire PreBuy Triggers
        If NoFail = True Then
            Set CreatureNow = CreatureTo
            Set ItemNow = ItemX
            NoFail = FireTriggers(CreatureNow, bdPreBuyItem)
            If NoFail = True Then
                Set CreatureNow = CreatureTo
                Set ItemNow = ItemX
                NoFail = FireTriggers(ItemX, bdPreBuyItem)
            End If
        End If
    End If
    If ItemX.Capacity > 0 And ItemX.Items.Count > 0 Then
        If IsBuying = True Then
            DialogDM "You cannot buy the " & ItemX.Name & " while it contains items."
        Else
            DialogDM "You cannot sell the " & ItemX.Name & " while it contains items."
        End If
        NoFail = False
    End If
    If NoFail = True Then
        ' Check if Buyer has the funds (NPCs automatically have unlimited funds)
        If IsBuying = True Then
            ' Check if have enough money to buy
            If CreatureWithTurn.Money < GlobalOffer Then
                DialogDM CreatureWithTurn.Name & " doesn't have enough money to buy the " & ItemX.Name & "."
                Exit Sub
            End If
            ' Remove the Funds
            CreatureWithTurn.Money = CreatureWithTurn.Money - GlobalOffer
        Else
            ' Check if PC can UnReady the Item selling
            If UnReadyItem(CreatureWithTurn, ItemX) = False Then
                Exit Sub
            End If
            ' Grant Funds
            Set ItemZ = New Item
            ItemZ.IsMoney = True
            ItemZ.Name = "Gold Piece"
            ItemZ.Value = GlobalOffer
            ItemZ.Count = GlobalOffer
            ItemZ.CanCombine = True
            ItemZ.PictureFile = "gold1.bmp"
            If CombineWithAnything(CreatureWithTurn, ItemZ) = False Then
                CreatureWithTurn.AddItem.Copy ItemZ
            End If
        End If
        ' Move Item
        If IsBuying = True Then
            BuyFrom.RemoveItem "I" & ItemX.Index
            Set ItemZ = CreatureWithTurn.AddItem
            BuyList.Remove BuySelect
            SellList.Add Item:=ItemZ
            SellTop = Greatest(SellTop, 1)
            BuySelect = BuySelect - 1
            If BuyTop + 2 > BuyList.Count Then
                BuyTop = Greatest(BuyTop - 1, BuyList.Count)
            End If
        Else
            CreatureWithTurn.RemoveItem "I" & ItemX.Index
            Set ItemZ = BuyFrom.AddItem
            SellList.Remove SellSelect
            BuyList.Add Item:=ItemZ
            BuyTop = Greatest(BuyTop, 1)
            SellSelect = SellSelect - 1
            If SellTop + 2 > SellList.Count Then
                SellTop = Greatest(SellTop - 1, SellList.Count)
            End If
        End If
        ItemZ.Copy ItemX
        ' Fire PostBuy Triggers
        Set CreatureNow = CreatureTo
        Set ItemNow = ItemZ
        NoFail = FireTriggers(CreatureTo, bdPostBuyItem)
        If NoFail = True Then
            Set CreatureNow = CreatureTo
            Set ItemNow = ItemZ
            NoFail = FireTriggers(ItemX, bdPostBuyItem)
            ' Fire PostSell Triggers
            If NoFail = True Then
                Set CreatureNow = CreatureFrom
                Set ItemNow = ItemZ
                NoFail = FireTriggers(CreatureNow, bdPostSellItem)
                If NoFail = True Then
                    Set CreatureNow = CreatureFrom
                    Set ItemNow = ItemZ
                    NoFail = FireTriggers(ItemX, bdPostSellItem)
                End If
            End If
        End If
        ' Redisplay
        DialogBuySellShow
    End If
End Sub

Private Sub DialogBuySellShow()
    Dim rc As Long, c As Integer, ItemX As Item, n As Integer, Font As Integer
    Dim SellPrice As Long, Width As Integer, Height As Integer, Text As String
    picBuySell.Cls
    ' Show Names
    ShowText picBuySell, 47, 12, 284, 14, bdFontElixirWhite, CreatureSelling.Name, 0, False
    ShowText picBuySell, 351, 12, 284, 14, bdFontElixirWhite, CreatureWithTurn.Name, 0, False
    ' Show CreatureNow's amount of Money
    ShowText picBuySell, 351, 12, 284, 14, bdFontElixirWhite, Format(CreatureWithTurn.Money, "###,###,##0") & " GP", 1, False
    ' List PC Buying Items
    If BuyList.Count > 0 And BuyTop > 0 Then
        n = 0
        For c = BuyTop To Least(BuyTop + 2, BuyList.Count)
            Set ItemX = BuyList(c)
            ' Show Picture
            LoadItemPic ItemX
            Width = ItemPicWidth(ItemX.Pic)
            Height = ItemPicHeight(ItemX.Pic)
            rc = BitBlt(picBuySell.hdc, 43 + (64 - Width) / 2, 48 + 102 * n + (96 - Height) / 2, Width, Height, picItem.hdc, 64 * ItemX.Pic - 64, 96, SRCAND)
            rc = BitBlt(picBuySell.hdc, 43 + (64 - Width) / 2, 48 + 102 * n + (96 - Height) / 2, Width, Height, picItem.hdc, 64 * ItemX.Pic - 64, 0, SRCPAINT)
            If ItemX.Capacity > 0 Then
                ShowText picBuySell, 43 + (64 - Width) / 2, 48 + 102 * n + (96 - Height) / 2, Width, 10, bdFontSmallWhite, "(" & ItemX.Items.Count & ")", 1, False
            End If
            If ItemX.Count > 1 Then
                ShowText picBuySell, 43 + (64 - Width) / 2, 48 + 102 * n + Height - 10 + (96 - Height) / 2, Width, 10, bdFontSmallWhite, ItemX.Count, True, False
            End If
            ' Show Description and Value
            If BuySelect = c Then
                Font = bdFontNoxiousGold
            Else
                Font = bdFontNoxiousWhite
            End If
            ShowText picBuySell, 115, 56 + 102 * n, 214, 14, Font, ItemX.NameText, True, False
            ShowText picBuySell, 115, 74 + 102 * n, 214, 42, Font, "Bulk " & ItemX.Bulk & "  Wgt " & ItemX.Weight, True, False
            If ItemX.WearType < 10 Then   ' Potential Armor
                Text = "Protect " & ItemX.Resistance & "%"
            ElseIf ItemX.Damage > 0 Then    ' Potential Weapon
                Text = "Damage " & (ItemX.Damage - 1) Mod 5 + 1 & "d" & Int(((ItemX.Damage - 1) Mod 25) / 5) * 2 + 4
                If ItemX.Damage - 1 > 24 Then
                    Text = Text & "+" & Int((ItemX.Damage - 1) / 25)
                End If
            Else
                Text = ""
            End If
            ShowText picBuySell, 115, 92 + 102 * n, 214, 14, Font, Text, True, False
            ShowText picBuySell, 115, 128 + 102 * n, 214, 14, Font, Format(CLng(ItemX.Value + ItemX.Value * BuyRate), "###,###,##0") & " GP", True, False
            n = n + 1
        Next c
    End If
    ScrollBarShow picBuySell, 23, 44, 312, BuyTop, BuyList.Count - 2, 0
    ' List PC Selling Items
    If SellList.Count > 0 And SellTop > 0 Then
        n = 0
        For c = SellTop To Least(SellTop + 2, SellList.Count)
            Set ItemX = SellList(c)
            ' Show Picture
            LoadItemPic ItemX
            Width = ItemPicWidth(ItemX.Pic)
            Height = ItemPicHeight(ItemX.Pic)
            rc = BitBlt(picBuySell.hdc, 578 + (64 - Width) / 2, 48 + 102 * n + (96 - Height) / 2, Width, Height, picItem.hdc, 64 * ItemX.Pic - 64, 96, SRCAND)
            rc = BitBlt(picBuySell.hdc, 578 + (64 - Width) / 2, 48 + 102 * n + (96 - Height) / 2, Width, Height, picItem.hdc, 64 * ItemX.Pic - 64, 0, SRCPAINT)
            If ItemX.Capacity > 0 Then
                ShowText picBuySell, 578 + (64 - Width) / 2, 48 + 102 * n + (96 - Height) / 2, Width, 10, bdFontSmallWhite, "(" & ItemX.Items.Count & ")", 1, False
            End If
            If ItemX.Count > 1 Then
                ShowText picBuySell, 578 + (64 - Width) / 2, 48 + 102 * n + Height - 10 + (96 - Height) / 2, Width, 10, bdFontSmallWhite, ItemX.Count, True, False
            End If
            ' Show Description and Value
            If SellSelect = c Then
                Font = bdFontNoxiousGold
            Else
                Font = bdFontNoxiousWhite
            End If
            ' Show if wearing
            If ItemX.IsReady = True Then
                ShowText picBuySell, 357, 56 + 102 * n, 214, 14, Font, ItemX.NameText & " (Worn)", True, False
            Else
                ShowText picBuySell, 357, 56 + 102 * n, 214, 14, Font, ItemX.NameText, True, False
            End If
            ShowText picBuySell, 357, 74 + 102 * n, 214, 42, Font, "Bulk " & ItemX.Bulk & "  Wgt " & ItemX.Weight, True, False
            If ItemX.WearType < 10 Then   ' Potential Armor
                Text = "Protect " & ItemX.Resistance & "%"
            ElseIf ItemX.Damage > 0 Then    ' Potential Weapon
                Text = "Damage " & (ItemX.Damage - 1) Mod 5 + 1 & "d" & Int(((ItemX.Damage - 1) Mod 25) / 5) * 2 + 4
                If ItemX.Damage - 1 > 24 Then
                    Text = Text & "+" & Int((ItemX.Damage - 1) / 25)
                End If
            Else
                Text = ""
            End If
            ShowText picBuySell, 357, 92 + 102 * n, 214, 14, Font, Text, True, False
            ShowText picBuySell, 357, 128 + 102 * n, 214, 14, Font, Format(CLng(ItemX.Value - ItemX.Value * BuyRate), "###,###,##0") & " GP", True, False
            n = n + 1
        Next c
    End If
    ScrollBarShow picBuySell, 644, 44, 312, SellTop, SellList.Count - 2, 0
    ' Show Buttons
    ShowButton picBuySell, 41, picBuySell.ScaleHeight - 30, "Buy", False
    ShowButton picBuySell, 351, picBuySell.ScaleHeight - 30, "Sell", False
    ShowButton picBuySell, picBuySell.ScaleWidth - 102, picBuySell.ScaleHeight - 30, "Done", False
    picBuySell.ZOrder 0
    picBuySell.Visible = True
End Sub

Private Sub DialogBuySellPC()
    ' Set up CreatureWithTurn to sell stuff
    Dim ItemX As Item, ItemZ As Item
    Set SellList = New Collection
    For Each ItemX In CreatureWithTurn.Items
        If ItemX.IsMoney = False Then
            SellList.Add Item:=ItemX
        End If
    Next ItemX
    SellTop = Least(1, SellList.Count): SellSelect = SellTop
End Sub

Public Sub DialogBuySell(TriggerX As Trigger, Style As Integer, Rate As Integer)
    ' CreatureTarget Buys and Sells ItemNow for a fixed amount = ItemNow.Value +/- (ItemNow.Value * (Rate/100))
    Dim ItemX As Item, ItemZ As Item, DialogTalkVisible As Integer
    ' Setup CreatureSelling as CreatureTarget
    Set CreatureSelling = CreatureTarget
    ' Setup list of Items to Sell
    Select Case Style
        Case 0  ' Creature
            Set BuyFrom = CreatureTarget
        Case 1  ' Encounter
            Set BuyFrom = EncounterNow
        Case 2  ' Trigger
            Set BuyFrom = TriggerX
    End Select
    ' Set up buy/sell variables Transactions
    Set BuyList = New Collection
    For Each ItemX In BuyFrom.Items
        If ItemX.IsMoney = False Then
            BuyList.Add Item:=ItemX
        End If
    Next ItemX
    BuyTop = Least(1, BuyList.Count): BuySelect = BuyTop
    BuyRate = Rate / 100: BuyStyle = Style
    ' Set up CreatureWithTurn items
    DialogBuySellPC
    ' Hide Talk box if talking
    DialogTalkVisible = picTalk.Visible
    picTalk.Visible = False
    ' Do some Transations
    DialogBuySellShow
    ' Wait here until done shopping
    Do Until picBuySell.Visible = False
        DoEvents
    Loop
    ' Show Talk box if was talking
    picTalk.Visible = DialogTalkVisible
End Sub

Public Sub DialogHide()
    picConvo.Visible = False
    picMap.SetFocus
    frmMain.Refresh
End Sub

Private Function SorceryQueRune(CreatureX As Creature, RuneToQue As Integer) As Integer
    Dim c As Integer, rc As Integer, Cost As Integer
    ' If blank rune to que then bad
    If RuneToQue < 0 Then
        SorceryQueRune = False
        Exit Function
    End If
    ' Que Rune to next available slot.
    For c = CreatureX.RuneQueLimit To 5
        If CreatureX.Runes(c) = 0 Then
            Exit For
        End If
    Next c
    ' If RunePool is drained or there's no room left in the que, do nothing.
    If Map.Runes(RuneToQue) < 1 Or RuneToQue < 0 Or c > 5 Then
        PlayClickPass
        SorceryQueRune = False
        Exit Function
    End If
    ' Show before take Rune
    BorderDrawSides True, RuneToQue
    BorderDrawButtons 0
    frmMain.Refresh
    PlayClickCast
    ' Que the Rune
    CreatureX.Runes(c) = RuneToQue + 1
    Map.Runes(RuneToQue) = Map.Runes(RuneToQue) - 1
    ' Show after
    BorderDrawSides True, -1
    BorderDrawButtons 0
    frmMain.Refresh
    SorceryQueRune = True
End Function

Private Sub SorceryTrigger(CreatureX As Creature, OwnerObjectX As Object, TriggerX As Trigger)
    Dim c As Integer, i As Integer, Found As Integer, NoFail As Integer
    Dim SpellRunes As String, QuedRunes As String, EterniumCost As Integer
    QuedRunes = ""
    For c = 5 To 0 Step -1
        QuedRunes = QuedRunes & Chr(CreatureX.Runes(c) + 64)
    Next c
    ' Check for Rune match
    If TriggerX.Statements(1).Statement = 23 Then   ' Rune Statement
        SpellRunes = ""
        For c = 5 To 0 Step -1
            If TriggerX.Statements(1).B(c) > 0 Then
                SpellRunes = SpellRunes & Chr(TriggerX.Statements(1).B(c) + 64)
            End If
        Next c
        For i = 6 To CreatureX.RuneTop Step -2
            If IsBetween(InStr(Mid(QuedRunes, 7 - i), SpellRunes), 1, 2) Then
                If i - CreatureX.RuneTop < 2 Then
                    MessageShow "Casting " & TriggerX.Name, 0
                    ' Check if Fizzle
                    If Int(Rnd * 100) + 1 < GlobalSpellFizzleChance And _
                        ((TriggerX.Statements(1).B(6) And &H1) > 0) Then
                        If picGrid.Visible = True Then
                            MessageShow TriggerX.Name & " fizzles!", 0
                        Else
                            DialogDM TriggerX.Name & " fizzles!"
                        End If
                    Else
                        ' Set GlobalSaveStyle value if the Trigger has the Rune Statement with Save Checked
                        If (TriggerX.Statements(1).B(6) And &H2) > 0 Then
                            GlobalSaveStyle = TriggerX.Styles
                        Else
                            GlobalSaveStyle = 0
                        End If
                        ' Cast the Spell
                        Set CreatureNow = CreatureWithTurn
                        Set ItemNow = CreatureWithTurn.ItemInHand
                        If picGrid.Visible = True Then
                            Set CreatureTarget = CreatureWithTurn.CreatureTarget
                        End If
                        NoFail = FireTrigger(OwnerObjectX, TriggerX)
                        ' Turn off the GlobalSaveStyle
                        GlobalSaveStyle = 0
                    End If
                Else
                    MessageShow "Invoking " & TriggerX.Name, 0
                End If
            End If
        Next i
    End If
End Sub

Public Function SorceryMatchRunes(CreatureX As Creature, Runes() As Byte, CastIt As Integer) As Integer
    Dim c As Integer, n As Integer, i As Integer, k As Integer, Found As Integer
    Dim OldPointer As Integer
    ' Returns 0= Ok, 1 = Not Enough ActionPoints, 2 = Undefined, 3 = Too Many Runes, 4 = Not Enough Runes, 99 = Undefined
    OldPointer = Screen.MousePointer
    Screen.MousePointer = 11
    SorceryMatchRunes = 0
    ' Count the Runes (0 to 5)
    For c = 0 To 5
        If Runes(c) > 0 Then
            n = c
        End If
    Next c
    ' Match the Runes
    Found = False
    For c = 0 To CreatureX.RuneQueLimit - 1
        ' Check if beyond limit of RuneQue
        If c + n > 5 Then
            Exit For
        End If
        ' Check for matching Runes
        For i = 0 To n
            If CreatureX.Runes(c + i) <> Runes(i) And CreatureX.Runes(c + i) <> 0 Then
                Exit For
            End If
        Next i
        If i > n Then
            Found = True
            Exit For
        End If
    Next c
    ' If piggy-back, then set starting Rune and new length
    If Found = True Then
        c = CreatureX.RuneQueLimit - c
        n = n - c
    Else
        c = 0
    End If
    ' Check if have enough ActionPoints,  room in RuneQue
    If picGrid.Visible = True And CreatureX.ActionPoints < 10 Then
        SorceryMatchRunes = 1
    ElseIf c + n > 5 Then
        SorceryMatchRunes = 3
    ElseIf CastIt = True Then
        CreatureX.ActionPoints = 0
        If picGrid.Visible = True Then
            CombatDraw
        End If
        For i = c To c + n
            k = SorceryQueRune(CreatureX, Runes(i) - 1)
            If k = False Then
                SorceryMatchRunes = 4
                Exit For
            End If
        Next i
        ' Lock in the RuneQueLimit
        For c = 5 To 0 Step -1
            If CreatureX.Runes(c) > 0 Then
                CreatureX.RuneQueLimit = c + 1
                Exit For
            End If
        Next c
        ' Invoke (if possible)
        If CreatureX.RuneTop = 0 Then
            If picGrid.Visible = True Then
                CreatureX.RuneTop = 2
            Else
                CreatureX.RuneTop = Least(CreatureX.RuneQueLimit, 6)
            End If
            SorceryCast CreatureX
        End If
    Else
        ' Check for available in RunePool
        Found = False
        For i = c To c + n
            If Map.Runes(Runes(i) - 1) < 1 Then
                Found = True
                Exit For
            End If
        Next i
        If Found = True Then
            SorceryMatchRunes = 4
        Else
            SorceryMatchRunes = 0
        End If
    End If
    Screen.MousePointer = OldPointer
End Function

Public Sub SorceryInvokeNext(CreatureX As Creature)
    If CreatureX.RuneTop > 0 Then
        CreatureX.RuneTop = CreatureX.RuneTop + 2
        SorceryCast CreatureX
    End If
End Sub

Private Sub SorceryCastTrigger(CreatureX As Creature, ParentX As Object)
    Dim TriggerX As Trigger
    For Each TriggerX In ParentX.Triggers
        If TriggerX.TriggerType = bdOnCast Or TriggerX.TriggerType = bdOnCastTarget Then
            SorceryTrigger CreatureX, ParentX, TriggerX
        End If
        SorceryCastTrigger CreatureX, TriggerX
    Next TriggerX
End Sub

Public Sub SorceryCast(CreatureX As Creature)
    Dim c As Integer, i As Integer, Found As Integer
    Dim TriggerX As Trigger, TriggerZ As Trigger, ItemX As Item
    ' Find OnCast Triggers on CreatureX
    SorceryCastTrigger CreatureX, CreatureX
    ' Find OnCast Triggers on ready items
    For Each ItemX In CreatureX.Items
        If ItemX.IsReady = True Then
            SorceryCastTrigger CreatureX, ItemX
        End If
    Next ItemX
    ' Clear out Runes if not in Combat or at end of Que in combat
    If picGrid.Visible = False Or (CreatureX.RuneTop >= CreatureX.RuneQueLimit And CreatureX.RuneTop > 2) Then
        For c = 0 To 5
            CreatureX.Runes(c) = 0
        Next
        CreatureX.RuneTop = 0
        CreatureX.RuneQueLimit = 0
    End If
End Sub

Private Sub TalkMove(AtX As Integer, AtY As Integer)
    Dim c As Integer, PosY As Integer
    PosY = ReplyHeight(0) - 4
    For c = 1 To ReplyTop
        If PointIn(AtX, AtY, 119, PosY, 306, ReplyHeight(c)) And c <> ReplySelect Then
            ReplySelect = c
            TalkList
            Exit For
        End If
        PosY = PosY + ReplyHeight(c) + 4
    Next c
End Sub

Private Sub TalkReply(Index As Integer)
    Dim c As Integer, NoFail As Integer, Abort As Integer, Found As Integer, FactFound As Integer
    Dim ConvoX As Conversation, TopicX As Topic, FactoidX As Factoid, FactoidZ As Factoid
    ' Set up Creature and Conversation
    Set CreatureTarget = ScrollList(ScrollSelect)
    Set CreatureNow = CreatureWithTurn
    If CreatureTarget.CurrentConvo = 0 Then
        ReplyList(0) = CreatureTarget.Name & " doesn't want to talk right now."
        Set ConvoX = New Conversation
    ElseIf Index = 0 And CreatureTarget.Conversations.Count > 0 Then
        ' Establish default Replies
        Found = False
        For Each ConvoX In CreatureTarget.Conversations
            If ConvoX.Index = CreatureTarget.CurrentConvo Then
                Set ConvoX = CreatureTarget.Conversations("C" & CreatureTarget.CurrentConvo)
                Found = True
                Exit For
            End If
        Next ConvoX
        ' If default convo is misplaced, can't talk.
        If Found = False Then
            ReplyList(0) = CreatureTarget.Name & " doesn't want to talk right now."
            Set ConvoX = New Conversation
        End If
        If ConvoX.HaveTalked = True And Len(ConvoX.SecondTalk) > 0 Then
            ReplyList(0) = ConvoX.SecondTalk
        Else
            ConvoX.HaveTalked = True
            ReplyList(0) = ConvoX.FirstTalk
        End If
    Else
        Set ConvoX = CreatureTarget.Conversations("C" & CreatureTarget.CurrentConvo)
        Set TopicX = ConvoX.Topics("Q" & ReplyIndex(Index))
        ReplyList(0) = TopicX.Reply
        Abort = False
        Select Case TopicX.Action
            Case 0  ' Do Nothing
            Case 1  ' SetConvo
                CreatureTarget.CurrentConvo = TopicX.ActionRef
                Set ConvoX = CreatureTarget.Conversations("C" & CreatureTarget.CurrentConvo)
            Case 2  ' Remove
                TopicX.Default = False
            Case 3  ' Add
                CreatureTarget.Conversations("C" & CreatureTarget.CurrentConvo).Topics("Q" & TopicX.ActionRef).Default = True
            Case 4  ' Replace
                TopicX.Default = False
                CreatureTarget.Conversations("C" & CreatureTarget.CurrentConvo).Topics("Q" & TopicX.ActionRef).Default = True
            Case 5  ' Close
                Abort = True
        End Select
        ' Fire any Post-Topic Triggers
        NoFail = FireTriggers(TopicX, bdPostTopic)
        If Abort = True Or NoFail = False Then
            picTalk.Visible = False
            Frozen = False
            picMap.SetFocus
            Exit Sub
        End If
    End If
    ' List Topics
    c = 1
    For Each TopicX In ConvoX.Topics
        ' Check for Factoid existence
        Found = True
        For Each FactoidX In TopicX.Factoids
            FactFound = False
            For Each FactoidZ In Tome.Factoids
                If FactoidX.Text = FactoidZ.Text Then
                    FactFound = True
                    Exit For
                End If
            Next FactoidZ
            If FactFound = False Then
                Found = False
                Exit For
            End If
        Next FactoidX
        ' Check for PreTopic Triggers
        NoFail = FireTriggers(TopicX, bdPreTopic)
        If NoFail And Found = True Then
            If TopicX.Default = True And c < 11 Then
                ReplyList(c) = TopicX.Say
                ReplyIndex(c) = TopicX.Index
                c = c + 1
            End If
        End If
    Next TopicX
    ReplyTop = c - 1
    TalkList
End Sub

Private Sub TalkClick(AtX As Integer, AtY As Integer, ButtonDown As Integer)
    Dim c As Integer, PosY As Integer
    If PointIn(AtX, AtY, 350, 363, 90, 18) Then
        ShowButton picTalk, 350, 363, "Done", ButtonDown
        picTalk.Refresh
        If ButtonDown = False Then
            PlayClick
            picTalk.Visible = False
            Frozen = False
            picMap.SetFocus
        End If
    ElseIf PointIn(AtX, AtY, 18, 38, 66, 316) And ButtonDown = False Then
        ' Pick a person to talk with
        ScrollSelect = Least(ScrollTop + Greatest(Least(Int((AtY - 38) / 80), 3), 0), ScrollList.Count)
        TalkReply 0
        PlayClick
    ElseIf PointIn(AtX, AtY, 85, 37 + 18, 18, ScrollThumbY - (37 + 18)) And ButtonDown Then
        ' Big Scroll Up
        ScrollTop = ScrollTop - 3
        TalkList
        PlayClick
    ElseIf PointIn(AtX, AtY, 85, 37, 18, 18) Then
        ' Scroll Up
        If ButtonDown Then
            ScrollThumbY = ScrollBarShow(picConvoList, 85, 37, 317, ScrollTop, ScrollList.Count - 3, 1)
            picConvoList.Refresh
        Else
            ScrollTop = ScrollTop - 1
            TalkList
            PlayClick
        End If
    ElseIf PointIn(AtX, AtY, 85, ScrollThumbY + 18, 18, (37 + 317) - 36 - ScrollThumbY) And ButtonDown Then
        ' Big Scroll Down
        ScrollTop = ScrollTop + 3
        TalkList
        PlayClick
    ElseIf PointIn(AtX, AtY, 85, (37 + 317) - 18, 18, 18) Then
        ' Scroll Down
        If ButtonDown Then
            ScrollThumbY = ScrollBarShow(picConvoList, 85, 37, 317, ScrollTop, ScrollList.Count - 3, 2)
            picConvoList.Refresh
        Else
            ScrollTop = Greatest(Least(ScrollTop + 1, ScrollList.Count - 3), 1)
            TalkList
            PlayClick
        End If
    ElseIf PointIn(AtX, AtY, 119, 42, 312, 306) And ButtonDown = False Then
        ' Choose a Reply
        PosY = ReplyHeight(0) - 4
        For c = 1 To ReplyTop
            If PointIn(AtX, AtY, 119, PosY, 306, ReplyHeight(c)) Then
                PlayClick
                TalkReply c
                Exit For
            End If
            PosY = PosY + ReplyHeight(c) + 4
        Next c
    End If
End Sub

Private Sub TalkList()
    Dim c As Integer, rc As Long, PosY As Integer
    Dim CreatureX As Creature
    ' List Portraits
    picTalk.Cls
    ShowText picTalk, 0, 12, picTalk.Width, 14, bdFontElixirWhite, "Talk with " & CreatureTarget.Name, True, False
    ScrollTop = Greatest(Least(ScrollTop, ScrollList.Count - 3), 1)
    ScrollSelect = Least(Greatest(ScrollSelect, 1), ScrollList.Count)
    For c = ScrollTop To Least(ScrollTop + 3, ScrollList.Count)
        ' Load and show picture
        Set CreatureX = ScrollList(c)
        LoadCreaturePic CreatureX
        rc = BitBlt(picTalk.hdc, 18, 38 + 80 * (c - ScrollTop), 66, 76, _
            picFaces.hdc, bdFaceMin + CreatureX.Pic * 66, 0, SRCCOPY)
        ' Show select indicator
        If c = ScrollSelect Then
            rc = BitBlt(picTalk.hdc, 18, 38 + 80 * (c - ScrollTop), 66, 76, picFaces.hdc, bdFaceSelect + 66, 0, SRCAND)
            rc = BitBlt(picTalk.hdc, 18, 38 + 80 * (c - ScrollTop), 66, 76, picFaces.hdc, bdFaceSelect, 0, SRCPAINT)
        End If
    Next c
    ' Show Current Reply and Topics
    If CreatureTarget.CurrentConvo = 0 Then
        ShowText picTalk, 119, 42, 312, 306, bdFontNoxiousWhite, CreatureTarget.Name & " has nothing to say.", False, False
    Else
        ' List Reply or First/Second Talk
        PosY = 42 + 16 + ShowText(picTalk, 119, 42, 312, 306, bdFontNoxiousWhite, ReplyList(0), False, True)
        ReplyHeight(0) = PosY
        ' List Topics
        For c = 1 To ReplyTop
            If ReplySelect = c Then
                ReplyHeight(c) = ShowText(picTalk, 119, PosY, 312, 152, bdFontNoxiousGold, ReplyList(c), False, True)
            Else
                ReplyHeight(c) = ShowText(picTalk, 119, PosY, 312, 152, bdFontNoxiousGrey, ReplyList(c), False, True)
            End If
            PosY = PosY + ReplyHeight(c) + 4
        Next c
    End If
    ' Show Scrollbar
    If ScrollList.Count > 4 Then
        ScrollThumbY = ScrollBarShow(picTalk, 85, 37, 317, Least(ScrollTop, ScrollList.Count - 3), ScrollList.Count - 3, 0)
    End If
    ShowButton picTalk, 350, 363, "Done", False
    ' Refresh the screen
    picTalk.Refresh
    picTalk.ZOrder 0
    picTalk.Visible = True
End Sub

Private Sub TalkSetup()
    Dim CreatureX As Creature, OldFrozen As Integer
    MenuNow = bdMenuTalkWith
    Set ScrollList = New Collection
    For Each CreatureX In EncounterNow.Creatures
        If CreatureX.Conversations.Count > 0 And CreatureX.HPNow > 0 Then
            ScrollList.Add Item:=CreatureX
        End If
    Next CreatureX
    For Each CreatureX In Tome.Creatures
        If CreatureX.CurrentConvo > 0 And CreatureX.HPNow > 0 And CreatureX.Index <> CreatureWithTurn.Index Then
            ScrollList.Add Item:=CreatureX
        End If
    Next CreatureX
    If ScrollList.Count < 1 Then
        DialogDM "There's nobody to talk with here."
    Else
        ScrollTop = 1
        ScrollSelect = 1
        TalkReply 0
        Frozen = True
    End If
End Sub

Private Sub TomeDelete(TomeX As Tome)
    Dim FileName As String, c As Integer, CreatureX As Creature
    Dim TomeZ As Tome, CreatureZ As Creature
    On Error GoTo ErrorHandler
    DialogSetUp bdDlgNoReply
    DialogSetButton 1, "No"
    DialogSetButton 2, "Yes"
    DialogShow "DM", "Do you really wish to delete " & TomeX.Name & "?"
    picConvo.Visible = False
    ' If Yes then Remove the Tome Files
    If ConvoAction = 0 Then
        ' Read in the Tome (if you can find it)
        FileName = Dir(App.Path & "\World\" & TomeX.FileName)
        If FileName <> "" Then
            c = FreeFile
            Set TomeZ = New Tome
            Open App.Path & "\World\" & FileName For Binary As c
            TomeZ.ReadFromFile c
            Close #c
            ' Free up any characters in the Tome
            For Each CreatureX In TomeZ.Creatures
                If CreatureX.RequiredInTome = False And Dir(App.Path & "\Roster\" & CreatureX.Name & ".rsc") <> "" Then
                    c = FreeFile
                    Set CreatureZ = New Creature
                    Open App.Path & "\Roster\" & CreatureX.Name & ".rsc" For Binary As c
                    CreatureZ.ReadFromFile c
                    Close #c
                    CreatureZ.OnAdventure = False
                    c = FreeFile
                    Open App.Path & "\Roster\" & CreatureZ.Name & ".rsc" For Binary As c
                    CreatureZ.SaveToFile c
                    Close #c
                End If
            Next CreatureX
        End If
        ' Clean out folder of origin under Tomes
        FileName = Dir(TomeX.FullPath & "\" & Left(TomeX.FileName, Len(TomeX.FileName) - 4) & "*.*")
        Do Until FileName = ""
            Kill TomeX.FullPath & "\" & FileName
            FileName = Dir
        Loop
        ' Clean out World folder
        FileName = Dir(App.Path & "\World\" & Left(TomeX.FileName, Len(TomeX.FileName) - 5) & "*.*")
        Do Until FileName = ""
            Kill App.Path & "\World\" & FileName
            FileName = Dir
        Loop
        ' Remove it from the TomeList
        TomeList.Remove "T" & TomeX.Index
        TomeNewList TomeIndex
        ' RmDir TomeX.FullPath
    End If
ErrorHandler:
    Resume Next
End Sub

Private Sub TomeLoadParty(TomeX As Tome)
    ' When this routine finshes, Tome contains the "right" version
    Dim c As Integer, CreatureX As Creature, CreatureZ As Creature, FileName As String
    ' If Tome is InPlay, then load from \World
    If TomeX.IsInPlay = True Then
        c = FreeFile
        Open App.Path & "\World\" & TomeX.FileName For Binary As c
        Set Tome = New Tome
        Tome.ReadFromFile c
        Close #c
        ' If reset, then restore the Party
        If TomeX.IsReset = True Then
            For Each CreatureX In Tome.Creatures
                FileName = Dir(App.Path & "\Roster\" & CreatureX.Name & ".rsc")
                If FileName <> "" Then
                    ' Read the existing file
                    c = FreeFile
                    Open App.Path & "\Roster\" & CreatureX.Name & ".rsc" For Binary As c
                    Set CreatureZ = New Creature
                    CreatureZ.ReadFromFile c
                    Close #c
                    ' Set to not on adventure and save back
                    CreatureZ.OnAdventure = False
                    c = FreeFile
                    Open App.Path & "\Roster\" & CreatureX.Name & ".rsc" For Binary As c
                    CreatureZ.SaveToFile c
                    Close #c
                End If
            Next CreatureX
        End If
    End If
    ' If InPlay and Reset or Not InPlay, load the Tome from it's FullPath
    If (TomeX.IsInPlay And TomeX.IsReset = True) Or TomeX.IsInPlay = False Then
        c = FreeFile
        Open TomeX.FullPath & "\" & TomeX.FileName For Binary As c
        Set Tome = New Tome
        Tome.ReadFromFile c
        Close #c
        Tome.OnAdventure = False
    End If
    ' In anycase, make certain the FileName and FullPath are correct
    Tome.FileName = TomeX.FileName
    Tome.FullPath = TomeX.FullPath
End Sub

Private Function TomeInPlayCheck()
    Dim c As Integer, TomeX As Tome, CreatureX As Creature
    TomeInPlayCheck = False
    ' If InPlay then check for existing Party
    If TomeList(TomeIndex).IsInPlay = True Then
        ' Get the Tome in the World folder and check for OnAdventure
        c = FreeFile
        Open App.Path & "\World\" & TomeList(TomeIndex).FileName For Binary As c
        Set TomeX = New Tome
        TomeX.ReadFromFileHeader c
        Close #c
        If TomeX.OnAdventure = True Then
            TomeInPlayCheck = True
        End If
    End If
End Function

Private Sub TomeInfo(TomeX As Tome)
    DialogSetUp bdDlgNoReply
    DialogSetButton 1, "Done"
    DialogDM _
        "Folder Name: " & Mid(TomeX.FullPath, Len(App.Path & "\Tomes\") + 1) & Chr(13) & _
        "Tome File: " & TomeX.FileName & Chr(13) & _
        "Modified: " & Format(FileDateTime(TomeX.FullPath & "\" & TomeX.FileName), "dddd, mmm d yyyy hh:mm AMPM") & Chr(13) & _
        "File Size: " & FileLen(TomeX.FullPath & "\" & TomeX.FileName) & " Bytes"
    picConvo.Visible = False
End Sub

Private Sub TomeCopy(TomeX As Tome)
    Dim FileName As String, c As Integer
    ' If InPlay, read in the Tome
    ' If not InPlay or resetting the Tome, clean up and copy the Tome and Area files
    If TomeX.IsInPlay = False Or TomeX.IsReset = True Then
        ' Delete any copies already in the \world directory
        FileName = Dir(App.Path & "\world\" & Mid(TomeX.FileName, 1, Len(TomeX.FileName) - 4) & "*.*")
        If FileName <> "" Then
            Kill App.Path & "\world\" & Mid(TomeX.FileName, 1, Len(TomeX.FileName) - 4) & "*.*"
        End If
        ' Save the Tome to the \world directory
        c = FreeFile
        Open App.Path & "\world\" & TomeX.FileName For Binary As c
        TomeX.OnAdventure = False
        TomeX.SaveToFile c
        Close #c
        ' Copy Area files to \world directory
        FileName = Dir(TomeX.FullPath & "\*.rsa")
        Do Until FileName = ""
            FileCopy TomeX.FullPath & "\" & FileName, App.Path & "\world\" & FileName
            FileName = Dir
        Loop
    End If
End Sub

Private Sub TomeStartClearGlobals()
    GlobalAttackRoll = 0
    GlobalArmorRoll = 0
    GlobalHitLocation = ""
    GlobalDamageRoll = 0
    GlobalDieTypeRoll = 0
    GlobalDieCountRoll = 0
    GlobalOffer = 0
    GlobalSkillLevel = 0
    GlobalDamageStyle = 0
    GlobalPickLockChance = 0
    GlobalRemoveTrapChance = 0
    GlobalIntegerA = 0
    GlobalIntegerB = 0
    GlobalIntegerC = 0
    GlobalTextA = ""
    GlobalTextB = ""
    GlobalTextC = ""
    GlobalDayName = ""
    GlobalMoonName = ""
    GlobalYearName = ""
    GlobalTurnName = ""
    GlobalTicks = 0
End Sub

Public Sub TomeStart(TomeX As Tome)
    ' This presumes that TomeX is already in the /world directory
    Dim c As Integer, AreaX As Area, MapX As Map, CreatureX As Creature, FileName As String
    Dim NoFail As Integer, Found As Integer
    Frozen = True
    ' Create Tome Object
    Set Tome = TomeX
    Set CreatureWithTurn = New Creature
    ' Check the obvious errors
    If TomeX.Creatures.Count < 1 Then
        DialogDM "Nobody is on this adventure."
        GameEnd False
        Exit Sub
    End If
    If TomeX.Areas.Count < 1 Then
        DialogDM "There are no Maps in this Tome."
        GameEnd False
        Exit Sub
    End If
    If TomeX.AreaIndex < 1 Or TomeX.MapIndex < 1 Then
        DialogDM "There is no connecting EntryPoint in this Tome."
        GameEnd False
        Exit Sub
    End If
    ' Check for live Party
    Found = False
    For Each CreatureX In TomeX.Creatures
        If CreatureX.HPNow > 0 Then
            Found = True
            Exit For
        End If
    Next CreatureX
    If Not Found Then
        DialogDM "Everybody on this adventure is dead."
        GameEnd False
        Exit Sub
    End If
    ' Save all the Creatures in this Tome (that are not locked NPCs)
    For Each CreatureX In TomeX.Creatures
        If CreatureX.RequiredInTome = False And CreatureX.OnAdventure = False Then
            CreatureX.OnAdventure = True
            FileName = Dir(App.Path & "\roster\" & CreatureX.Name & ".rsc")
            If FileName <> "" Then
                FileName = App.Path & "\roster\" & FileName
                Kill FileName
            Else
                FileName = App.Path & "\roster\" & CreatureX.Name & ".rsc"
            End If
            c = FreeFile
            Open FileName For Binary As c
            CreatureX.SaveToFile c
            Close #c
        End If
    Next CreatureX
    ' Display Party
    LoadPartyPics
    MenuDrawParty
    ' Set CreatureWithTurn to first party member
    SetTurn 0
    ' Clear Global Variables
    TomeStartClearGlobals
    ' Draw Borders (turn off drawing runes for a moment)
    Map.IsNoRunes = True
    BorderDrawAll True
    ' Load Current Plot
    If TomeX.OnAdventure = True Then
        TomeStartArea TomeX.AreaIndex, TomeX.MapIndex, 0, TomeX.MapX, TomeX.MapY
    Else
        TomeStartArea TomeX.AreaIndex, TomeX.MapIndex, TomeX.EntryIndex, TomeX.MapX, TomeX.MapY
    End If
    ' Fire Post-EnterTome Triggers
    If TomeX.OnAdventure = False Then
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(Tome, bdPostEnterTome)
        If NoFail = False Then
            GameEnd False
            Exit Sub
        End If
        ' Save Tome to /Words folder
        c = FreeFile
        Open App.Path & "\World\" & TomeX.FileName For Binary As c
        TomeX.OnAdventure = True
        TomeX.SaveToFile c
        Close #c
    End If
    ' Run a TurnCycle
    TurnCycle
    ' Stop Party moving and Play Map Music
    tmrMoveParty.Enabled = False
    PlayMusicAdventure
    Frozen = False
    picMap.SetFocus
End Sub

Public Sub TomeStartArea(AreaIndex As Integer, MapIndex As Integer, EntryIndex As Integer, AtX As Integer, AtY As Integer, Optional MapName As String)
    Dim c As Integer, i As Integer, Found As Integer, CreatureX As Creature
    Dim FileName As String, NoFail As Integer
    Dim AreaX As Area, MapX As Map, EntryX As EntryPoint
    ' If going to AreaIndex = 0 then Exit to Menu
    If AreaIndex = 0 Then
        ' Fire Pre-ExitTome Triggers
        Set ItemNow = CreatureWithTurn.ItemInHand
        NoFail = FireTriggers(EncounterNow, bdPreExitTome) And FireTriggers(Tome, bdPreExitTome)
        If NoFail Then
            ' Save out the Party
            For Each CreatureX In Tome.Creatures
                If CreatureX.RequiredInTome = False Then
                    CreatureX.OnAdventure = False
                    c = FreeFile
                    Open App.Path & "\roster\" & CreatureX.Name & ".rsc" For Binary As c
                    CreatureX.SaveToFile c
                    Close #c
                End If
            Next CreatureX
            ' Clear out the Tome
            For Each CreatureX In Tome.Creatures
                If CreatureX.RequiredInTome = False Then
                    Tome.RemoveCreature "X" & CreatureX.Index
                End If
            Next CreatureX
            ' Save Tome to Worlds folder
            c = FreeFile
            Open App.Path & "\World\" & Tome.FileName For Binary As c
            Tome.OnAdventure = False
            Tome.SaveToFile c
            Close #c
            ' Back to the Main Menu
            GameEnd False
        End If
        Exit Sub
    End If
    ' Find Plot to load
    Found = False
    For Each AreaX In Tome.Areas
        If AreaX.Index = AreaIndex Then
            FileName = AreaX.FileName
            Found = True
            Exit For
        End If
    Next AreaX
    If Not Found Then
        DialogDM "Could not locate Area #" & AreaIndex & " for this Tome."
        GameEnd False
        Exit Sub
    End If
    ' If new Area, then save current and load new
    Screen.MousePointer = 11
    If AreaX.Index <> Area.Index Then
        If Area.Index <> 0 Then
            TomeSaveArea
            Screen.MousePointer = 11
        End If
        c = FreeFile
        Open App.Path & "\world\" & FileName For Binary As c
        Set Area = New Area
        Area.Plot.ReadFromFile c
        Area.Index = AreaIndex
        Area.FileName = FileName
        Close #c
    End If
    ' Check if missing Maps
    If Area.Plot.Maps.Count < 1 Then
        DialogDM "There are no Maps in the starting Area."
        GameEnd False
        Exit Sub
    End If
    ' Set current Map (will autodraw when window sizes)
    Found = False
    For Each MapX In Area.Plot.Maps
        If MapX.Index = MapIndex Or MapX.Name = MapName Then
            Set Map = MapX
            Found = True
            Exit For
        End If
    Next MapX
    If Not Found Then
        If Not IsMissing(MapName) Then
            DialogDM "Could not locate Map '" & MapName & "' for Area."
        Else
            DialogDM "Could not locate Map #" & MapIndex & " for Area."
        End If
        MapCenter Tome.MapX, Tome.MapY
        DrawMapAll
        Screen.MousePointer = 0
        Exit Sub
    End If
    ' ReGen Map if set
    If Map.GenerateUponEntry = True Then
        modDungeonMaker.MakeMap Map, True
        Map.GenerateUponEntry = False
    End If
    ' Locate EntryPoint and set (if first time in)
    Found = False
    For Each EntryX In MapX.EntryPoints
        If EntryX.Index = EntryIndex Then
            Tome.MapX = EntryX.MapX
            Tome.MapY = EntryX.MapY
            Found = True
            Exit For
        End If
    Next EntryX
    If Found = False Then
        Tome.MapX = AtX: Tome.MapY = AtY
    End If
    Tome.MoveToX = Tome.MapX
    Tome.MoveToY = Tome.MapY
    Tome.AreaIndex = AreaIndex
    Tome.MapIndex = MapIndex
    Tome.EntryIndex = EntryIndex
    ' Set all CreatureWithTurns in Party to Map's starting point
    c = -1
    For Each CreatureX In Tome.Creatures
        c = LoopNumber(0, 4, c, 1)
        CreatureX.TileSpot = c
        CreatureX.MapX = Tome.MapX
        CreatureX.MapY = Tome.MapY
    Next CreatureX
    ' Draw Map
    MapCenter Tome.MapX, Tome.MapY
    DrawMapAll
    MoveParty
    BorderDrawAll True
    ' Set up current Encounter
    If Map.EncPointer(Tome.MapX, Tome.MapY) > 0 Then
        Set EncounterNow = Map.Encounters("E" & Map.EncPointer(Tome.MapX, Tome.MapY))
    Else
        Set EncounterNow = New Encounter
    End If
    Screen.MousePointer = 0
    ' Enter Encounter
    If EncounterNow.IsActive = True Then
        EncounterEnter
    End If
    frmMain.Refresh
End Sub

Public Sub LoadTileSetMicro()
    ' Load and sets Tiles for Map
    Dim FileName As String
    Dim Height As Integer, Width As Integer, OldWidth As Integer
    Dim hMemTiles As Long
    Dim bmTiles As BITMAPINFO
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, rc As Long, TransparentRGB As Long
    Screen.MousePointer = 11    ' Hourglass
    ' Load TileSet bitmap
    FileName = Dir(Tome.FullPath & "\" & Map.PictureFile)
    If FileName = "" Then
        FileName = App.Path & "\data\graphics\tiles\" & Map.PictureFile
    Else
        FileName = Tome.FullPath & "\" & Map.PictureFile
    End If
    ReadBitmapFile FileName, bmTiles, hMemTiles, TransparentRGB
    ' Make a copy of the current palette for the picture
    bmBlack = bmTiles
    ' Build palettes: first, change from blue to black
    ChangeColor bmBlack, TransparentRGB, 0, 0, 0
    ' Convert to Mask (pure Blue is the mask color)
    MakeMask bmTiles, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemTiles)
    Width = bmTiles.bmiHeader.biWidth
    Height = bmTiles.bmiHeader.biHeight
    picTSmall.Width = Width * 2 * bdMicroSize
    picTSmall.Height = Height * 2 * bdMicroSize
    rc = SetStretchBltMode(picTSmall.hdc, 3)
    ' Upper left quad: normal picture
    rc = StretchDIBits(picTSmall.hdc, 0, 0, Width * bdMicroSize, Height * bdMicroSize, _
        0, 0, Width, Height, ByVal lpMem, bmTiles, DIB_RGB_COLORS, SRCCOPY)
    ' Upper right quad: flip normal picture
    rc = StretchBlt(picTSmall.hdc, Width * bdMicroSize, 0, Width * bdMicroSize, Height * bdMicroSize, _
        picTSmall.hdc, Width * bdMicroSize - 1, 0, -Width * bdMicroSize, Height * bdMicroSize, SRCCOPY)
    ' Lower left quad: mask
    rc = StretchDIBits(picTSmall.hdc, 0, Height * bdMicroSize, Width * bdMicroSize, Height * bdMicroSize, _
        0, 0, Width, Height, ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    ' Lower right quadrant: flip mask
    rc = StretchBlt(picTSmall.hdc, Width * bdMicroSize, Height * bdMicroSize, Width * bdMicroSize, Height * bdMicroSize, _
        picTSmall.hdc, Width * bdMicroSize - 1, Height * bdMicroSize, -Width * bdMicroSize, Height * bdMicroSize, SRCCOPY)
    ' Set Current TileSet Name and release memory
    rc = GlobalUnlock(hMemTiles)
    rc = GlobalFree(hMemTiles)
    picTSmall.Refresh
    ' Load DarkTile bitmap
    ReadBitmapFile App.Path & "\data\stock\darkmicro.bmp", bmTiles, hMemTiles, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemTiles)
    Width = bmTiles.bmiHeader.biWidth
    Height = bmTiles.bmiHeader.biHeight
    picBlackHeightSmall = (Height * bdMicroSize) / 2
    picBlack.Width = bdBlackWidth + Width * bdMicroSize
    ' Writes out normal tiles (black border) to upper left.
    rc = SetStretchBltMode(picBlack.hdc, 3)
    rc = StretchDIBits(picBlack.hdc, bdBlackWidth, 0, Width * bdMicroSize, Height * bdMicroSize, _
        0, 0, Width, Height, ByVal lpMem, bmTiles, DIB_RGB_COLORS, SRCCOPY)
    ' Release memory
    rc = GlobalUnlock(hMemTiles)
    rc = GlobalFree(hMemTiles)
    picBlack.Refresh
    Screen.MousePointer = 0    ' Default
End Sub

Public Sub LoadTileSet(AsDark As Integer, SupressMsg As Integer)
    ' Load and sets Tiles for Map
    Dim FileName As String
    Dim Height As Integer, Width As Integer
    Dim hMemTiles As Long
    Dim bmTiles As BITMAPINFO
    Dim bmBlack As BITMAPINFO, bmDark As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, rc As Long, TransparentRGB As Long
    Screen.MousePointer = 11    ' Hourglass
    If Not SupressMsg Then
        MessageShow "Loading Map..", 0
    End If
    ' Load TileSet bitmap
    FileName = Dir(Tome.FullPath & "\" & Map.PictureFile)
    If FileName = "" Then
        FileName = App.Path & "\data\graphics\tiles\" & Map.PictureFile
    Else
        FileName = Tome.FullPath & "\" & Map.PictureFile
    End If
    ReadBitmapFile FileName, bmTiles, hMemTiles, TransparentRGB
    ' Make a copy of the current palette for the picture
    If Not SupressMsg Then
        MessageShow "Loading Map....", 0
    End If
    bmBlack = bmTiles
    ' Build palettes: first, change from blue to black
    ChangeColor bmBlack, TransparentRGB, 0, 0, 0
    ' Convert to Mask (pure Blue is the mask color)
    MakeMask bmTiles, bmMask, TransparentRGB
    ' Darken a bit
    If Map.IsOutside = True Then
        MakeDark bmBlack, bmDark, AsDark
    Else
        MakeDark bmBlack, bmDark, 0
    End If
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMemTiles)
    Width = bmTiles.bmiHeader.biWidth
    Height = bmTiles.bmiHeader.biHeight
    picTPic.Cls
    picTPic.Width = Width * 2
    picTPic.Height = Height * 2
    If Not SupressMsg Then
        MessageShow "Loading Map.....", 0
    End If
    ' Upper left quad: normal picture
    rc = SetStretchBltMode(picTPic.hdc, 3)
    rc = StretchDIBits(picTPic.hdc, 0, 0, Width, Height, _
        0, 0, Width, Height, _
        ByVal lpMem, bmDark, DIB_RGB_COLORS, SRCCOPY)
    If Not SupressMsg Then
        MessageShow "Loading Map......", 0
    End If
    ' Upper right quad: flip normal picture
    rc = StretchBlt(picTPic.hdc, Width, 0, Width, Height, _
        picTPic.hdc, Width - 1, 0, -Width, Height, SRCCOPY)
    ' Lower left quad: mask
    rc = StretchDIBits(picTPic.hdc, 0, Height, Width, Height, _
        0, 0, Width, Height, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    If Not SupressMsg Then
        MessageShow "Loading Map........", 0
    End If
    ' Lower right quadrant: flip mask
    rc = StretchBlt(picTPic.hdc, Width, Height, Width, Height, _
        picTPic.hdc, Width - 1, Height, -Width, Height, SRCCOPY)
    picTPic.Refresh
    ' Release memory
    If Not SupressMsg Then
        MessageShow "Loading Map..........", 0
    End If
    ' Set Current TileSet Name
    TileSetLoaded = Map.PictureFile
    rc = GlobalUnlock(hMemTiles)
    rc = GlobalFree(hMemTiles)
    If Not SupressMsg Then
        MessageClear
    End If
    Screen.MousePointer = 0    ' Default
End Sub

Private Sub PlotTile(TileToPlot As Integer, x As Integer, y As Integer, _
    XWidth As Integer, YWidth As Integer, XSrcOff As Integer, YSrcOff As Integer, _
    XFlip As Integer)
    Dim rc As Long
    Dim MaxHeight As Integer, MaxWidth As Integer
    Dim TileX As Integer, TileY As Integer
    ' Draw tile
    If TileToPlot < 0 Then
        Select Case TileToPlot
            Case bdTileBlack ' Pure Black
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, picBlack.hdc, _
                    XSrcOff, 72 + YSrcOff, SRCAND)
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, picBlack.hdc, _
                    XSrcOff, YSrcOff, SRCPAINT)
            Case bdTileGrey ' Light Dim
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, picBlack.hdc, _
                    96 + XSrcOff, YSrcOff, SRCAND)
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, picBlack.hdc, _
                    XSrcOff, YSrcOff, SRCPAINT)
            Case bdTileDark ' Dark Dim
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, picBlack.hdc, _
                    96 + XSrcOff, YSrcOff, SRCAND)
                rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, picBlack.hdc, _
                    XSrcOff, YSrcOff, SRCPAINT)
        End Select
    Else
        ' Set height, width and location of tile in bmp
        MaxHeight = (picTPic.Height / 144)
        MaxWidth = (picTPic.Width / 192)
        TileX = 96 * Int(TileToPlot / MaxHeight)
        TileY = 72 * (TileToPlot Mod MaxHeight)
        If XFlip = True Then
            TileX = picTPic.Width - 96 * (TileX / 96) - 96
        End If
        rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, _
            picTPic.hdc, TileX + XSrcOff, TileY + YSrcOff + (picTPic.Height / 2), SRCAND)
        rc = BitBlt(picMap.hdc, x, y, XWidth, YWidth, _
            picTPic.hdc, TileX + XSrcOff, TileY + YSrcOff, SRCPAINT)
    End If
End Sub

Private Sub CombatFlee()
    ' Check for chance to flee
    If picGrid.Visible = True Then
        CreatureWithTurn.Afraid = True
        CombatMove bdMoveFlee, bdMoveFlee
        MovePartySet 0, 0, Tome.FleeToX, Tome.FleeToY
        CreatureWithTurn.ActionPoints = 0
        CombatNextTurn
    ElseIf Int(Rnd * 100) < EncounterNow.ChanceToFlee Then
        MovePartySet 0, 0, Tome.FleeToX, Tome.FleeToY
    Else
        DialogDM "You try to flee, but fail."
    End If
End Sub

Private Sub MoveParty()
    Dim mx As Integer, my As Integer, x As Integer, y As Integer
    Dim cx As Integer, cy As Integer, Found As Integer
    Dim c As Integer, i As Integer, k As Integer, Friendly As Integer, NoFail As Integer
    Dim MinX As Integer, MinY As Integer, MaxX As Integer, MaxY As Integer
    Dim rc As Integer, cdir As Integer
    Dim CreatureX As Creature, TileX As Tile, NewEncounter As Integer, EntryPointX As EntryPoint
    ' Find minimum and maximum coordinates of Party
    MinX = 32700: MinY = 32700
    ' If Party standing in destination, then wipe destination. Disable movement.
    If Tome.MapX = Tome.MoveToX And Tome.MapY = Tome.MoveToY Then
        Tome.MoveToX = 0: Tome.MoveToY = 0
        tmrMoveParty.Enabled = False
    End If
    ' Move Tome
    NewEncounter = False
    If tmrMoveParty.Enabled = True Then
        ' Party takes a step
        If GlobalFastMove > 0 Then
            Tome.NextMaxStep mx, my
        Else
            Tome.NextStep mx, my
        End If
        ' If moving to a new encounter, then save laststep information to FleeTo
        If Map.EncPointer(mx, my) <> EncounterNow.Index Then
            ' Check to see if the new Encounter is truly Active
            If Map.EncPointer(mx, my) > 0 Then
                If Map.Encounters("E" & Map.EncPointer(mx, my)).IsActive = True Then
                    NewEncounter = True
                End If
            Else
                NewEncounter = True
            End If
            Tome.FleeToX = Tome.MapX: Tome.FleeToY = Tome.MapY
        End If
        Tome.MapX = mx: Tome.MapY = my
        ' Add one to steps. If exceed 9, then take a turn
        If GlobalFastMove > 0 Then
            TotalStepsTaken = TotalStepsTaken + Map.MovementCost(mx, my) * 3
        Else
            TotalStepsTaken = TotalStepsTaken + Map.MovementCost(mx, my)
        End If
        If TotalStepsTaken > 9 Then
            Do Until TotalStepsTaken < 10
                TurnCycle
                TotalStepsTaken = TotalStepsTaken - 10
            Loop
        End If
        If NewEncounter = False Then
            Set ItemNow = CreatureWithTurn.ItemInHand
            NoFail = FireTriggers(EncounterNow, bdPostStepEncounter)
        End If
    End If
    mx = Tome.MapX: my = Tome.MapY
    ' Reset back to a human controlled player instead of an NPC
    Found = False
    If CreatureWithTurn.DMControlled = True Then
        For c = 1 To Tome.Creatures.Count
            If Tome.Creatures(c).DMControlled = False Then
                Found = True
                Exit For
            End If
        Next c
    End If
    If Found = True Then
        If c < PartyLeft Or c > PartyLeft + 4 Then
            PartyLeft = c - 1
            MenuDrawParty
        End If
        SetTurn c - 1
    End If
    ' Line of Site fill to show any hidden tiles
    Map.Hidden(mx, my) = False
    For k = 0 To 3
        For c = 0 To 5: cx = mx: cy = my: For i = 0 To 5
            cdir = LosDir(c, i)
            Select Case k
                Case 0  ' Normal
                Case 1  ' Flip X
                    If LosDir(c, i) = 1 Then
                        cdir = 2
                    End If
                Case 2  ' Flip Y
                    If LosDir(c, i) = 0 Then
                        cdir = 3
                    End If
                Case 3  ' Flip X and Y
                    If LosDir(c, i) = 1 Then
                        cdir = 2
                    End If
                    If LosDir(c, i) = 0 Then
                        cdir = 3
                    End If
            End Select
            If Map.See(cx, cy, cdir) = False Then
                Select Case cdir
                    Case 0  ' Up
                        cy = Greatest(cy - 1, 0)
                    Case 1  ' Right
                        cx = Least(cx + 1, Map.Width)
                    Case 2  ' Left
                        cx = Greatest(cx - 1, 0)
                    Case 3  ' Down
                        cy = Least(cy + 1, Map.Height)
                End Select
                If Map.Hidden(cx, cy) = True Then
                    Map.Hidden(cx, cy) = False
                    MinX = Least(((cy - Map.Top) + (cx - Map.Left)) * 48, MinX)
                    MinY = Least(((cy - Map.Top) - (cx - Map.Left)) * 24 - 24, MinY)
                    MaxX = Greatest(((cy - Map.Top) + (cx - Map.Left)) * 48 + 96, MaxX)
                    MaxY = Greatest(((cy - Map.Top) - (cx - Map.Left)) * 24 + 48, MaxY)
                End If
            Else
                Exit For
            End If
        Next i: Next c
    Next k
    ' Determine bounding rectangle for party
    For Each CreatureX In Tome.Creatures
        ' Anchor at corners of picture
        x = (CreatureX.MapY + CreatureX.MapX - Map.Top - Map.Left) * 48 + CreatureX.TileSpotX
        y = (CreatureX.MapY - CreatureX.MapX - Map.Top + Map.Left) * 24 + CreatureX.TileSpotY - 24
        MinX = Least(x, MinX)
        MinY = Least(y - picCMap(CreatureX.Pic).Height / 2, MinY)
        MaxX = Greatest(x + picCMap(CreatureX.Pic).Width / 2, MaxX)
        MaxY = Greatest(y, MaxY)
    Next CreatureX
    DrawMapRegion MinY - 72, MinX - 48, MaxY + 96, MaxX + 144
'    DrawMapRegion MinY - 24, MinX - 24, MaxY + 48, MaxX + 96
    ' If NewEncounter found, then deal with it
    If NewEncounter = True Then
        If Map.EncPointer(mx, my) < 1 Then
            Set EncounterNow = New Encounter
        Else
            Set EncounterNow = Map.Encounters("E" & Map.EncPointer(mx, my))
            EncounterEnter
        End If
    End If
    If Tome.MoveToX = Tome.MapX And Tome.MoveToY = Tome.MapY Then
        ' If have arrived, then stop the party
        tmrMoveParty.Enabled = False
        MovePartyExit
    End If
    If picJournal.Visible = True And JournalMode = 2 And tmrMoveParty.Enabled = False Then
        JournalShowMap
    End If
End Sub

Private Sub MovePartyExit()
    Dim mx As Integer, my As Integer
    Dim cx As Integer, cy As Integer, Found As Integer
    Dim c As Integer, i As Integer, k As Integer
    Dim cdir As Integer, EntryPointX As EntryPoint
    ' Determine if stopped on an EntryPoint
    For Each EntryPointX In Map.EntryPoints
        If Tome.MapX = EntryPointX.MapX And Tome.MapY = EntryPointX.MapY Then
            tmrMoveParty.Enabled = False
            ' Ask Yes/No question to leave through exit
            ConvoAction = 0
            DialogSetUp bdDlgNoReply
            DialogSetButton 1, "No"
            DialogSetButton 2, "Yes"
            If Len(EntryPointX.Description) > 0 Then
                DialogShow "DM", EntryPointX.Description
            ElseIf EntryPointX.AreaIndex = 0 Then
                DialogShow "DM", "Do you want to exit this Tome and return to the Main Menu?"
            Else
                DialogShow "DM", "Do you want to exit to the next area?"
            End If
            If ConvoAction = 0 Then
                ' If leaving to the MainMenu
                If EntryPointX.AreaIndex = 0 Then
                    TomeStartArea 0, 0, 0, 0, 0
                Else
                    TomeStartArea EntryPointX.AreaIndex, EntryPointX.MapIndex, EntryPointX.EntryIndex, EntryPointX.MapX, EntryPointX.MapY
                    mx = Tome.MapX: my = Tome.MapY
                    Tome.MoveToX = mx: Tome.MoveToY = my
                    MapCenter mx, my
                    Map.Hidden(mx, my) = False
                    For k = 0 To 3
                        For c = 0 To 5: cx = mx: cy = my: For i = 0 To 5
                            cdir = LosDir(c, i)
                            Select Case k
                                Case 0  ' Normal
                                Case 1  ' Flip X
                                    If LosDir(c, i) = 1 Then
                                        cdir = 2
                                    End If
                                Case 2  ' Flip Y
                                    If LosDir(c, i) = 0 Then
                                        cdir = 3
                                    End If
                                Case 3  ' Flip X and Y
                                    If LosDir(c, i) = 1 Then
                                        cdir = 2
                                    End If
                                    If LosDir(c, i) = 0 Then
                                        cdir = 3
                                    End If
                            End Select
                            If Map.See(cx, cy, cdir) = False Then
                                Select Case cdir
                                    Case 0  ' Up
                                        cy = Greatest(cy - 1, 0)
                                    Case 1  ' Right
                                        cx = Least(cx + 1, Map.Width)
                                    Case 2  ' Left
                                        cx = Greatest(cx - 1, 0)
                                    Case 3  ' Down
                                        cy = Least(cy + 1, Map.Height)
                                End Select
                                If Map.Hidden(cx, cy) = True Then
                                    Map.Hidden(cx, cy) = False
                                End If
                            Else
                                Exit For
                            End If
                        Next i: Next c
                    Next k
                    ' Cycle a turn to check map lighting
                    TurnCycleTime
                End If
            End If
            DialogHide
            Exit For
        End If
    Next EntryPointX
End Sub

Public Sub EncounterEnter()
    Dim CreatureX As Creature, ItemX As Item
    Dim CreatureCount As Integer, Friendly As Integer, Agressive As Integer, NoFail As Integer
    ' Fire Pre-Enter Triggers
    NoFail = FireTriggers(EncounterNow, bdPreEnterEncounter)
    ' If ReGen set, do it now.
    If EncounterNow.GenerateUponEntry = True Then
        MakeEncounter Map, EncounterNow
    End If
    ' Load up Creature pictures if missing
    For Each CreatureX In EncounterNow.Creatures
        If CreatureX.Pic = 0 Then
            LoadCreaturePic CreatureX
        End If
    Next CreatureX
    ' Load up Item pictures if missing
    For Each ItemX In EncounterNow.Items
        If ItemX.Pic = 0 Then
            LoadItemPic ItemX
        End If
    Next ItemX
    ' Fire Post-Enter Triggers
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(EncounterNow, bdPostStepEncounter)
    ' If nobody is in here, then just display intro stuff
    If EncounterNow.Creatures.Count = 0 Then
        If EncounterNow.HaveEntered = False Then
            If Len(EncounterNow.FirstEntry) > 0 Then
                DialogDM EncounterNow.FirstEntry
            End If
        ElseIf Len(BreakText(EncounterNow.SecondEntry, 1)) > 0 Then
            DialogDM BreakText(EncounterNow.SecondEntry, 1)
        End If
    Else
        ' Look and see if unfriendlies and agressives in the Encounter
        Friendly = True: CreatureCount = 0: Agressive = False
        For Each CreatureX In EncounterNow.Creatures
            If CreatureX.AllowedTurn = True Then
                CreatureCount = CreatureCount + 1
                If CreatureX.Friendly = False Then
                    Friendly = False
                End If
                If CreatureX.Agressive = True Then
                    Agressive = True
                End If
            End If
        Next CreatureX
        ' Set up dialog buttons for Encounter
        If CreatureCount > 0 Then
            If Friendly = True Then
                ' If friendly then you might be able to talk with them
                If EncounterNow.CanTalk = True Then
                    DialogSetUp bdDlgNoReply
                    DialogSetButton 1, "Talk"
                    DialogSetButton 2, "Ignore"
                Else
                    DialogSetUp bdDlgNoReply
                    DialogSetButton 1, "Done"
                End If
            ElseIf Agressive = True Then
                If EncounterNow.CanTalk = True Then
                    DialogSetUp bdDlgNoReply
                    DialogSetButton 1, "Talk"
                    DialogSetButton 2, "Fight"
                Else
                    DialogSetUp bdDlgNoReply
                    DialogSetButton 1, "Fight"
                End If
            Else
                If EncounterNow.CanFlee = True And EncounterNow.CanTalk = True Then
                    DialogSetUp bdDlgNoReply
                    DialogSetButton 4, "Ignore"
                    DialogSetButton 3, "Fight"
                    DialogSetButton 2, "Flee"
                    DialogSetButton 1, "Talk"
                ElseIf EncounterNow.CanTalk = True Then
                    DialogSetUp bdDlgNoReply
                    DialogSetButton 3, "Ignore"
                    DialogSetButton 2, "Fight"
                    DialogSetButton 1, "Talk"
                Else
                    DialogSetUp bdDlgNoReply
                    DialogSetButton 3, "Ignore"
                    DialogSetButton 2, "Fight"
                    DialogSetButton 1, "Flee"
                End If
            End If
        Else
            DialogSetUp bdDlgNoReply
        End If
        ' Now display it
        If Len(EncounterNow.FirstEntry) > 0 And EncounterNow.HaveEntered = False Then
            DialogShow EncounterNow.Creatures(1), EncounterNow.FirstEntry
            DialogHide
            MenuNow = bdMenuEncounter
            DoAction ConvoAction
        ElseIf Len(BreakText(EncounterNow.SecondEntry, 1)) > 0 And EncounterNow.HaveEntered = True Then
            DialogShow EncounterNow.Creatures(1), BreakText(EncounterNow.SecondEntry, 1)
            DialogHide
            MenuNow = bdMenuEncounter
            DoAction ConvoAction
        ElseIf (EncounterNow.HaveEntered = False Or Agressive = True) And CreatureCount > 0 Then
            If EncounterNow.Creatures.Count = 1 Then
                DialogShow EncounterNow.Creatures(1), "A single " & EncounterNow.Creatures(1).Name & " is here."
            Else
                DialogShow EncounterNow.Creatures(1), "There are " & EncounterNow.Creatures.Count & " " & EncounterNow.Creatures(1).Name & "s here."
            End If
            DialogHide
            MenuNow = bdMenuEncounter
            DoAction ConvoAction
        End If
    End If
    EncounterNow.HaveEntered = True
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(EncounterNow, bdPostEnterEncounter)
    If Not NoFail Then
        Tome.MoveToX = Tome.MapX: Tome.MoveToY = Tome.MapY
        tmrMoveParty.Enabled = False
    End If
End Sub

Private Sub EncounterIgnore()
    Dim NoFail As Integer
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(EncounterNow, bdOnIgnore)
End Sub

Private Function CombatFindPath(CreatureX As Creature, ByVal ToCol As Integer, ByVal ToRow As Integer) As Integer
    ReDim pxlist(500) As Integer
    ReDim pylist(500) As Integer
    ReDim llist(500) As Integer
    ReDim lMap(bdCombatWidth + 1, bdCombatHeight + 1) As Integer
    
    Dim x As Integer, y As Integer, c As Integer, i As Integer
    Dim NumPoints As Integer, shortest As Integer, PathFound As Integer
    Dim dx As Integer, dy As Integer, StickySpot As Integer
    Dim Dir As Integer, TotalTiles As Integer
    Dim sx As Integer, sy As Integer, mx As Integer, my As Integer, mv As Integer
    Dim ex As Integer, ey As Integer, nx As Integer, ny As Integer, tx As Integer
    Dim CloseX As Integer, CloseY As Integer, CloseRange As Integer
    Dim oldmv As Integer, Failed As Integer
    ' If don't need to move anywhere, then pop out of this
    If CreatureX.Row = ToRow And CreatureX.Col = ToCol Then
        CombatStepTop = -1
        CombatFindPath = True
        Exit Function
    End If
    ' Load starting point in my list
    pxlist(0) = CreatureX.Col: pylist(0) = CreatureX.Row
    sx = CreatureX.Col: sy = CreatureX.Row
    NumPoints = 1
    ' Compute distance from starting point to ending point
    dx = sx - ToCol: dy = sy - ToRow
    llist(0) = (dx * dx) + (dy * dy)
    ' Initialize our move cost where we are starting
    mv = 1
    ' Set all coordinates in our traveled map to large value (we're not moving there)
    For x = 0 To bdCombatWidth: For y = 0 To bdCombatHeight
        lMap(x, y) = 32700
    Next y: Next x
    ' But plop a zero where we're starting from (we are moving there)
    lMap(sx, sy) = 0
    TotalTiles = 0
    CloseRange = 32700
    CombatStepTop = -1
    Do
        TotalTiles = TotalTiles + 1
        ' We only try 50 times to find a path (arbitrary number)
        If TotalTiles > 50 Then
            PathFound = 0
            Exit Do
        End If
        ' Find the coordinate that has the shortest distance
        shortest = 0
        For c = 0 To NumPoints - 1
            If llist(c) < llist(shortest) Then
                shortest = c
            End If
        Next c
        ' That's where we start from
        sx = pxlist(shortest)
        sy = pylist(shortest)
        ' The shortest is swaped with the top of the stack
        pxlist(shortest) = pxlist(NumPoints - 1)
        pylist(shortest) = pylist(NumPoints - 1)
        llist(shortest) = llist(NumPoints - 1)
        ' And we reduce the stack size by one
        NumPoints = NumPoints - 1
        ' Move values will range from 0 (where we start) plus one for every square away
        oldmv = lMap(sx, sy)
        ' For every direction, see if can move that way
        For Dir = 0 To 5
            ' Set a funky x direction based on the offset of the grid
            If Dir > 3 Then
                tx = DirX(Dir) + 2 * (sy Mod 2)
            Else
                tx = DirX(Dir)
            End If
            ' See if blocked by any Creature
            Failed = False: StickySpot = 0
            For i = 0 To CombatTurn
                If i <> TurnNow And Turns(i).Ref.HPNow > 0 Then
                    ' If Creature is standing in the block
                    If Turns(i).Ref.Col = sx + tx And Turns(i).Ref.Row = sy + DirY(Dir) Then
                        Failed = True
                    End If
                End If
            Next i
            ' See if blocked by a CombatGrid space
            If EncounterNow.CombatGrid(sx + tx, sy + DirY(Dir)) = 1 Then
                Failed = True
            End If
            ' If not then add that space to the que
            If Not Failed And IsBetween(sx + tx, 0, bdCombatWidth) And IsBetween(sy + DirY(Dir), 0, bdCombatHeight) Then
                ' If can, look at the movement cost compare to where we are
                mx = sx + tx: my = sy + DirY(Dir)
                If lMap(sx, sy) < lMap(mx, my) Then
                    ' If where we are is less than where we're moving...
                    ' (which means we haven't tried there yet)
                    ' Compute the distance from our destination point
                    dx = mx - ToCol
                    dy = my - ToRow
                    ' Add a cost of one to the tile we were just in
                    lMap(mx, my) = oldmv + 1
                    ' Place on the top of the stack this new coordinate and distance
                    pxlist(NumPoints) = mx
                    pylist(NumPoints) = my
                    llist(NumPoints) = (dx * dx) + (dy * dy)
                    ' Store CloseX and CloseY
                    If llist(NumPoints) < CloseRange Then
                        CloseX = mx: CloseY = my
                        CloseRange = llist(NumPoints)
                    End If
                    NumPoints = NumPoints + 1
                    ' If we just moved to our final destination, you're done
                    If (mx = ToCol) And (my = ToRow) Then
                        PathFound = 1
                        Exit For
                    End If
                End If
            End If
        Next Dir
        If NumPoints = 0 Then
            PathFound = 0
            Exit Function
        End If
    Loop Until PathFound = 1
    ' If could not find a path, find the closest point.
    If PathFound = 0 Then
        ToCol = CloseX
        ToRow = CloseY
    End If
    ' Now back track best path
    sx = CreatureX.Col: sy = CreatureX.Row
    ex = ToCol: ey = ToRow
    Do While (ex <> sx) Or (ey <> sy)
        c = 32700
        For Dir = 0 To 5
            ' Have to set a funky x based on offset grid
            If Dir > 3 Then
                tx = DirX(Dir) + 2 * (ey Mod 2)
            Else
                tx = DirX(Dir)
            End If
            mx = Greatest(Least(ex + tx, bdCombatWidth), 0)
            my = Greatest(Least(ey + DirY(Dir), bdCombatHeight), 0)
            If lMap(mx, my) < c Then
                c = lMap(mx, my)
                nx = mx: ny = my
            End If
        Next Dir
        CombatStepTop = CombatStepTop + 1
        CombatStepCol(CombatStepTop) = ex
        CombatStepRow(CombatStepTop) = ey
        ex = nx: ey = ny
    Loop
End Function

Private Sub FindPath(TomeX As Tome)
    ReDim pxlist(CDbl(Map.Height + 1) * CDbl(Map.Width + 1)) As Integer
    ReDim pylist(CDbl(Map.Height + 1) * CDbl(Map.Width + 1)) As Integer
    ReDim llist(CDbl(Map.Height + 1) * CDbl(Map.Width + 1)) As Integer
    ReDim lMap(Map.Width, Map.Height) As Integer
    
    Dim x As Integer, y As Integer, c As Integer
    Dim NumPoints As Integer, shortest As Integer, PathFound As Integer
    Dim dx As Integer, dy As Integer
    Dim Dir As Integer, TotalTiles As Integer
    Dim sx As Integer, sy As Integer, mx As Integer, my As Integer, mv As Integer
    Dim ex As Integer, ey As Integer, nx As Integer, ny As Integer
    Dim CloseX As Integer, CloseY As Integer, CloseRange As Integer
    Dim oldmv As Integer
    ' If don't need to move anywhere, then pop out of this
    If TomeX.MapX = TomeX.MoveToX And TomeX.MapY = TomeX.MoveToY Then
        Exit Sub
    End If
    ' Load starting point in my list
    pxlist(0) = TomeX.MapX: pylist(0) = TomeX.MapY
    sx = TomeX.MapX: sy = TomeX.MapY
    NumPoints = 1
    ' Compute distance from starting point to ending point
    dx = sx - TomeX.MoveToX: dy = sy - TomeX.MoveToY
    llist(0) = (dx * dx) + (dy * dy)
    ' Initialize our move cost where we are starting
    mv = 1
    ' Set all coordinates in our traveled map to large value (we're not moving there)
    For x = 0 To Map.Width: For y = 0 To Map.Height
        lMap(x, y) = 32700
    Next y: Next x
    ' But plop a zero where we're starting from (we are moving there)
    lMap(sx, sy) = 0
    TotalTiles = 0
    CloseRange = 32700
    Do
        TotalTiles = TotalTiles + 1
        ' We only try 250 times to find a path (arbitrary number)
        If TotalTiles > 250 Then
            PathFound = 0
            Exit Do
        End If
        ' Find the coordinate that has the shortest distance
        shortest = 0
        For c = 0 To NumPoints - 1
            If llist(c) < llist(shortest) Then
                shortest = c
            End If
        Next c
        ' That's where we start from
        sx = pxlist(shortest)
        sy = pylist(shortest)
        ' The shortest which was is swaped with the top of the stack
        pxlist(shortest) = pxlist(NumPoints - 1)
        pylist(shortest) = pylist(NumPoints - 1)
        llist(shortest) = llist(NumPoints - 1)
        ' And we reduce the stack size by one
        NumPoints = NumPoints - 1
        ' Move values will range from 0 (where we start) plus one for every square away
        oldmv = lMap(sx, sy)
        ' For every direction, see if can move that way
        For Dir = 0 To 3
            If Not Map.Blocked(sx, sy, Dir) Then
                ' If can, look at the movement cost compare to where we are
                mx = sx + DirX(Dir): my = sy + DirY(Dir)
                If lMap(sx, sy) < lMap(mx, my) Then
                    ' If where we are is less than where we're moving...
                    ' (which means we haven't tried there yet)
                    ' Compute the distance from our destination point
                    dx = mx - TomeX.MoveToX
                    dy = my - TomeX.MoveToY
                    ' Add a cost of one to the tile we were just in
                    lMap(mx, my) = oldmv + 1
                    ' Place on the top of the stack this new coordinate and distance
                    pxlist(NumPoints) = mx
                    pylist(NumPoints) = my
                    llist(NumPoints) = (dx * dx) + (dy * dy)
                    ' Store CloseX and CloseY
                    If llist(NumPoints) < CloseRange Then
                        CloseX = mx: CloseY = my
                        CloseRange = llist(NumPoints)
                    End If
                    NumPoints = NumPoints + 1
                    ' If we just moved to our final destination, you're done
                    If (mx = TomeX.MoveToX) And (my = TomeX.MoveToY) Then
                        PathFound = 1
                        Exit Do
                    End If
                    If NumPoints > CDbl(Map.Height + 1) * CDbl(Map.Width + 1) Then
                        PathFound = 0
                        Exit Do
                    End If
                End If
            End If
        Next Dir
        If NumPoints = 0 Then
            PathFound = 0
            Exit Do
        End If
    Loop
    ' If could not find a path, find the closest point.
    If PathFound = 0 Then
        TomeX.MoveToX = CloseX
        TomeX.MoveToY = CloseY
    End If
    ' Now back track best path
    sx = TomeX.MapX: sy = TomeX.MapY
    ex = TomeX.MoveToX: ey = TomeX.MoveToY
    Do While (ex <> sx) Or (ey <> sy)
        c = 32700
        For Dir = 0 To 3
            If Not Map.Blocked(ex, ey, Dir) Then
                mx = Least(Greatest(ex + DirX(Dir), 0), Map.Width)
                my = Least(Greatest(ey + DirY(Dir), 0), Map.Height)
                If lMap(mx, my) < c Then
                    c = lMap(mx, my)
                    nx = mx: ny = my
                End If
            End If
        Next Dir
        TomeX.AddStep ex, ey
        ex = nx: ey = ny
    Loop
End Sub

Private Function FireTriggers(ObjectX As Object, AsTriggerType As Integer) As Integer
    Dim rc As Integer
    Dim TriggerX As Trigger
    FireTriggers = True
    For Each TriggerX In ObjectX.Triggers
        If TriggerX.TriggerType = AsTriggerType Then
            rc = FireTrigger(ObjectX, TriggerX)
            If rc = False Then
                FireTriggers = False
            End If
        End If
    Next TriggerX
End Function

Private Function HasTrigger(ObjectX As Object, AsTriggerType As Integer) As Integer
    Dim rc As Integer
    Dim TriggerX As Trigger
    HasTrigger = False
    For Each TriggerX In ObjectX.Triggers
        If TriggerX.TriggerType = AsTriggerType Then
            HasTrigger = True
            Exit Function
        End If
    Next TriggerX
End Function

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
    
    SetMapCursor Left, Top, Map.Left, Map.Top, FromX, FromY, XMap, YMap
    SetMapCursor Right, Bottom, Map.Left, Map.Top, ToX, ToY, XMap, YMap
    FromX = Int(FromX / 96): FromY = Int(FromY / 24) + (XMap + YMap) Mod 2
    ToX = Int(ToX / 96) + 1: ToY = Int(ToY / 24)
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

Private Sub ScrollMap(Optional MoveMapX As Variant, Optional MoveMapY As Variant)
    Dim PosNow As POINTAPI, rc As Long, x As Integer, y As Integer
    Static LastMove As Integer
    ' Calculate if mouse in borders of Screen
    If IsMissing(MoveMapX) And IsMissing(MoveMapY) Then
        rc = GetCursorPos(PosNow)
        If PosNow.y < 0 And PosNow.x > 0 Then
            
        ElseIf PosNow.y < (Screen.Height / Screen.TwipsPerPixelY) - picMenu.ScaleHeight - 128 And (PosNow.x > Screen.Width / Screen.TwipsPerPixelX - 2 Or PosNow.x < 2) Then
            MoveMapX = Sgn(PosNow.x - 3): MoveMapY = Sgn(PosNow.x - 3)
        ElseIf PosNow.y > Screen.Height / Screen.TwipsPerPixelY - 16 Or PosNow.y < 16 Then
            MoveMapX = -Sgn(PosNow.y - 17): MoveMapY = Sgn(PosNow.y - 17)
        ElseIf LastMove = True And picJournal.Visible = True And JournalMode = 2 Then
            LastMove = False
            MicroMapLeft = Map.Left: MicroMapTop = Map.Top
            JournalShowMap
            Exit Sub
        Else
            Exit Sub
        End If
    End If
    ' Check if moving will move the Party off the Map
    If Sqr((Map.Top + MoveMapY + Int(Sqr((picMap.ScaleWidth ^ 2) + (picMap.ScaleHeight ^ 2)) / 108) - 1 - Tome.MapY) ^ 2 + (Map.Left - 2 + MoveMapX - Tome.MapX) ^ 2) > (picMap.ScaleHeight / 54) Then
        Exit Sub
    End If
    Map.Top = Map.Top + MoveMapY
    Map.Left = Map.Left + MoveMapX
    LastMove = True
    ' Scroll Screen
    If MoveMapX = -1 And MoveMapY = -1 Then
        ' Mouse Left (Shift Screen Right)
        rc = BitBlt(picMap.hdc, 96, 0, picMap.ScaleWidth - 96, picMap.ScaleHeight, _
            picMap.hdc, 0, 0, SRCCOPY)
        DrawMapRegion -48, 0, picMap.ScaleHeight, 96
    ElseIf MoveMapX = 1 And MoveMapY = 1 Then
        ' Mouse Right (Shift Screen Left)
        rc = BitBlt(picMap.hdc, 0, 0, picMap.ScaleWidth - 96, picMap.ScaleHeight, _
            picMap.hdc, 96, 0, SRCCOPY)
        DrawMapRegion 0, picMap.ScaleWidth - 96, picMap.ScaleHeight, picMap.ScaleWidth
    ElseIf MoveMapX = 1 And MoveMapY = -1 Then
        ' Mouse Up (Shift Screen Down)
        rc = BitBlt(picMap.hdc, 0, 48, picMap.ScaleWidth, picMap.ScaleHeight - 48, _
            picMap.hdc, 0, 0, SRCCOPY)
        DrawMapRegion 0, 0, 48, picMap.ScaleWidth
    ElseIf MoveMapX = -1 And MoveMapY = 1 Then
        ' Mouse Down (Shift Screen Up)
        rc = BitBlt(picMap.hdc, 0, 0, picMap.ScaleWidth, picMap.ScaleHeight - 48, _
            picMap.hdc, 0, 48, SRCCOPY)
        DrawMapRegion picMap.ScaleHeight - 48, 0, picMap.ScaleHeight, picMap.ScaleWidth
    End If
End Sub


Private Sub LoadPartyPics()
    ' Load Party Pictures
    Dim c As Integer
    Dim CreatureX As Creature
    Screen.MousePointer = 11    ' Hourglass
    ' Loop through Party and load pictures
    For Each CreatureX In Tome.Creatures
        ' Load Creature bitmap
        LoadCreaturePic CreatureX
    Next CreatureX
    Screen.MousePointer = 0    ' Default
End Sub

Public Function LoadSFXPic(PictureFile As String) As Integer
    ' Loads SFX picture and returns pointer to array
    Dim FileName As String
    Dim c As Integer, PicToLoad As Integer
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, hMem As Long, rc As Long, TransparentRGB As Long
    Dim Width As Integer, Height As Integer
    ' If PictureFile already loaded, then return that reference
    For c = 0 To MaxSFX
        If SFXFile(c) = PictureFile Then
            LoadSFXPic = c
            Exit Function
        End If
    Next c
    ' Find an empty picture box
    For c = 0 To MaxSFX
        If SFXFile(c) = "" Then
            Exit For
        End If
    Next c
    ' If found one, use that. Else, load a new one.
    If c < MaxSFX Then
        PicToLoad = c
    Else
        MaxSFX = MaxSFX + 1
        PicToLoad = MaxSFX
        ReDim Preserve SFXFile(PicToLoad)
        If PicToLoad > 0 Then
            Load picSFXPic(PicToLoad)
        End If
    End If
    SFXFile(PicToLoad) = PictureFile
    ' Load Bitmap (try Tome path first). Then try other directories.
    FileName = Dir(Tome.FullPath & "\" & PictureFile)
    If FileName = "" Then
        FileName = Dir(App.Path & "\data\graphics\effects\" & PictureFile)
        If FileName = "" Then
            FileName = Dir(App.Path & "\data\graphics\creatures\" & PictureFile)
            If FileName = "" Then
                FileName = Dir(App.Path & "\data\graphics\tiles\" & PictureFile)
                If FileName = "" Then
                    LoadSFXPic = -1
                    Exit Function
                Else
                    FileName = App.Path & "\data\graphics\tiles\" & PictureFile
                End If
            Else
                FileName = App.Path & "\data\graphics\creatures\" & PictureFile
            End If
        Else
            FileName = App.Path & "\data\graphics\effects\" & PictureFile
        End If
    Else
        FileName = Tome.FullPath & "\" & PictureFile
    End If
    ReadBitmapFile FileName, bmBlack, hMem, TransparentRGB
    ' Convert to Mask (pure Blue is the mask color)
    MakeMask bmBlack, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMem)
    Width = Int(bmBlack.bmiHeader.biWidth * PicSize)
    Height = Int(bmBlack.bmiHeader.biHeight * PicSize)
    picSFXPic(PicToLoad).Width = Width * 2
    picSFXPic(PicToLoad).Height = Height * 2
    ' Draw Normal and Flip (X = 0, X = Width respectively)
    rc = SetStretchBltMode(picSFXPic(PicToLoad).hdc, 3)
    rc = StretchDIBits(picSFXPic(PicToLoad).hdc, 0, 0, Width, Height, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchBlt(picSFXPic(PicToLoad).hdc, Width, 0, Width, Height, _
        picSFXPic(PicToLoad).hdc, Width - 1, 0, -Width, Height, SRCCOPY)
    ' Draw Mask Normal and Flip (Y = Height, X = 0 and X = Width respectively)
    rc = StretchDIBits(picSFXPic(PicToLoad).hdc, 0, Height, Width, Height, _
        0, 0, bmMask.bmiHeader.biWidth, bmMask.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchBlt(picSFXPic(PicToLoad).hdc, Width, Height, Width, Height, _
        picSFXPic(PicToLoad).hdc, Width - 1, Height, -Width, Height, SRCCOPY)
    picSFXPic(PicToLoad).Refresh
    ' Release memory
    rc = GlobalUnlock(hMem)
    rc = GlobalFree(hMem)
    ' Return pointer to PictureBox
    LoadSFXPic = PicToLoad
End Function

Public Sub LoadCreaturePicForce(ByRef CreatureX As Creature)
    If CreatureX.Pic > -1 Then
        PicFile(CreatureX.Pic) = ""
    End If
End Sub

Public Sub LoadCreaturePic(ByRef CreatureX As Creature)
    Dim FileName As String
    Dim c As Integer, i As Integer, k As Double, Size As Double
    Dim PicToLoad As Integer, PartyX As Creature
    Dim x As Integer, y As Integer, Keep As Integer
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, hMem As Long, rc As Long, TransparentRGB As Long
    Dim Width As Integer, Height As Integer
    Dim PartyWidth As Integer, PartyHeight As Integer
    ' If loading the bones.bmp picture, skip all this.
    If CreatureX.PictureFile = "bones.bmp" Or CreatureX.PictureFile = "" Then
        PicToLoad = 0
    Else
        ' If PictureFile already loaded, then return that reference
        For c = 1 To bdMaxMonsPics
            If PicFile(c) = CreatureX.PictureFile And (PicPortrait(c) = CreatureX.PortraitFile Or Len(CreatureX.PortraitFile) = 0) Then
                CreatureX.Pic = c
                PicFileTime(c) = CDbl(Time)
                Exit Sub
            End If
        Next c
        ' Sort to find oldest picture box free
        k = 1: i = 0
        For c = 1 To bdMaxMonsPics
            Keep = False
            If PicFileTime(c) < k Then
                For Each PartyX In Tome.Creatures
                    If PartyX.PictureFile = PicFile(c) Then
                        Keep = True
                    End If
                Next PartyX
                If Not Keep Then
                    i = c
                    k = PicFileTime(c)
                End If
            End If
        Next c
        PicToLoad = i
        If PicFileTime(PicToLoad) = 0 Then
            picFaces.Width = 66 * PicToLoad + bdFaceMin + 66
            picFaces.Height = 76
            If PicToLoad > 0 Then
                Load picCPic(PicToLoad)
                Load picCMap(PicToLoad)
            End If
        End If
    End If
    PicFile(PicToLoad) = CreatureX.PictureFile
    PicPortrait(PicToLoad) = CreatureX.PortraitFile
    PicFileTime(PicToLoad) = CDbl(Time)
    ' Load Bitmap
    FileName = Dir(Tome.FullPath & "\" & CreatureX.PictureFile)
    If FileName = "" Then
        FileName = App.Path & "\data\graphics\creatures\" & CreatureX.PictureFile
    Else
        FileName = Tome.FullPath & "\" & CreatureX.PictureFile
    End If
    ReadBitmapFile FileName, bmBlack, hMem, TransparentRGB
    ' Convert to Mask (pure Blue is the mask color)
    MakeMask bmBlack, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMem)
    Width = Int(bmBlack.bmiHeader.biWidth * PicSize)
    Height = Int(bmBlack.bmiHeader.biHeight * PicSize)
    picCPic(PicToLoad).Width = Width * 2
    picCPic(PicToLoad).Height = Height * 4
    rc = SetStretchBltMode(picCPic(PicToLoad).hdc, 3)
    ' Draw Normal and Flip
    rc = StretchDIBits(picCPic(PicToLoad).hdc, 0, 0, Width, Height, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchBlt(picCPic(PicToLoad).hdc, Width, 0, Width, Height, _
        picCPic(PicToLoad).hdc, Width - 1, 0, -Width, Height, SRCCOPY)
    ' Paint Mask Normal and Flip
    rc = StretchDIBits(picCPic(PicToLoad).hdc, 0, Height, Width, Height, _
        0, 0, bmMask.bmiHeader.biWidth, bmMask.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchBlt(picCPic(PicToLoad).hdc, Width, Height, Width, Height, _
        picCPic(PicToLoad).hdc, Width - 1, Height, -Width, Height, SRCCOPY)
    ' Draw Normal and Flip (Below for Yellow Outline)
    rc = StretchDIBits(picCPic(PicToLoad).hdc, 0, Height * 2, Width, Height, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchBlt(picCPic(PicToLoad).hdc, Width, Height * 2, Width, Height, _
        picCPic(PicToLoad).hdc, Width - 1, 0, -Width, Height, SRCCOPY)
    ' Draw Normal and Flip (Below for Red Outline)
    rc = StretchDIBits(picCPic(PicToLoad).hdc, 0, Height * 3, Width, Height, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchBlt(picCPic(PicToLoad).hdc, Width, Height * 3, Width, Height, _
        picCPic(PicToLoad).hdc, Width - 1, 0, -Width, Height, SRCCOPY)
    ' Find outline and paint it yellow and black
    For y = Height To Height * 2 - 1: For x = 0 To Width - 1
        rc = GetPixel(picCPic(PicToLoad).hdc, x, y)
        If rc = vbBlack Then
            For c = 0 To 3
                Select Case c
                    Case 0
                        If x < Width - 1 Then
                            rc = GetPixel(picCPic(PicToLoad).hdc, x + 1, y)
                        End If
                    Case 1
                        If y > 0 Then
                            rc = GetPixel(picCPic(PicToLoad).hdc, x, y - 1)
                        End If
                    Case 2
                        If y < Height * 2 - 1 Then
                            rc = GetPixel(picCPic(PicToLoad).hdc, x, y + 1)
                        End If
                    Case 3
                        If x > 0 Then
                            rc = GetPixel(picCPic(PicToLoad).hdc, x - 1, y)
                        End If
                End Select
                If rc > vbBlack Then
                    ' Black Outline
                    rc = SetPixel(picCPic(PicToLoad).hdc, x, y - Height, vbBlack)
                    rc = SetPixel(picCPic(PicToLoad).hdc, Abs(x - Width) + Width, y - Height, vbBlack)
                    ' Yellow Outline
                    rc = SetPixel(picCPic(PicToLoad).hdc, x, y + Height, vbYellow)
                    rc = SetPixel(picCPic(PicToLoad).hdc, Abs(x - Width) + Width, y + Height, vbYellow)
                    ' Red Outline
                    rc = SetPixel(picCPic(PicToLoad).hdc, x, y + Height * 2, vbRed)
                    rc = SetPixel(picCPic(PicToLoad).hdc, Abs(x - Width) + Width, y + Height * 2, vbRed)
                    Exit For
                End If
            Next c
        End If
    Next x: Next y
    picCPic(PicToLoad).Refresh
    ' Paint party size picture box
    PartyWidth = CInt(bmBlack.bmiHeader.biWidth * bdMapPartySize)
    PartyHeight = CInt(bmBlack.bmiHeader.biHeight * bdMapPartySize)
    picCMap(PicToLoad).Width = PartyWidth
    picCMap(PicToLoad).Height = PartyHeight * 2
    rc = SetStretchBltMode(picCMap(PicToLoad).hdc, 3)
    rc = StretchDIBits(picCMap(PicToLoad).hdc, _
        0, 0, PartyWidth, PartyHeight, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchDIBits(picCMap(PicToLoad).hdc, _
        0, PartyHeight, PartyWidth, PartyHeight, _
        0, 0, bmMask.bmiHeader.biWidth, bmMask.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    ' Draw line around party mask picture
    For y = 0 To PartyHeight - 1: For x = 0 To PartyWidth - 1
        rc = GetPixel(picCMap(PicToLoad).hdc, x, y)
        If rc = vbBlack Then
            For c = 0 To 3
                Select Case c
                    Case 0
                        If x < PartyWidth - 1 Then
                            rc = GetPixel(picCMap(PicToLoad).hdc, x + 1, y)
                        End If
                    Case 1
                        If y > 0 Then
                            rc = GetPixel(picCMap(PicToLoad).hdc, x, y - 1)
                        End If
                    Case 2
                        If y < PartyHeight - 1 Then
                            rc = GetPixel(picCMap(PicToLoad).hdc, x, y + 1)
                        End If
                    Case 3
                        If x > 0 Then
                            rc = GetPixel(picCMap(PicToLoad).hdc, x - 1, y)
                        End If
                End Select
                If rc > vbBlack Then
                    rc = SetPixel(picCMap(PicToLoad).hdc, x, y + PartyHeight, vbBlack)
                    Exit For
                End If
            Next c
        End If
    Next x: Next y
    picCMap(PicToLoad).Refresh
    ' If have portrait, fetch that and paint. Else, scale face from picture.
    rc = SetStretchBltMode(picFaces.hdc, 3)
    rc = BitBlt(picFaces.hdc, bdFaceMin + 66 * PicToLoad, 0, 66, 76, picFaces.hdc, bdFaceBlank, 0, SRCCOPY)
    If Len(CreatureX.PortraitFile) > 0 Then
        ' Release memory
        rc = GlobalUnlock(hMem)
        rc = GlobalFree(hMem)
        ' Load Bitmap
        FileName = Dir(Tome.FullPath & "\" & CreatureX.PortraitFile)
        If FileName = "" Then
            FileName = App.Path & "\Data\Graphics\Creatures\" & CreatureX.PortraitFile
        Else
            FileName = Tome.FullPath & "\" & CreatureX.PortraitFile
        End If
        ReadBitmapFile FileName, bmBlack, hMem, TransparentRGB
        ' Convert to Mask (pure Blue is the mask color)
        MakeMask bmBlack, bmMask, TransparentRGB
        ' Paint bitmap to picture box using converted palette
        lpMem = GlobalLock(hMem)
        Width = Int(bmBlack.bmiHeader.biWidth)
        Height = Int(bmBlack.bmiHeader.biHeight)
        ' Resize Creature to fit in space available
        Size = 1
        If Width > 66 Then
            Size = 66 / Width
        End If
        If Height * Size > 76 Then
            Size = 76 / Height
        End If
        ' Center Creature in frame
        x = CInt(66 - (Width * Size)) / 2
        y = CInt(76 - (Height * Size)) / 2
        Height = CInt(Height * Size)
        Width = CInt(Width * Size)
        rc = StretchDIBits(picFaces.hdc, bdFaceMin + 66 * PicToLoad + x, y, 66, 76, _
            0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
            ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCAND)
        rc = StretchDIBits(picFaces.hdc, bdFaceMin + 66 * PicToLoad + x, y, 66, 76, _
            0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
            ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCPAINT)
        ' Release memory
        rc = GlobalUnlock(hMem)
        rc = GlobalFree(hMem)
    Else
        rc = StretchDIBits(picFaces.hdc, bdFaceMin + 66 * PicToLoad, Greatest(-CreatureX.FaceTop - 15, 0), 66, 76, _
            Greatest(CreatureX.FaceLeft - 6, 0), Greatest(bmBlack.bmiHeader.biHeight - Greatest(CreatureX.FaceTop - 15, 0) - 61, 0), _
            Least(bmBlack.bmiHeader.biWidth - Greatest(CreatureX.FaceLeft - 6, 0), 53), _
            Least(bmBlack.bmiHeader.biHeight - Greatest(CreatureX.FaceTop - 15, 0), 61), _
            ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCAND)
        rc = StretchDIBits(picFaces.hdc, bdFaceMin + 66 * PicToLoad, Greatest(-CreatureX.FaceTop - 15, 0), 66, 76, _
            Greatest(CreatureX.FaceLeft - 6, 0), Greatest(bmBlack.bmiHeader.biHeight - Greatest(CreatureX.FaceTop - 15, 0) - 61, 0), _
            Least(bmBlack.bmiHeader.biWidth - Greatest(CreatureX.FaceLeft - 6, 0), 53), _
            Least(bmBlack.bmiHeader.biHeight - Greatest(CreatureX.FaceTop - 15, 0), 61), _
            ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCPAINT)
        ' Release memory
        rc = GlobalUnlock(hMem)
        rc = GlobalFree(hMem)
    End If
    picFaces.Refresh
    ' Return pointer to PictureBox
    CreatureX.Pic = PicToLoad
End Sub

Public Sub LoadDicePic(FileName As String)
    Dim c As Integer, i As Integer, LoadFile As String
    Dim x As Integer, y As Integer, k As Double, YY As Integer, XX As Integer
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, hMem As Long, rc As Long, TransparentRGB As Long
    Dim Width As Integer, Height As Integer
    ' Load Bitmap
    LoadFile = App.Path & "\data\interface\Dice\" & FileName
    ReadBitmapFile LoadFile, bmBlack, hMem, TransparentRGB
    ' Convert to Mask
    MakeMask bmBlack, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMem)
    Width = Int(bmBlack.bmiHeader.biWidth)
    Height = Int(bmBlack.bmiHeader.biHeight)
    picDice.Height = Height: picDice.Width = Width * 2
    ' Paint the Item PIcture
    rc = SetStretchBltMode(picDice.hdc, 3)
    rc = StretchDIBits(picDice.hdc, 0, 0, Width, Height, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchDIBits(picDice.hdc, Width, 0, Width, Height, _
        0, 0, bmMask.bmiHeader.biWidth, bmMask.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    picDice.Refresh
    ' Release memory
    rc = GlobalUnlock(hMem)
    rc = GlobalFree(hMem)
End Sub

Public Sub LoadItemPic(ByRef ItemX As Item)
    Dim FileName As String
    Dim c As Integer, i As Integer, PicToLoad As Integer
    Dim x As Integer, y As Integer, k As Double, YY As Integer, XX As Integer
    Dim bmBlack As BITMAPINFO
    Dim bmMask As BITMAPINFO
    Dim lpMem As Long, hMem As Long, rc As Long, TransparentRGB As Long
    Dim Width As Integer, Height As Integer
    ' If PictureFile already loaded, then return that reference
    For c = 1 To bdMaxItemPics
        If ItemPicFile(c) = ItemX.PictureFile Then
            ItemX.Pic = c
            ItemPicTime(c) = CDbl(Time)
            Exit Sub
        End If
    Next c
    ' Sort to find oldest picture box free
    k = 1: i = 0
    For c = 1 To bdMaxItemPics
        If ItemPicTime(c) < k Then
            i = c
            k = ItemPicTime(c)
        End If
    Next c
    PicToLoad = i
    ItemPicFile(PicToLoad) = ItemX.PictureFile
    ItemPicTime(PicToLoad) = CDbl(Time)
    ' Load Bitmap
    FileName = Dir(Tome.FullPath & "\" & ItemX.PictureFile)
    If FileName = "" Then
        FileName = App.Path & "\data\graphics\items\" & ItemX.PictureFile
    Else
        FileName = Tome.FullPath & "\" & ItemX.PictureFile
    End If
    ReadBitmapFile FileName, bmBlack, hMem, TransparentRGB
    ' Convert to Mask (pure Blue is the mask color)
    MakeMask bmBlack, bmMask, TransparentRGB
    ' Paint bitmap to picture box using converted palette
    lpMem = GlobalLock(hMem)
    Width = Int(bmBlack.bmiHeader.biWidth)
    Height = Int(bmBlack.bmiHeader.biHeight)
    ' Store Height/Width of Item Picture
    Select Case Height
        Case 0 To 32: ItemPicHeight(PicToLoad) = 32
        Case 33 To 64: ItemPicHeight(PicToLoad) = 64
        Case Else: ItemPicHeight(PicToLoad) = 96
    End Select
    Select Case Width
        Case 0 To 32: ItemPicWidth(PicToLoad) = 32
        Case Else: ItemPicWidth(PicToLoad) = 64
    End Select
    ' Center the Item Picture
    x = 64 * PicToLoad - 64 + (ItemPicWidth(PicToLoad) - Width) / 2
    y = (ItemPicHeight(PicToLoad) - Height) / 2
    ' Paint the Item PIcture (normal and mask)
    rc = SetStretchBltMode(picItem.hdc, 3)
    rc = StretchDIBits(picItem.hdc, x, y, Width, Height, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchDIBits(picItem.hdc, x, y + 96, Width, Height, _
        0, 0, bmMask.bmiHeader.biWidth, bmMask.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    ' Paint micro size for map object
    rc = StretchDIBits(picItem.hdc, x, y + 96 * 2, ItemPicWidth(PicToLoad) / 3, ItemPicHeight(PicToLoad) / 3, _
        0, 0, bmBlack.bmiHeader.biWidth, bmBlack.bmiHeader.biHeight, _
        ByVal lpMem, bmBlack, DIB_RGB_COLORS, SRCCOPY)
    rc = StretchDIBits(picItem.hdc, x + 32, y + 96 * 2, ItemPicWidth(PicToLoad) / 3, ItemPicHeight(PicToLoad) / 3, _
        0, 0, bmMask.bmiHeader.biWidth, bmMask.bmiHeader.biHeight, _
        ByVal lpMem, bmMask, DIB_RGB_COLORS, SRCCOPY)
    ' Find outline and paint it black
    For YY = y + 96 To y + 96 * 2 - 1: For XX = x To x + Width - 1
        rc = GetPixel(picItem.hdc, XX, YY)
        If rc = vbBlack Then
            For c = 0 To 3
                Select Case c
                    Case 0
                        If XX < x + Width - 1 Then
                            rc = GetPixel(picItem.hdc, XX + 1, YY)
                        End If
                    Case 1
                        If YY > y Then
                            rc = GetPixel(picItem.hdc, XX, YY - 1)
                        End If
                    Case 2
                        If YY < y + Height * 2 - 1 Then
                            rc = GetPixel(picItem.hdc, XX, YY + 1)
                        End If
                    Case 3
                        If XX > x Then
                            rc = GetPixel(picItem.hdc, XX - 1, YY)
                        End If
                End Select
                If rc > vbBlack Then
                    ' Black Outline
                    rc = SetPixel(picItem.hdc, XX, YY - 96, vbBlack)
                    rc = SetPixel(picItem.hdc, Abs(XX - Width) + Width, YY - 96, vbBlack)
                    Exit For
                End If
            Next c
        End If
    Next XX: Next YY
    picItem.Refresh
    ' Release memory
    rc = GlobalUnlock(hMem)
    rc = GlobalFree(hMem)
    ' Return pointer to PictureBox
    ItemX.Pic = PicToLoad
End Sub

Private Sub LayerTile(Layer As Integer, XMap As Integer, YMap As Integer, AtX As Integer, AtY As Integer, _
    AtWidth As Integer, AtHeight As Integer, AtOffX As Integer, AtOffY As Integer, Gray As Integer)
    Dim c As Integer, Flip As Integer
    Select Case Layer
        Case bdMapBottom
            c = Map.BottomTile(XMap, YMap)
            If c > 0 And Map.Hidden(XMap, YMap) = False Then
                c = Map.Tiles("L" & c).Pic
            Else
                c = bdTileBlack
            End If
            Flip = Map.BottomFlip(XMap, YMap)
            PlotTile c, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip
        Case bdMapMiddle
            c = Map.MiddleTile(XMap, YMap)
            If c > 0 And (Map.Hidden(XMap, YMap) = False Or Map.Hidden(Least(XMap + 1, Map.Width), YMap) = False Or Map.Hidden(XMap, Greatest(YMap - 1, 0)) = False) Then
                c = Map.Tiles("L" & c).Pic
                Flip = Map.MiddleFlip(XMap, YMap)
                PlotTile c, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip
            End If
        Case bdMapTop
            c = Map.TopTile(XMap, YMap)
            If c > 0 And (Map.Hidden(XMap, YMap) = False Or Map.Hidden(Least(XMap + 1, Map.Width), YMap) = False Or Map.Hidden(XMap, Greatest(YMap - 1, 0)) = False) Then
                c = Map.Tiles("L" & c).Pic
                Flip = Map.TopFlip(XMap, YMap)
                PlotTile c, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip
            End If
        Case bdMapDim
            c = Map.TopTile(XMap, YMap)
            If Map.Hidden(XMap, YMap) = True And (Map.Hidden(Least(XMap + 1, Map.Width), YMap) = False Or Map.Hidden(XMap, Greatest(YMap - 1, 0)) = False) Then
                PlotTile bdTileDark, AtX, AtY, AtWidth, AtHeight, AtOffX, AtOffY, Flip
            End If
    End Select
End Sub

Private Sub DrawTile(AtX As Integer, AtY As Integer, Side As Integer)
    ' AtX is a Pixel / 48, AtY is Pixel / 24
    Dim c As Integer, mx As Integer, my As Integer
    Dim x As Integer, y As Integer, rc As Long
    Dim OffX As Integer, OffY As Integer
    Dim Width As Integer, Height As Integer
    Dim XMap As Integer, YMap As Integer
    ' Convert AtX and AtY to Map Coordinates
    XMap = Map.Left + AtX - Int(AtY / 2)
    YMap = Map.Top + AtX + Int((AtY + 1) / 2) - 1
    x = (AtX * 2 - 1 + (AtY Mod 2)) * 48
    y = (AtY - 2) * 24
    ' The calc above is spot on. I've double checked it.
    OffX = 0: OffY = 0
    Height = 72: Width = 96
    ' Set Offsets and Width/Height
    If (Side And bdSideTop) > 0 Then
        OffY = 48: Height = 24
    End If
    If (Side And bdSideLeft) > 0 Then
        OffX = 48: Width = 48
    End If
    If (Side And bdSideFirstBottom) > 0 Then
        Height = 48
    End If
    If (Side And bdSideSecondBottom) > 0 Then
        Height = 24
    End If
    If (Side And bdSideRight) > 0 Then
        Width = 48
    End If
    ' LayerTile: XMap, YMap, x, y, width, height, offx, offy
    ' Plot blank tile if out of bounds
    If XMap < 0 Or YMap < 0 Or XMap > Map.Width Or YMap > Map.Height Then
        PlotTile bdTileBlack, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
    Else
        LayerTile bdMapBottom, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        LayerTile bdMapMiddle, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        LayerTile bdMapTop, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
        DrawTileObjects XMap, YMap
        DrawTileExitSign XMap, YMap
        LayerTile bdMapDim, XMap, YMap, x + OffX, y + OffY, Width, Height, OffX, OffY, 0
    End If
End Sub

Private Sub DrawTileAnnotate(XMap As Integer, YMap As Integer)
    Dim cx As Integer, cy As Integer, n As Integer
    Dim rc As Long
    ' Draw Party
    If Tome.MapX = XMap And Tome.MapY = YMap Then
        cx = ((YMap - MicroMapTop) + (XMap - MicroMapLeft)) * (bdTileWidth / 2) + 6
        cy = ((YMap - MicroMapTop) - (XMap - MicroMapLeft)) * (bdTileHeight / 3) - 12
        rc = BitBlt(picMicroMap.hdc, cx, cy, 15, 15, picMisc.hdc, 36, 18, SRCCOPY)
    End If
End Sub

Private Sub DrawTileObjects(XMap As Integer, YMap As Integer)
    Dim EncounterX As Encounter, CreatureX As Creature, ItemX As Item
    Dim cx As Integer, cy As Integer, n As Integer
    Dim rc As Long
    ' Draw Encounter
    If Map.EncPointer(XMap, YMap) > 0 And Map.Hidden(XMap, YMap) = False Then
        Set EncounterX = Map.Encounters("E" & Map.EncPointer(XMap, YMap))
        If EncounterX.IsActive = True Then
            ' Encounter Items
            For Each ItemX In EncounterX.Items
                If ItemX.MapX = 0 And ItemX.MapY = 0 Then
                    PositionItem Map, EncounterX, ItemX
                End If
                If ItemX.MapX = XMap And ItemX.MapY = YMap And Len(ItemX.PictureFile) > 0 Then
                    LoadItemPic ItemX
                    cx = ((YMap - Map.Top) + (XMap - Map.Left)) * 48 + ItemX.TileSpotX
                    cy = ((YMap - Map.Top) - (XMap - Map.Left)) * 24 - 24 + ItemX.TileSpotY - 24
                    rc = BitBlt(picMap.hdc, cx, cy, ItemPicWidth(ItemX.Pic) / 3, ItemPicHeight(ItemX.Pic) / 3, _
                        picItem.hdc, 64 * ItemX.Pic - 32, 96 * 2, SRCAND)
                    rc = BitBlt(picMap.hdc, cx, cy, ItemPicWidth(ItemX.Pic) / 3, ItemPicHeight(ItemX.Pic) / 3, _
                        picItem.hdc, 64 * ItemX.Pic - 64, 96 * 2, SRCPAINT)
                End If
            Next ItemX
            ' Encounter Creatures
            For Each CreatureX In EncounterX.Creatures
                If CreatureX.MapX = XMap And CreatureX.MapY = YMap And CreatureX.IsInanimate = False And Len(CreatureX.PictureFile) > 0 Then
                    LoadCreaturePic CreatureX
                    If CreatureX.HPNow > 0 Then
                        n = CreatureX.Pic
                    Else
                        n = 0
                    End If
                    cx = ((YMap - Map.Top) + (XMap - Map.Left)) * 48 + CreatureX.TileSpotX
                    cy = ((YMap - Map.Top) - (XMap - Map.Left)) * 24 - 24 + CreatureX.TileSpotY - (picCMap(n).Height / 2)
                    rc = BitBlt(picMap.hdc, cx, cy, picCMap(n).Width, picCMap(n).Height / 2, _
                        picCMap(n).hdc, 0, picCMap(n).Height / 2, SRCAND)
                    rc = BitBlt(picMap.hdc, cx, cy, picCMap(n).Width, picCMap(n).Height / 2, _
                        picCMap(n).hdc, 0, 0, SRCPAINT)
                End If
            Next CreatureX
        End If
    End If
    ' Draw Party
    For Each CreatureX In Tome.Creatures
        If CreatureX.MapX = XMap And CreatureX.MapY = YMap And CreatureX.IsInanimate = False Then
            If CreatureX.HPNow > 0 Then
                LoadCreaturePic CreatureX
                cx = ((YMap - Map.Top) + (XMap - Map.Left)) * 48 + CreatureX.TileSpotX
                cy = ((YMap - Map.Top) - (XMap - Map.Left)) * 24 - 24 + CreatureX.TileSpotY - (picCMap(CreatureX.Pic).Height / 2)
                rc = BitBlt(picMap.hdc, cx, cy, _
                    picCMap(CreatureX.Pic).Width, picCMap(CreatureX.Pic).Height / 2, _
                    picCMap(CreatureX.Pic).hdc, 0, picCMap(CreatureX.Pic).Height / 2, SRCAND)
                rc = BitBlt(picMap.hdc, cx, cy, _
                    picCMap(CreatureX.Pic).Width, picCMap(CreatureX.Pic).Height / 2, _
                    picCMap(CreatureX.Pic).hdc, 0, 0, SRCPAINT)
            End If
        End If
    Next CreatureX
End Sub

Private Sub DrawTileExitSign(XMap As Integer, YMap As Integer)
    Dim EntryPointX As EntryPoint, cx As Integer, cy As Integer
    If Map.Hidden(XMap, YMap) = False Then
        For Each EntryPointX In Map.EntryPoints
            If EntryPointX.MapX = XMap And EntryPointX.MapY = YMap And EntryPointX.IsNoExitSign = False Then
                cx = ((YMap - Map.Top) + (XMap - Map.Left)) * 48
                cy = ((YMap - Map.Top) - (XMap - Map.Left)) * 24
                If EntryPointX.AreaIndex = 0 Then
                    ShowText picMap, cx + 24, cy - 12, 48, 72, bdFontSmallWhite, "Main Exit", True, False
                Else
                    ShowText picMap, cx, cy, 96, 72, bdFontSmallWhite, "Exit", True, False
                End If
            End If
        Next EntryPointX
    End If
End Sub

Private Sub Form_Load()
    GameInit
End Sub

Private Sub Form_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    MenuAction CInt(x), CInt(y), True
End Sub

Private Sub Form_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    MenuAction CInt(x), CInt(y), False
End Sub

Private Sub Form_Resize()
    ResizeForm
End Sub

Private Sub lblHyperLink_Click()
    Dim rc As Long
    rc = HyperJump(bdOrderURL)
End Sub

Private Sub MediaPlayerAVI_Click(Button As Integer, ShiftState As Integer, x As Single, y As Single)
    fraMediaPlayerAVI.Visible = False
    fraMediaPlayerAVI.Refresh
    MediaPlayerAVI.Stop
    CutSceneNow = False
End Sub

Private Sub MediaPlayerAVI_EndOfStream(ByVal Result As Long)
    fraMediaPlayerAVI.Visible = False
    MediaPlayerAVI.Stop
    CutSceneNow = False
End Sub

Private Sub picBuySell_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    If picConvo.Visible = False Then
        ClickX = x: ClickY = y
        DialogBuySellClick ClickX, ClickY, True
    End If
End Sub

Private Sub picBuySell_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    If picConvo.Visible = False Then
        DialogBuySellClick ClickX, ClickY, False
    End If
End Sub

Private Sub picContainer_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    If picConvo.Visible = False Then
        ClickX = x: ClickY = y
        InventoryContainerClick ClickX, ClickY, True, Button
    End If
End Sub

Private Sub picContainer_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If InvDragMode = True Then
        If picInvDrag.Visible = False Then
            InvDragItem.Selected = 1
            InventoryContainerShow InvContainer
            picInvDrag.ZOrder 0
            picInvDrag.Visible = True
        End If
        picInvDrag.Top = picContainer.Top + y - JournalY
        picInvDrag.Left = picContainer.Left + x - JournalX
    Else
        InventoryHint 2, Int(x), Int(y)
    End If
End Sub

Private Sub picContainer_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    Dim c As Integer, FromList As Integer, ToList As Integer
    If picConvo.Visible = False Then
        If InvDragMode = True Then
            InventoryContainerDrag picContainer.Left + CInt(x), picContainer.Top + CInt(y)
            InventoryContainerShow InvContainer
        Else
            InventoryContainerClick ClickX, ClickY, False, Button
        End If
    End If
End Sub

Private Sub picConvo_KeyDown(KeyCode As Integer, Shift As Integer)
    KeyBoardShortCuts KeyCode, Shift
End Sub

Private Sub picConvo_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    ClickX = x: ClickY = y
    DialogClick ClickX, ClickY, True
End Sub

Private Sub picConvo_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If DialogStyle = bdDlgWithReply Then
        DialogReplyMove CInt(x), CInt(y)
    End If
End Sub

Private Sub picConvo_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    DialogClick ClickX, ClickY, False
End Sub

Private Sub picConvoEnter_KeyPress(KeyAscii As Integer)
    Select Case KeyAscii
        Case vbKeyBack, vbKeyLeft  ' BackSpace
            If Len(DialogText) > 0 Then
                DialogText = Left(DialogText, Len(DialogText) - 1)
            End If
        Case 32 ' Space
            DialogText = DialogText & " "
        Case 48 To 57, 65 To 90, 97 To 122
            DialogText = DialogText & Chr(KeyAscii)
    End Select
    DialogEnter DialogText
End Sub

Private Sub picConvoList_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    ClickX = x: ClickY = y
    If DialogStyle = bdDlgItemList Then
        TargetItemClick ClickX, ClickY, True
    ElseIf DialogStyle = bdDlgCreatureList Then
        TargetCreatureClick ClickX, ClickY, True
    ElseIf DialogStyle = bdDlgDebug Then
        DebugClick ClickX, ClickY, True
    End If
End Sub

Private Sub picConvoList_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    If DialogStyle = bdDlgItemList Then
        TargetItemClick ClickX, ClickY, False
    ElseIf DialogStyle = bdDlgCreatureList Then
        TargetCreatureClick ClickX, ClickY, False
    ElseIf DialogStyle = bdDlgDebug Then
        DebugClick ClickX, ClickY, False
    End If
End Sub

Private Sub picDialogBrief_Click()
    picDialogBrief.Visible = False
End Sub

Private Sub picInventory_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    If picConvo.Visible = False Then
        ClickX = x: ClickY = y
        InventoryClick ClickX, ClickY, True, Button
    End If
End Sub

Private Sub picInventory_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If InvDragMode = True Then
        If picInvDrag.Visible = False Then
            picInvDrag.ZOrder 0
            picInvDrag.Visible = True
            InvDragItem.Selected = 1
            InventoryShow bdInvItems
        End If
        picInvDrag.Top = picInventory.Top + y - JournalY
        picInvDrag.Left = picInventory.Left + x - JournalX
    ElseIf InvNowShow = bdInvItems Then
        InventoryHint 0, Int(x), Int(y)
    End If
End Sub

Private Sub picInventory_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    If picConvo.Visible = False Then
        If InvDragMode = True Then
            InventoryDragItem picInventory.Left + CInt(x) - (JournalX / 2), picInventory.Top + CInt(y) - (JournalY / 2)
            InventoryShow bdInvItems
        Else
            InventoryClick ClickX, ClickY, False, Button
        End If
    End If
End Sub

Private Sub picJournal_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    ClickX = x: ClickY = y
    If y < 24 Then
        JournalX = x: JournalY = y
        JournalDragDrop = True
    Else
        JournalClick ClickX, ClickY, True
    End If
End Sub

Private Sub picJournal_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If JournalDragDrop = True Then
        picJournal.Top = picJournal.Top + y - JournalY: picJournal.Left = picJournal.Left + x - JournalX
    End If
End Sub

Private Sub picJournal_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    JournalDragDrop = False
    JournalClick ClickX, ClickY, False
End Sub

Private Sub picMainMenu_Click()
    TomeDo TomeAction
End Sub

Private Sub picMainMenu_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    Dim rc As Long, c As Integer
    If IsBetween(y, 98, 289) Then
        c = Int((y - 98) / 39)
        If TomeAction <> c Then
            picMainMenu.Cls
            If TomeMenu = bdTomeOptions Then
                rc = BitBlt(picMainMenu.hdc, 122, 103, 288, 195, picBlack.hdc, 0, 340, SRCCOPY)
                rc = BitBlt(picMainMenu.hdc, 122, 103 + c * 39, 288, 39, picBlack.hdc, 0, 536 + c * 39, SRCCOPY)
            Else
                rc = BitBlt(picMainMenu.hdc, 122, 103 + c * 39, 288, 39, picBlack.hdc, 0, 144 + c * 39, SRCCOPY)
            End If
            ShowText picMainMenu, 12, picMainMenu.ScaleHeight - 20, picMainMenu.ScaleWidth - 24, 14, bdFontSmallWhite, "CrossCut Games, Inc.", False, False
            If bdBeta = 1 Then
                ShowText picMainMenu, 12, picMainMenu.ScaleHeight - 20, picMainMenu.ScaleWidth - 24, 14, bdFontSmallWhite, "DEMO v" & App.Major & "." & App.Minor & " Build " & App.Revision, 1, False
            Else
                ShowText picMainMenu, 12, picMainMenu.ScaleHeight - 20, picMainMenu.ScaleWidth - 24, 14, bdFontSmallWhite, "v" & App.Major & "." & App.Minor & " Build " & App.Revision, 1, False
            End If
            TomeAction = c
            picMainMenu.Refresh
        End If
    End If
End Sub

Private Sub picMap_Click()
    If Not Frozen And picGrid.Visible = False Then
        If BtnClick = vbLeftButton Then
            MovePartySet ClickX, ClickY
        End If
    ElseIf SplashNow = True Then
        KillSplash = True
    ElseIf CutSceneNow = True Then
        CutSceneNow = False
    End If
End Sub

Private Sub picMap_KeyDown(KeyCode As Integer, Shift As Integer)
    If Not Frozen And picGrid.Visible = False Then
        KeyBoardShortCuts KeyCode, Shift
    End If
End Sub

Private Sub picMap_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    If Not Frozen And picGrid.Visible = False Then
        ClickX = CInt(x)
        ClickY = CInt(y)
        BtnClick = Button
        If BtnClick = vbRightButton Then
            MenuSkillUse False
        End If
    End If
End Sub

Private Sub picMap_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If Not Frozen And picGrid.Visible = False Then
        HintX = CInt(x): HintY = CInt(y)
    End If
End Sub

Private Sub SetTurn(Index As Integer)
    ' Need to scroll if more than 5 away from far left CreatureWithTurn
    MenuPartyIndex = Index
    MenuDrawParty
    Set CreatureWithTurn = MenuParty(MenuPartyIndex)
    MenuDrawParty
    ' If Inventory is open, show new CreatureWithTurn's inventory
    If picInventory.Visible = True Then
        InvTopIndex = 0
        InventoryShow InvNowShow
    ElseIf picBuySell.Visible = True Then
        DialogBuySellPC
        DialogBuySellShow
    ElseIf picTomeNew.Visible = True And TomeAction = bdMenuSkill Then
        MenuSkillPostRaise
        MenuSkillLoad
        MenuSkillShow 1
    End If
End Sub

Private Sub picMenu_DblClick()
    If ClickX > 32 And Least(CInt((ClickX - 32) / 122), 4) < Tome.Creatures.Count Then
        MapCenter Tome.MapX, Tome.MapY
        DrawMapAll
    End If
End Sub

Private Sub picMenu_KeyDown(KeyCode As Integer, Shift As Integer)
    If Not Frozen Or picInventory.Visible = True Or picBuySell.Visible = True Or picTalk.Visible = True Then
        picMap_KeyDown KeyCode, Shift
    End If
End Sub

Private Sub picMenu_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    ClickX = CInt(x)
    ClickY = CInt(y)
    ' Scroll Party Members (if more than 5)
    If PartyLeft > 0 And ClickX < 32 Then
        PlayClick
        PartyLeft = PartyLeft - 1
        SetTurn Least(MenuPartyIndex + 1, 4)
    ElseIf PartyLeft + 5 < Tome.Creatures.Count And ClickX > 610 Then
        PlayClick
        PartyLeft = PartyLeft + 1
        SetTurn Greatest(MenuPartyIndex - 1, 0)
    ElseIf Not Frozen Or picInventory.Visible = True Or picBuySell.Visible = True Or picTalk.Visible = True Or picSearch.Visible = True Or (picTomeNew.Visible = True And TomeAction = bdMenuSkill) Then
        If Least(CInt((ClickX - 32) / 122), 4) < Tome.Creatures.Count And ClickX > 32 And ClickX < 610 Then
            If Button = vbRightButton Then
                Set CreatureTarget = MenuParty(Least(CInt((ClickX - 32) / 122), 4))
                MenuSkillUse True
            Else
                SetTurn Least(CInt((ClickX - 32) / 122), 4)
                PlayClick
            End If
        End If
    End If
End Sub

Private Sub picMicroMap_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    JournalDragDrop = True
    JournalX = x: JournalY = y
    picMicroMap.MousePointer = 5
End Sub

Private Sub picMicroMap_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If JournalDragDrop = True Then
        picMicroMap.Top = picMicroMap.Top + y - JournalY: picMicroMap.Left = picMicroMap.Left + x - JournalX
    End If
End Sub

Private Sub picMicroMap_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    JournalDragDrop = False
    JournalMoveMap
    picMicroMap.MousePointer = 0
End Sub

Private Sub picSearch_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    If picConvo.Visible = False Then
        ClickX = x: ClickY = y
        SearchClick ClickX, ClickY, True, Button
    End If
End Sub

Private Sub picSearch_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If InvDragMode = True Then
        If picInvDrag.Visible = False Then
            InvDragItem.Selected = 1
            SearchShow
            picInvDrag.ZOrder 0
            picInvDrag.Visible = True
        End If
        picInvDrag.Top = picSearch.Top + y - JournalY
        picInvDrag.Left = picSearch.Left + x - JournalX
    Else
        InventoryHint 1, Int(x), Int(y)
    End If
End Sub

Private Sub picSearch_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    Dim c As Integer, FromList As Integer, ToList As Integer
    If picConvo.Visible = False Then
        If InvDragMode = True Then
            SearchDrag picSearch.Left + CInt(x), picSearch.Top + CInt(y)
            If EncounterNow.Items.Count < 1 Then
                SearchClose
            Else
                SearchShow
            End If
        Else
            SearchClick ClickX, ClickY, False, Button
        End If
    End If
End Sub

Private Sub picTalk_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    ClickX = x: ClickY = y
    TalkClick ClickX, ClickY, True
End Sub

Private Sub picTalk_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    TalkMove CInt(x), CInt(y)
End Sub

Private Sub picTalk_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    TalkClick ClickX, ClickY, False
End Sub

Private Sub picCreateName_KeyPress(KeyAscii As Integer)
    CreatePCNameEnter KeyAscii
End Sub

Private Sub picTomeNew_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    ClickX = x: ClickY = y
    Select Case TomeAction
        Case bdTomeNew, bdTomeGather
            TomeNewClick ClickX, ClickY, True
        Case bdTomeSaves, bdTomeSaveAs
            TomeSavesClick ClickX, ClickY, True
        Case bdCreatePCKingdom, bdCreatePCPicture, bdCreatePCSkills, bdCreatePCName
            CreatePCClick ClickX, ClickY, True
        Case bdTomeOptions
            OptionsClick ClickX, ClickY, True
        Case bdMenuSkill
            MenuSkillClick ClickX, ClickY, True
    End Select
End Sub

Private Sub picTomeNew_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    ClickX = x: ClickY = y
    Select Case TomeAction
        Case bdTomeNew, bdTomeGather
            If TomeRosterDrag <> 0 Then
                picInvDrag.Visible = True
                picInvDrag.Top = picTomeNew.Top - TomeRosterDragY + y
                picInvDrag.Left = picTomeNew.Left - TomeRosterDragX + x
            End If
    End Select
End Sub

Private Sub picTomeNew_MouseUp(Button As Integer, Shift As Integer, x As Single, y As Single)
    Select Case TomeAction
        Case bdTomeNew, bdTomeGather
            TomeNewClick ClickX, ClickY, False
        Case bdTomeSaves, bdTomeSaveAs
            TomeSavesClick ClickX, ClickY, False
        Case bdCreatePCKingdom, bdCreatePCPicture, bdCreatePCSkills, bdCreatePCName
            CreatePCClick ClickX, ClickY, False
        Case bdTomeOptions
            OptionsClick ClickX, ClickY, False
        Case bdMenuSkill
            MenuSkillClick ClickX, ClickY, False
    End Select
End Sub

Private Sub picWallPaper_Click()
    If CutSceneNow = True Then
        CutSceneNow = False
    End If
End Sub

Private Sub tmrDialogBrief_Timer()
    Static TimeToRead As Double
    If DialogBriefSet.Count > 0 And TimeToRead = 0 Then
        picDialogBrief.Cls
        DialogShowFaceBrief DialogBriefSet(1).CreatureTalking
        ShowText picDialogBrief, 90, 37, picDialogBrief.ScaleWidth - 90, picDialogBrief.ScaleHeight, bdFontNoxiousWhite, DialogBriefSet(1).Text, False, False
        ' Position DialogBrief box
        picDialogBrief.Top = 0
        If DialogBriefSet(1).CreatureTalking.Friendly = True Then
            picDialogBrief.Left = 0
        ElseIf DialogBriefSet(1).CreatureTalking.Name = "DM" Then
            picDialogBrief.Left = frmMain.ScaleWidth - picDialogBrief.Width
        Else
            picDialogBrief.Left = frmMain.ScaleWidth - picDialogBrief.Width
        End If
        ' Make it visible
        picDialogBrief.Refresh
        picDialogBrief.Visible = True
        picDialogBrief.ZOrder 0
        TimeToRead = Timer + 5
    End If
    If Timer > TimeToRead Then
        If DialogBriefSet.Count > 0 Then
            DialogBriefSet.Remove 1
        End If
        TimeToRead = 0
        If DialogBriefSet.Count = 0 Then
            picDialogBrief.Visible = False
            tmrDialogBrief.Enabled = False
        End If
    End If
End Sub

Private Sub tmrEncounterName_Timer()
    Static LastX As Integer, LastY As Integer
    If Frozen = False Then
        If Abs(HintX - LastX) < 8 And Abs(HintY - LastY) < 8 Then
            MessageEncounterName HintX, HintY
        Else
            MessageShow "", 0
            LastX = HintX
            LastY = HintY
        End If
    End If
End Sub

Private Sub tmrMoveMap_Timer()
    If Not Frozen And picGrid.Visible = False Then
        ScrollMap
    End If
End Sub

Private Sub tmrMoveParty_Timer()
    If Not Frozen And picGrid.Visible = False Then
        MoveParty
    End If
End Sub

Private Sub picGrid_KeyDown(KeyCode As Integer, Shift As Integer)
    KeyBoardShortCuts KeyCode, Shift
End Sub

Private Sub picGrid_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    ClickX = x: ClickY = y
    If MenuNow = bdMenuTargetCreature Or MenuNow = bdMenuTargetAny Or MenuNow = bdMenuTargetParty Then
        If Target > -1 Then
            ConvoAction = Target + 1
        End If
    ElseIf Not Frozen Then
        If Button = vbRightButton Then
            If Target > -1 Then
                CreatureWithTurn.CreatureTarget = CreatureTarget
                MenuSkillUse True
            End If
        Else
            CombatPC
        End If
    End If
End Sub

Private Sub picGrid_MouseMove(Button As Integer, Shift As Integer, x As Single, y As Single)
    If Not Frozen Or (MenuNow = bdMenuTargetCreature Or MenuNow = bdMenuTargetAny Or MenuNow = bdMenuTargetParty) Then
        CombatMouseX = x: CombatMouseY = y
        CombatRectangle
    End If
End Sub

Private Function CombatAllDead() As Integer
    Dim c As Integer
    ' If all enemies are dead, end combat
    CombatAllDead = True
    For c = 0 To CombatTurn
        If CreatureWithTurn.Friendly <> Turns(c).Ref.Friendly And Turns(c).Ref.HPNow > 0 And Turns(c).Ref.IsInanimate = False Then
            CombatAllDead = False
            Exit For
        End If
    Next c
End Function

Private Sub CombatPC()
    Dim c As Integer, NoFail As Integer, ItemX As Item, OverSwing As Integer, OldActionPoints As Integer
    Dim Distance As Integer, MinRange As Integer, Movement As Integer, MaxRange As Integer
    Dim n As Integer, Distance1 As Integer, Distance2 As Integer, Found As Integer, CreatureX As Creature
    ' If targeting something, then roll to hit
    If Target > -1 Then
        ' If weapon in hand is a shoot and have no ammo, doesn't work and abort combat
        If CreatureWithTurn.ItemInHand.IsShooter = True Then
            If CreatureWithTurn.ItemAmmo.Index = CreatureWithTurn.ItemInHand.Index And CreatureWithTurn.ItemAmmo.Name = CreatureWithTurn.ItemInHand.Name Then
                CombatMessage CreatureWithTurn.ItemInHand.Name & " out of ammo"
                Exit Sub
            End If
        End If
        ' Compute (DistanceToTarget - Range - Movement)
        Distance = CombatRange(CreatureWithTurn, CreatureTarget.Col, CreatureTarget.Row)
        MinRange = Greatest(CreatureWithTurn.ItemMinRange, TargetCreatureRange)
        MaxRange = Greatest(CreatureWithTurn.ItemMaxRange, TargetCreatureRange)
        Movement = Greatest(CreatureWithTurn.MovementRange, 1)
        If Distance > MaxRange Then
            CombatMove bdMoveToward, bdMoveTarget
        ElseIf Distance < MinRange Then
            CombatMove bdMoveAway, bdMoveTarget
        End If
        ' Compute new distance after move
        Distance = CombatRange(CreatureWithTurn, CreatureTarget.Col, CreatureTarget.Row)
        ' Compute Overswing penalty or message
        OverSwing = 0
        If (CreatureWithTurn.ActionPoints - CreatureWithTurn.ItemInHand.ActionPoints < 0) Or (CreatureWithTurn.ItemInHand.ActionPoints = 0 And CreatureWithTurn.ActionPoints < 10) Then
            ' Compute over swing penalty or required action points
            If GlobalOverSwing = 1 Then
                If CreatureWithTurn.ItemInHand.ActionPoints = 0 Then
                    OverSwing = CreatureWithTurn.ActionPoints - 10
                Else
                    OverSwing = CreatureWithTurn.ActionPoints - CreatureWithTurn.ItemInHand.ActionPoints
                End If
            Else
                If CreatureWithTurn.ItemInHand.ActionPoints = 0 Then
                    CombatMessage CreatureWithTurn.ItemInHand.Name & " requires 10 ActionPoints"
                Else
                    CombatMessage CreatureWithTurn.ItemInHand.Name & " requires " & CreatureWithTurn.ItemInHand.ActionPoints & " ActionPoints"
                End If
                Distance = MaxRange + 1
            End If
        End If
        ' If now in range, attack
        If Distance <= MaxRange And Distance >= MinRange And CreatureWithTurn.Friendly <> CreatureTarget.Friendly Then
            ' Remove ActionPoints
            If CreatureWithTurn.ItemInHand.ActionPoints = 0 Then
                CreatureWithTurn.ActionPoints = CreatureWithTurn.ActionPoints - 10
            Else
                CreatureWithTurn.ActionPoints = CreatureWithTurn.ActionPoints - CreatureWithTurn.ItemInHand.ActionPoints
            End If
            CombatDraw
            Set ItemNow = CreatureWithTurn.ItemInHand
            ' Begin Attack
            CombatMessage CreatureWithTurn.ItemInHand.Name & " Attack"
            PlaySFXItem CreatureWithTurn
            If CombatRollAttack(Greatest(CreatureWithTurn.ItemAmmo.DamageType, 0), ItemNow.AttackBonus + OverSwing) = True Then
                c = CombatRollDamage(bdContextDice, CreatureWithTurn.ItemAmmo.Damage - 1, Greatest(CreatureNow.ItemAmmo.DamageType, 0), True, ItemNow.DamageBonus + CreatureNow.ItemAmmo.DamageBonus)
            Else
                CombatMessage "Miss"
            End If
            CreatureWithTurn.UseAmmo
            CombatDraw
            ' Fire Post-Attack Triggers
            Set CreatureNow = CreatureWithTurn
            Set ItemNow = CreatureWithTurn.ItemInHand
            NoFail = FireTriggers(CreatureWithTurn, bdPostAttack)
            For Each ItemX In CreatureWithTurn.Items
                If ItemX.IsReady = True Then
                    Set CreatureNow = CreatureWithTurn
                    Set ItemNow = ItemX
                    NoFail = FireTriggers(ItemX, bdPostAttack)
                End If
            Next ItemX
        End If
    Else
        CombatMove bdMoveClick, bdMoveClick
    End If
    ' Check if all opponents are dead or not
    If CombatAllDead = True Then
        CombatNextTurn
        Exit Sub
    End If
    ' If out of ActionPoints, go to next turn
    If CreatureWithTurn.ActionPoints < 1 Then
        CombatNextTurn
        Exit Sub
    ElseIf GlobalAutoEndTurn > 0 Then
        ' Determine if enemy exists within weapon range
        Found = False
        For c = 0 To CombatTurn
            Set CreatureX = Turns(c).Ref
            CombatFindPath CreatureWithTurn, CreatureX.Col, CreatureX.Row
            ' Distance1 is from where CreatureWithTurn can move to
            If CreatureWithTurn.MovementRange < 1 Or CombatStepTop < 0 Then
                Distance1 = 999
            Else
                n = Greatest(CombatStepTop - CreatureWithTurn.MovementRange, 0)
                Distance1 = CombatRange(CreatureX, CombatStepCol(n), CombatStepRow(n))
            End If
            ' Distance2 is from where CreatureWithTurn is standing
            Distance2 = CombatRange(CreatureWithTurn, CreatureX.Col, CreatureX.Row)
            ' MaxRange is the ItemInHand.MaxRange
            MaxRange = CreatureWithTurn.ItemMaxRange
            If (Distance1 <= MaxRange Or Distance2 <= MaxRange) And CreatureWithTurn.Friendly <> CreatureX.Friendly Then
                Found = True
                Exit For
            End If
        Next c
        If Not Found Then
            CombatNextTurn
            Exit Sub
        End If
    End If
End Sub

Private Sub RealTimeTicks()
    Static c As Integer
    GlobalTicks = LoopNumber(0, 9999, GlobalTicks, 1)
    c = c + 1
    If c > 9 Then
        c = 0
        Tome.RealSeconds = Tome.RealSeconds + 1
        If Tome.RealSeconds > 59 Then
            Tome.RealSeconds = 1
            Tome.RealMinutes = Tome.RealMinutes + 1
            If Tome.RealMinutes > 59 Then
                Tome.RealMinutes = 1
                Tome.RealHours = Tome.RealHours + 1
                If Tome.RealHours > 23 Then
                    Tome.RealHours = 1
                    Tome.RealDays = Tome.RealDays + 1
                    If Tome.RealDays > 10000 Then
                        Tome.RealDays = 1
                    End If
                End If
            End If
        End If
    End If
End Sub

Private Sub RealTimeEvent()
    Dim NoFail As Integer
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(Tome, bdOnRealTime)
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(EncounterNow, bdOnRealTime)
    Set CreatureNow = CreatureWithTurn
    Set ItemNow = CreatureWithTurn.ItemInHand
    NoFail = FireTriggers(CreatureWithTurn, bdOnRealTime)
End Sub

Private Sub tmrOnRealTime_Timer()
    If Frozen = False Then
        RealTimeEvent
        RealTimeTicks
    End If
End Sub
