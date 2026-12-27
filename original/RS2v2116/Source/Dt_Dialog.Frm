VERSION 5.00
Begin VB.Form frmDM 
   BackColor       =   &H00FFFFFF&
   BorderStyle     =   3  'Fixed Dialog
   ClientHeight    =   3720
   ClientLeft      =   2460
   ClientTop       =   2085
   ClientWidth     =   7365
   ControlBox      =   0   'False
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   Picture         =   "Dt_Dialog.frx":0000
   ScaleHeight     =   248
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   491
   ShowInTaskbar   =   0   'False
   Begin VB.PictureBox picDefault 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00808080&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   1260
      Left            =   7500
      Picture         =   "Dt_Dialog.frx":665B2
      ScaleHeight     =   84
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   72
      TabIndex        =   26
      Top             =   60
      Width           =   1080
   End
   Begin VB.ListBox lstPCSpells 
      BackColor       =   &H00808080&
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   1485
      ItemData        =   "Dt_Dialog.frx":68194
      Left            =   3735
      List            =   "Dt_Dialog.frx":681AA
      TabIndex        =   14
      Top             =   2190
      Visible         =   0   'False
      Width           =   3435
   End
   Begin VB.ListBox lstSellSpells 
      BackColor       =   &H00808080&
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   1485
      ItemData        =   "Dt_Dialog.frx":68213
      Left            =   165
      List            =   "Dt_Dialog.frx":68229
      TabIndex        =   15
      Top             =   2190
      Visible         =   0   'False
      Width           =   3435
   End
   Begin VB.ListBox lstWares 
      BackColor       =   &H00808080&
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   1485
      ItemData        =   "Dt_Dialog.frx":68292
      Left            =   165
      List            =   "Dt_Dialog.frx":682A8
      TabIndex        =   12
      Top             =   2040
      Visible         =   0   'False
      Width           =   4350
   End
   Begin VB.PictureBox picPC 
      Appearance      =   0  'Flat
      AutoRedraw      =   -1  'True
      AutoSize        =   -1  'True
      BackColor       =   &H00808080&
      BorderStyle     =   0  'None
      ForeColor       =   &H80000008&
      Height          =   1140
      Left            =   6150
      Picture         =   "Dt_Dialog.frx":68311
      ScaleHeight     =   76
      ScaleMode       =   3  'Pixel
      ScaleWidth      =   66
      TabIndex        =   3
      Top             =   2220
      Width           =   990
   End
   Begin VB.TextBox txtEnter 
      BackColor       =   &H00808080&
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   2355
      TabIndex        =   2
      Top             =   2115
      Visible         =   0   'False
      Width           =   3660
   End
   Begin VB.Label lblSpellCost 
      Alignment       =   2  'Center
      BackColor       =   &H00808080&
      BorderStyle     =   1  'Fixed Single
      Caption         =   "Fire Spells --- Level 1"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   4380
      TabIndex        =   28
      Top             =   1320
      Visible         =   0   'False
      Width           =   2775
   End
   Begin VB.Label lblSpellCharges 
      Alignment       =   2  'Center
      BackColor       =   &H00808080&
      BorderStyle     =   1  'Fixed Single
      Caption         =   "Fire Spells --- Level 1"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   1380
      TabIndex        =   27
      Top             =   1320
      Visible         =   0   'False
      Width           =   2775
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Leave"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   240
      Index           =   3
      Left            =   5895
      TabIndex        =   24
      Top             =   3735
      Width           =   1290
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Forget"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   240
      Index           =   2
      Left            =   3750
      TabIndex        =   22
      Top             =   3735
      Width           =   1290
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Next Level"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   240
      Index           =   1
      Left            =   2325
      TabIndex        =   20
      Top             =   3735
      Width           =   1290
   End
   Begin VB.Label lblAction 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Learn"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   240
      Index           =   0
      Left            =   165
      TabIndex        =   18
      Top             =   3735
      Width           =   1290
   End
   Begin VB.Label lblPCSpells 
      Alignment       =   2  'Center
      BackColor       =   &H00808080&
      BorderStyle     =   1  'Fixed Single
      Caption         =   "Spell Points Left: 123"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   3735
      TabIndex        =   17
      Top             =   1890
      Visible         =   0   'False
      Width           =   3435
   End
   Begin VB.Label lblSellSpells 
      Alignment       =   2  'Center
      BackColor       =   &H00808080&
      BorderStyle     =   1  'Fixed Single
      Caption         =   "Fire Spells --- Level 1"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   165
      TabIndex        =   16
      Top             =   1890
      Visible         =   0   'False
      Width           =   3435
   End
   Begin VB.Label lblPC 
      Alignment       =   2  'Center
      Appearance      =   0  'Flat
      BackColor       =   &H80000005&
      BackStyle       =   0  'Transparent
      Caption         =   "Sir Bounty"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   8.25
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   225
      Left            =   5955
      TabIndex        =   13
      Top             =   3420
      Width           =   1365
   End
   Begin VB.Label lblText 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Return the jest in like kind."
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   270
      Index           =   4
      Left            =   180
      TabIndex        =   7
      Top             =   3180
      Width           =   5820
   End
   Begin VB.Label lblText 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "...with a cool glance of indifference."
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   270
      Index           =   3
      Left            =   180
      TabIndex        =   6
      Top             =   2805
      Width           =   5820
   End
   Begin VB.Label lblText 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   """Perhaps you are correct in this."""
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   270
      Index           =   2
      Left            =   180
      TabIndex        =   5
      Top             =   2460
      Width           =   5820
   End
   Begin VB.Label lblText 
      Alignment       =   1  'Right Justify
      BackColor       =   &H00C0C0C0&
      BackStyle       =   0  'Transparent
      Caption         =   "Haggle"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00C0C0C0&
      Height          =   270
      Index           =   1
      Left            =   180
      TabIndex        =   4
      Top             =   2115
      Width           =   5820
   End
   Begin VB.Label lblText 
      BackStyle       =   0  'Transparent
      Caption         =   $"Dt_Dialog.frx":69B83
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00FFFFFF&
      Height          =   1485
      Index           =   0
      Left            =   1380
      TabIndex        =   0
      Top             =   135
      Width           =   5820
   End
   Begin VB.Label lblText2 
      BackStyle       =   0  'Transparent
      Caption         =   $"Dt_Dialog.frx":69CB6
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   1485
      Index           =   0
      Left            =   1350
      TabIndex        =   1
      Top             =   165
      Width           =   5820
   End
   Begin VB.Label lblText2 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Haggle"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   270
      Index           =   1
      Left            =   150
      TabIndex        =   11
      Top             =   2145
      Width           =   5820
   End
   Begin VB.Label lblText2 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   """Perhaps you are correct in this."""
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   270
      Index           =   2
      Left            =   150
      TabIndex        =   10
      Top             =   2490
      Width           =   5820
   End
   Begin VB.Label lblText2 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "...with a cool glance of indifference."
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   270
      Index           =   3
      Left            =   150
      TabIndex        =   9
      Top             =   2835
      Width           =   5820
   End
   Begin VB.Label lblText2 
      Alignment       =   1  'Right Justify
      BackStyle       =   0  'Transparent
      Caption         =   "Return the jest in like kind."
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   270
      Index           =   4
      Left            =   150
      TabIndex        =   8
      Top             =   3210
      Width           =   5820
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Learn"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   240
      Index           =   0
      Left            =   135
      TabIndex        =   19
      Top             =   3750
      Width           =   1290
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Next Level"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   240
      Index           =   1
      Left            =   2295
      TabIndex        =   21
      Top             =   3750
      Width           =   1290
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Forget"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   240
      Index           =   2
      Left            =   3720
      TabIndex        =   23
      Top             =   3750
      Width           =   1290
   End
   Begin VB.Label lblBack 
      Alignment       =   2  'Center
      BackStyle       =   0  'Transparent
      Caption         =   "Leave"
      BeginProperty Font 
         Name            =   "Times New Roman"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H00000000&
      Height          =   240
      Index           =   3
      Left            =   5865
      TabIndex        =   25
      Top             =   3750
      Width           =   1290
   End
End
Attribute VB_Name = "frmDM"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim Q As String
Dim FormMode As Integer
' 0 - Normal, 1 - SellItems, 2 - SellHaggle, 3 - SellSpells
Dim HaggleRate As Integer
Dim TotalReply As Integer
Dim MoreText As Integer
Dim NextStr As String
Dim LastChoice As Integer
Dim Answer(3) As String
Dim Haggle(10) As String
Dim Spells(1) As String
Dim HaggleCnt As Integer
Dim EnterText As Integer
Dim DMLowPrice As Integer
Dim DMTargetPrice As Integer
Dim DMLastOffer As Integer
Dim PCLastOffer As Integer
Dim PCSpellPoints As Integer
Public Reply As Integer
Public Selected As Integer

Private Sub ShowSpell(InSpell As Integer)
    Dim c As Integer
    ' Describe spell
'    c = BreakText(ExtractText(Evt(InSpell).Next), Spells(), 1)
'    Spells(1) = Spells(1)
'    lblSpellCost.Caption = "Cost: " & Format(Evt(Evt(InSpell).Next).B(1), "##0")
'    lblSpellCost.Visible = True
'    lblSpellCharges.Caption = "Charges: " & Format(Evt(InSpell).B(1), "##0")
'    lblSpellCharges.Visible = True
'    lblText(0).Caption = Spells(1)
'    lblText2(0).Caption = Spells(1)
End Sub

Private Sub LearnSpell(SpellToLearn As Integer)
    Dim c As Integer, LastEvt As Integer
    ' Check for PCSpellPoints < 1 then cannot learn
'    If SpellToLearn > 0 Then
'        CopyEvent SpellToLearn, 0, CharNow
'    End If
'    ListPCSpells
End Sub

Public Sub SellHaggle(NewOffer As Integer)
    Dim c As Integer, s As String
    ' If NewOffer is -1, then create First Offer
'    Select Case NewOffer
'        Case -1 ' Start Haggle
'            DMTargetPrice = CInt(Item(Selected).i(5) * 1.1) ' Real Item Price
'            DMLastOffer = CInt(Item(Selected).i(5) * 1.7)
'            DMLowPrice = Item(Selected).i(5)
'            PCLastOffer = CInt(DMLastOffer * 0.3)
'        Case 0  ' Low
'            DMLastOffer = CInt(DMLastOffer - DMLastOffer * 0.3)
'            PCLastOffer = CInt(PCLastOffer + PCLastOffer * 0.3)
'        Case 1  ' Medium
'            DMLastOffer = CInt(DMLastOffer - DMLastOffer * 0.2)
'            PCLastOffer = CInt(PCLastOffer + PCLastOffer * 0.2)
'        Case 2  ' High
'            DMLastOffer = CInt(DMLastOffer - DMLastOffer * 0.1)
'            PCLastOffer = CInt(PCLastOffer + PCLastOffer * 0.1)
'    End Select
'    ' If higher than DMTargetPrice then Sold!
'    If PCLastOffer > DMTargetPrice Or PCLastOffer > DMLastOffer Then
'        OpenDialog MonsNow, "Sold!"
'        AddReply "You pay " & CStr(PCLastOffer) & " BP for the " & Trim(Item(Selected).Name) & "."
'        ' Give Item and Take Money
'        FormMode = 3
'    Else
'        ' Get random Haggle Message
'        If HaggleCnt > 0 Then
'            c = Int(Rnd * HaggleCnt) + 1
'            s = Haggle(c)
'            SubText s, "[BP]", CStr(DMLastOffer) & " BP"
'            SubText s, "[I]", Trim(Item(Selected).Name)
'            OpenDialog MonsNow, s
'        Else
'            OpenDialog MonsNow, "The counter offer is " & CStr(DMLastOffer) & " BP."
'        End If
'        AddReply "What? For this " & Trim(Item(Selected).Name) & "? Even " & Str(CInt(PCLastOffer + PCLastOffer * 0.1)) & " is too much."
'        AddReply "How about " & Str(CInt(PCLastOffer + PCLastOffer * 0.2)) & " BP instead?"
'        AddReply "But certainly " & Str(CInt(PCLastOffer + PCLastOffer * 0.3)) & " BP is a more reasonable price."
'        AddReply "It's a deal."
'        FormMode = 2    ' SellHaggle
'    End If
End Sub

Private Sub ShowAnswer(InAnswer() As String)
    Dim c As Integer
    For c = 0 To 3
        If LenStr(InAnswer(c)) > 0 Then
            lblText(c + 1).Caption = InAnswer(c)
            lblText2(c + 1).Caption = lblText(c + 1)
            lblText(c + 1).Enabled = True
        Else
            lblText(c + 1).Caption = ""
            lblText2(c + 1).Caption = ""
            lblText(c + 1).Enabled = False
        End If
    Next c
End Sub

Private Sub GoInn()
'    Select Case DMSeq
'        Case 0  ' Front Desk
'            ShowText "You step through a huge double door into a large room. Heavy wooden " & _
'                "beams support a solid oak ceiling. Behind a long desk sits an tired old man with glasses balanced on his nose." & _
'                "He smiles as you step up. " & Q & "What may I do for you," & Q & " he asks."
'            Answer(0) = Q & "May I see your roster?" & Q
'            Answer(1) = Q & "I'd like to talk with you for a moment." & Q
'            Answer(2) = Q & "Is there a room here at the Inn?" & Q
'            Answer(3) = Q & "I'm going to continue wandering." & Q
'            DMSeq = 1
'        Case 1  ' Front Desk Replies
'            ' DM says
'            Select Case PCAnswer
'                Case 0  ' Roster
'                    ShowText Q & "Sure," & Q & " he says. He plops a large tome on the desk, and flips open to today's date. " & _
'                        Q & "Here's who's staying with me right now." & Q
'                    'frmList.ListRoster
'                    'frmList.Arrange
'                    'frmList.Show
'                Case 1  ' Talk
'                    ShowText Q & "I really don't know much. But I'll do my best." & Q
'                    'frmList.Arrange
'                    'frmList.Show
'                    DMSeq = 2
'                Case 2  ' Check In
'                    ShowText Q & "We have several types of rooms. What would you like?" & Q
'                    DMSeq = 3
'                Case 3
'                    DMMode = 0
'            End Select
'            ' PC response
'            Answer(0) = Q & "Tell me more about " & FileName & "." & Q
'            Answer(1) = Q & "I want " & FileName & " to join the party." & Q
'            Answer(2) = ""
'            Answer(3) = Q & "I'm going back to the front desk." & Q
'            DMSeq = 2
'        Case 2  ' More about X
'            ' DM says
'            Select Case PCAnswer
'                Case 0  ' Show Character
'                   ' Switch from stats to pic and viceversa
'                   DMSeq = 1
'                Case 1  ' Join party
'                    'If modParty.AddMember(ItemNow) Then
'                    '    ShowText FileName & " decides to join your party of adventurers."
'                    '    'frmList.ListRoster
'                    'Else
'                    '    ShowText FileName & " cannot join with such a large band of adventurers!"
'                    'End If
'                    DMSeq = 1
'                Case 3
'                    'frmList.Hide
'                    DMSeq = 0
'                    GoInn
'            End Select
'            ' PC response
'            Answer(0) = Q & "What do you know about...."
'            EnterText = True
'            Answer(1) = ""
'            Answer(2) = Q & "Tell me about X." & Q
'            Answer(3) = Q & "I'm going back to the front desk." & Q
'            DMSeq = 3
'        Case 3  ' Talk
'            ' DM says
'            Select Case PCAnswer
'                Case 0, 1 ' Look up keyword
'                Case 2  ' Show topic
'                Case 3  ' Front desk
'                    DMSeq = 0
'                    GoInn
'            End Select
'            ' PC response
'            Answer(0) = Q & "I'd like your best room." & Q
'            Answer(1) = Q & "A simple room will do." & Q
'            Answer(2) = Q & "Just a quick bath and a mat please." & Q
'            Answer(3) = Q & "Never mind." & Q
'            DMSeq = 4
'        Case 4  ' Room
'            Select Case PCAnswer
'                Case 0
'                Case 1
'                Case 2
'                Case 3
'                    DMSeq = 0
'                    GoInn
'            End Select
'    End Select
End Sub

Public Sub ShowPC(CharToShow As Integer)
    Dim Suc As Single
    'If CharToShow < 0 Then
    '    picChar.Cls
    'Else
    '    Suc = BitBlt(picChar.hdc, 0, 0, 69, 81, frmParty.picChar(CharToShow).hdc, 0, 0, &HCC0020)
    'End If
    'picChar.Refresh
End Sub

Public Sub ShowText(ByVal InString As String)
    OpenDialog -1, InString
    AddReply "Ok"
End Sub

Public Sub SellItems(ByVal MonsToSell As Integer, ByVal InString As String, ByVal InRate As Integer, RefreshList As Integer)
    Dim c As Integer, i As Integer, LastItem As Integer
'    MonsNow = MonsToSell
'    ' Break up sell string into pieces. The first piece is the
'    ' intro, the rest are random haggle texts.
'    If RefreshList Then
'        HaggleCnt = BreakText(InString, Haggle(), 10)
'    End If
'    HaggleRate = InRate
'    OpenDialog MonsNow, Haggle(0)
'    AddReply "Begin Haggle"
'    AddReply "Forget it"
'    ' Add Items to List from Monster selling
'    lstWares.Clear
'    If Monster(MonsToSell).ItemPtr > 0 Then
'        c = Monster(MonsToSell).ItemPtr
'        Do
'            lstWares.AddItem Trim(Item(c).Name)
'            lstWares.ItemData(lstWares.NewIndex) = c
'            LastItem = c
'            c = Item(LastItem).Next
'        Loop Until c = LastItem
'        lstWares.ListIndex = 0
'    End If
'    lstWares.Visible = True
'    FormMode = 1    ' Set to sell items mode
End Sub

Public Sub SellSpells(ByVal MonsToSell As Integer, ByVal InString As String)
    Dim c As Integer, i As Integer, LastItem As Integer
    Dim PCSpellPoints As Integer
'    MonsNow = MonsToSell
'    ' Break up sell string into pieces. The first piece is the
'    ' intro, the rest are random haggle texts.
'    FormMode = 3    ' Set to sell spells mode
'    c = BreakText(InString, Spells(), 1)
'    If LenStr(Spells(1)) < 1 Then
'        Spells(1) = "Spell List"
'    End If
'    OpenDialog MonsNow, Spells(0)
'    frmDM.Height = 273 * Screen.TwipsPerPixelY
'    ' Search Monster for SpellType events and get name
'    lstSellSpells.Clear
'    lblSellSpells.Caption = Spells(1)
'    If Monster(MonsToSell).EventPtr > 0 Then
'        c = Monster(MonsToSell).EventPtr
'        Do
'            ' Check for On-Cast type Event Statement. The next
'            ' statement should be a SpellType. If not, continue.
'            ' If so, store it.
'            If Evt(c).Statement = 40 And Evt(c).B(0) = 31 Then
'                If Evt(Evt(c).Next).Statement = 52 Then
'                    i = BreakText(ExtractText(Evt(c).Next), Spells(), 1)
'                    lstSellSpells.AddItem Trim(Spells(0))
'                    lstSellSpells.ItemData(lstSellSpells.NewIndex) = c
'                End If
'            End If
'            LastItem = c
'            c = Evt(LastItem).Next
'        Loop Until c = LastItem
'    End If
'    ' List PC Spells Now
'    ListPCSpells
'    ' Show used controls
'    lblSellSpells.Visible = True
'    lstSellSpells.Visible = True
'    lblPCSpells.Visible = True
'    lstPCSpells.Visible = True
End Sub

Private Sub ListPCSpells()
    Dim c As Integer, Last As Integer, i As Integer
    ' Search PC for SpellType events and get name
'    PCSpellPoints = 0
'    lstPCSpells.Clear
'    If PC(CharNow).EventPtr > 0 Then
'        c = PC(CharNow).EventPtr
'        Do
'            ' Check for On-Cast type Event Statement. The next
'            ' statement should be a SpellType. If not, continue.
'            ' If so, store it.
'            If Evt(c).Statement = 40 And Evt(c).B(0) = 31 Then
'                If Evt(Evt(c).Next).Statement = 52 Then
'                    i = BreakText(ExtractText(Evt(c).Next), Spells(), 1)
'                    lstPCSpells.AddItem Trim(Spells(0))
'                    lstPCSpells.ItemData(lstPCSpells.NewIndex) = c
'                    PCSpellPoints = PCSpellPoints + Evt(Evt(c).Next).B(1)
'                End If
'            End If
'            Last = c
'            c = Evt(Last).Next
'        Loop Until c = Last
'    End If
'    ' Calc and show Spell Points Left
'    PCSpellPoints = Greatest(Least(PC(CharNow).i(41) * 2 + (PC(CharNow).i(15) / 3) - PCSpellPoints, 500), 0)
'    lblPCSpells.Caption = "Spell Points Left: " & Format(PCSpellPoints, "###0")
End Sub
Public Sub OpenDialog(ByVal InMons As Integer, ByVal InString As String)
    Dim c As Integer, i As Integer
'    c = LenStr(InString)
'    If c > 280 Then
'        For i = 280 To 1 Step -1
'            If Mid(InString, i, 1) = " " Then
'                NextStr = "..." & Mid(InString, i + 1)
'                c = i - 1
'                InString = Left(InString, c) & "..." & Chr(10) & "(More)"
'                MoreText = True
'                Exit For
'            End If
'        Next i
'    End If
'    lblText(0).Caption = InString
'    lblText2(0).Caption = InString
'    ' Set Names
'    If InMons < 0 And MonsNow < 0 Then
'        lblDM.Caption = "Game Master"
'        c = BitBlt(picDM.hdc, 0, 0, 69, 81, picDefault.hdc, 0, 0, &HCC0020)
'        picDM.Refresh
'    ElseIf InMons <> MonsNow And InMons > -1 Then
'        MonsNow = InMons
'        lblDM.Caption = Trim(Monster(MonsNow).Name)
'    Else
'        lblDM.Caption = "Game Master"
'        c = BitBlt(picDM.hdc, 0, 0, 69, 81, picDefault.hdc, 0, 0, &HCC0020)
'        picDM.Refresh
'    End If
'    lblPC.Caption = Trim(PC(CharNow).Name)
'    c = BitBlt(picPC.hdc, 0, 0, 69, 81, frmParty.picChar(CharNow).hdc, 0, 0, &HCC0020)
'    picPC.Refresh
'    ' Turn off controls
'    lstWares.Visible = False
'    lstSellSpells.Visible = False
'    lblSellSpells.Visible = False
'    lstPCSpells.Visible = False
'    lblPCSpells.Visible = False
'    lblSpellCost.Visible = False
'    lblSpellCharges.Visible = False
'    For c = 1 To 4
'        lblText(c).Visible = False
'        lblText2(c).Visible = False
'    Next c
'    ' Resize form if not in SpellSell mode
'    If FormMode <> 3 And frmDM.ScaleHeight <> 246 Then
'        frmDM.Height = 246 * Screen.TwipsPerPixelY
'    End If
'    ' Set to default dialog mode
'    TotalReply = 0
'    FormMode = 0
End Sub

Public Sub AddReply(ByVal InString As String)
    Dim c As Integer
    c = TotalReply + 1
    If TotalReply > 4 Then
        ' Should set Event.Fail here
        Exit Sub
    End If
    lblText(c).Caption = InString
    lblText2(c).Caption = InString
    lblText(c).Visible = True
    lblText2(c).Visible = True
    TotalReply = c
End Sub

Private Sub GoMerchant()
    ' DM Responses
'    Select Case DMSeq
'        Case 0  ' First intro
'            ' DM says
'            ShowText Q & "You make your way over to Merchant's Square," & _
'            "a large open area in the middle of several building with colorful tents " & _
'            "and boisterous people holding out melons, plucked chickens, cheap sliver jewlery " & _
'            "and other oddities. Among all the distractions, you pick through the small crowds " & _
'            "toward the center where three merchants have set up shop. Under the tents and behind " & _
'            "the benches are bags, shelves and boxes loaded with armor, weapons, and large " & _
'            "quantities of goods such as salt, spices, cloth, and rare woods. Here you are " & _
'            "certain to find all your adventuring needs." & Q
'            DMSeq = 0
'        Case 1  ' Specific Merchant (check PCAnswer)
'            ' DM says
'            Select Case PCAnswer
'                Case 0  ' First merchant
'                    ShowText "You entered the trade shop of Honest Johan. " & _
'                        Q & "I have an abundance of items, specially crafted, " & _
'                        "and of the highest quality. You, being one of taste, can see for yourself," & Q & _
'                        " says Johan."
'                    'OpenItemFile App.Path & "/dv/merch000.itm"
'                    DMSeq = 1
'                Case 1  ' Second mechant
'                    ShowText "Here's Bernard!"
'                    DMSeq = 1
'               Case 2  ' Third merchant
'                    ShowText "Here's Herbert!"
'                    DMSeq = 1
'                Case 3  ' Leave
'                    DMMode = 0
'                    Exit Sub
'            End Select
'        Case 2  ' Show stuff or other
'            Select Case PCAnswer
'                Case 0  ' Show Wares
'                    ShowText Q & "I have the greatest variety outside the Realm!" & Q & " declares the merchant. " & _
'                        Q & "Do you have something special in mind?" & Q
'                    DMSeq = 2
'                Case 1  ' Something to sell
'                    ShowText Q & "A delightful thing, I am sure," & Q & " Johan says with a grin. " & _
'                        Q & "Can you show it to me?" & Q
'                    DMSeq = 3
'                Case 2  ' Leaving
'                    DMSeq = 11
'                    GoMerchant
'                    Exit Sub
'            End Select
'
'        Case 3  ' Armor, Weapons, Supplies (check PCAnswer)
'            Select Case PCAnswer
'                Case 0  ' Armor
'                    ShowText Q & "Here is what I have in the way of armor." & Q
'                    'frmList.ListItems 6
'                    'frmList.Arrange
'                    'frmList.Show
'                    DMSeq = 4
'                Case 1  ' Weapons
'                    ShowText Q & "Of course! A humble supply, but times as they are..." & Q
'                    'frmList.ListItems 2
'                    'frmList.Arrange
'                    'frmList.Show
'                    DMSeq = 4
'                Case 2  ' Supplies
'                    ShowText Q & "Ah! I knew you were a hero! Here is what I have..." & Q
'                    'frmList.ListItems -1
'                    'frmList.Arrange
'                    'frmList.Show
'                    DMSeq = 4
'                Case 3  ' Browsing
'                    DMSeq = 9
'                    GoMerchant
'                    Exit Sub
'            End Select
'        Case 4  ' Merchant Selling
'            'frmList.Hide
'            Select Case PCAnswer
'                Case 0  ' Buy it
'                    ' Set Min, Current, Last Offer
'                    Game.i(10) = CInt(Item(ItemNow).i(5) * 0.9 + 1): Game.i(11) = CInt(Item(ItemNow).i(5) * 1.5 + 1): Game.i(12) = Game.i(11)
'                    ' Set PC Current, Last Offer
'                    Game.i(13) = 0: Game.i(14) = 0
'                    ' Set Stop %
'                    Game.i(15) = 25
'                    ShowText Q & "This " & FileName & "! I'm not sure I can part with this. It was my mother's." & _
'                        "How about " & Str(Game.i(11)) & " BP?" & Q
'                    DMSeq = 5
'                Case 3  ' Forget it
'                    DMSeq = 10
'                    GoMerchant
'                    Exit Sub
'            End Select
'        Case 5  ' Haggle Merchant Selling
'            If Not IsNumeric(FileName) Then
'                Exit Sub
'            End If
'            Game.i(13) = CInt(FileName)
'            Select Case PCAnswer
'                Case 0  ' Haggle
'                    ' If current offer what Merchant wants, SOLD!
'                    If Game.i(13) >= Game.i(11) Then
'                        Game.i(11) = Game.i(13)
'                        DMSeq = 5
'                        PCAnswer = 2
'                        GoMerchant
'                        Exit Sub
'                    End If
'                    ' If current offer way less than Merchant's min....
'                    If Game.i(13) < Item(ItemNow).i(5) - (Game.i(11) - Game.i(10)) * 2 Then
'                        Game.i(15) = 100
'                    End If
'                    ' If current offer is not generous enough....
'                    If (Game.i(14) - Game.i(13)) < (Game.i(12) - Game.i(11)) Then
'                        Game.i(15) = Game.i(15) + Int(Rnd * 20)
'                    End If
'                    ' Set Current Offer
'                    Game.i(12) = Game.i(11)
'                    Game.i(11) = Game.i(12) + CInt((Game.i(10) - Game.i(11)) / 2)
'                    ' If current offer below min, then stop....
'                    If Game.i(11) < Game.i(10) Then
'                        Game.i(11) = Game.i(10)
'                        Game.i(15) = 100
'                    End If
'                    ' If decide to stop, final offer.
'                    If Game.i(15) > Int(Rnd * 100) Then
'                        ShowText Q & "Enough. My final offer stands at " & Str(Game.i(11)) & " BP."
'                        DMSeq = 6
'                    Else
'                        ShowText Q & "Such a price! You hurt me and my pride. Perhaps " & Str(Game.i(11)) & " BP instead?" & Q
'                        DMSeq = 5
'                    End If
'                Case 2  ' Merchant Sold!
'                    'If modParty.RemoveBP(CharNow, Game.i(11)) Then
'                    '    If modParty.AddItemToChar(CharNow, -1, Item(ItemNow)) Then
'                    '        ShowText Q & "It's all yours!" & Q
'                    '    Else
'                    '        ShowText Q & "Ah, but you have nowhere to carry it." & Q
'                    '    End If
'                    'Else
'                    '    ShowText Q & "But you haven't the money? Tisk. Too bad." & Q
'                    'End If
'                    DMSeq = 2
'                Case 3  ' Leaving
'                    DMSeq = 10
'                    GoMerchant
'                    Exit Sub
'            End Select
'        Case 7  ' Merchant Buying
'            Select Case PCAnswer
'                Case 0  ' Buy it
'                    ' Set Max, Current, Last Offer
'                    'Game.i(10) = CInt(PartyItem(CharItemNow).i(5) * 1.1 + 1): Game.i(11) = CInt(PartyItem(CharItemNow).i(5) * 0.5 + 1): Game.i(12) = Game.i(11)
'                    ' Set PC Current, Last Offer
'                    'Game.i(13) = 0: Game.i(14) = 0
'                    ' Set Stop %
'                    'Game.i(15) = 25
'                    'ShowText Q & "These are quite common, you must know. But " & _
'                    '    Str(Game.i(11)) & " is a fair price." & Q
'                    DMSeq = 7
'                Case 3  ' Forget it
'                    DMSeq = 10
'                    GoMerchant
'                    Exit Sub
'            End Select
'        Case 8  ' Haggle Merchant Buying
'            If Not IsNumeric(FileName) Then
'                Exit Sub
'            End If
'            Game.i(14) = Game.i(13)
'            Game.i(13) = CInt(FileName)
'            Select Case PCAnswer
'                Case 0  ' Haggle
'                    ' If current offer what Merchant wants, SOLD!
'                    If Game.i(13) <= Game.i(11) Then
'                        Game.i(11) = Game.i(13)
'                        PCAnswer = 2
'                        DMSeq = 8
'                        GoMerchant
'                        Exit Sub
'                    End If
'                    ' If current offer way more than Merchant's min....
'                    'If Game.i(13) > Item(ItemNow).i(5) + (Game.i(10) - Game.i(11)) * 2 Then
'                    '    Game.i(15) = 100
'                    'End If
'                    ' If current offer is not low enough....
'                    'If (Game.i(14) - Game.i(13)) > (Game.i(12) - Game.i(11)) Then
'                    '    Game.i(15) = Game.i(15) + Int(Rnd * 20)
'                    'End If
'                    ' Set Current Offer
'                    'Game.i(12) = Game.i(11)
'                    'Game.i(11) = Game.i(12) - CInt((Game.i(11) - Game.i(10)) / 2)
'                    ' If current offer above max, then stop....
'                    If Game.i(11) > Game.i(10) Then
'                        Game.i(11) = Game.i(10)
'                        Game.i(15) = 100
'                    End If
'                    ' If decide to stop, final offer.
'                    If Game.i(15) > Int(Rnd * 100) Then
'                        ShowText Q & "Enough. My final offer stands at " & Str(Game.i(11)) & " BP."
'                        DMSeq = 8
'                    Else
'                        ShowText Q & "Such a price! You hurt me and my pride. Perhaps " & Str(Game.i(11)) & " BP instead?" & Q
'                        DMSeq = 7
'                    End If
'                Case 2  ' Merchant Sold!
'                    'If modParty.AddBP(CharNow, Game.i(11)) Then
'                    '    If modParty.AddItemToChar(CharNow, -1,Item(ItemNow)) Then
'                    '        ShowText Q & "I'll take it!" & Q
'                    '    Else
'                    '        ShowText Q & "But you cannot give this to me, can you?" & Q
'                    '    End If
'                    'Else
'                    '    ShowText Q & "But have no where to carry the money. Too bad." & Q
'                    'End If
'                    DMSeq = 2
'                Case 3  ' Leaving
'                    DMSeq = 10
'                    GoMerchant
'                    Exit Sub
'            End Select
'        Case 9  ' Browsing
'            ShowText Q & "The weather is fair today, wouldn't you agree?" & Q
'            DMSeq = 1
'        Case 10 ' Leaving a haggling session
'            ShowText "You step back with a frown and move toward the entrance."
'            DMSeq = 2
'        Case 11 ' Leaving the merchant
'            ShowText "You stride out the door."
'            DMMode = 0
'        Case 12 ' PC buys an item
'            Select Case PCAnswer
'                Case 0  ' Sold
'                    PCAnswer = 2
'                    DMSeq = 5
'                    GoMerchant
'                    Exit Sub
'                Case 3  ' Forget it
'                    DMSeq = 10
'                    GoMerchant
'                    Exit Sub
'            End Select
'    End Select
'    ' PC Replies
'    Select Case DMSeq
'        Case 0  ' PC Enters
'            Answer(0) = Q & "I'll enter Johan's Shop." & Q
'            Answer(1) = Q & "I'll enter Bernards's Shop." & Q
'            Answer(2) = Q & "I'll enter Herbert's Shop." & Q
'            Answer(3) = Q & "I'm going to continue wandering." & Q
'            DMSeq = 1
'        Case 1  ' PC Deciding
'            Answer(0) = Q & "Show me your wares." & Q
'            Answer(1) = Q & "I have something to sell." & Q
'            Answer(2) = Q & "I was just leaving." & Q
'            Answer(3) = ""
'            DMSeq = 2
'        Case 2  ' PC Browsing
'            Answer(0) = Q & "Let's see your armor." & Q
'            Answer(1) = Q & "What do you have in the way of weapons?" & Q
'            Answer(2) = Q & "Do you have adventuring supplies?" & Q
'            Answer(3) = Q & "I'm just looking." & Q
'            DMSeq = 3
'        Case 3  ' PC Selling
'            Answer(0) = Q & "What will you give for this " & FileName & "?" & Q
'            Answer(1) = ""
'            Answer(2) = ""
'            Answer(3) = Q & "Never mind. I'll just look around a bit first." & Q
'            DMSeq = 7
'        Case 4  ' PC Buying
'            Answer(0) = Q & "How much for the " & FileName & "?" & Q
'            Answer(1) = ""
'            Answer(2) = ""
'            Answer(3) = Q & "Never mind. I'll just look around a bit first." & Q
'            DMSeq = 4
'        Case 5  ' PC Buying Haggle
'            Answer(0) = Q & "How about..."
'            EnterText = True
'            Answer(1) = ""
'            Answer(2) = Q & "I'll take it!" & Q
'            Answer(3) = Q & "Never mind, then." & Q
'            DMSeq = 5
'        Case 6  ' PC Buying at Offer
'            Answer(0) = Q & "You drive a hard bargin. I'll take it." & Q
'            Answer(1) = ""
'            Answer(2) = ""
'            Answer(3) = Q & "Too much for me. Never mind." & Q
'            DMSeq = 12
'        Case 7  ' PC Selling Haggle
'            Answer(0) = Q & "How about..."
'            EnterText = True
'            Answer(1) = ""
'            Answer(2) = Q & "I'll take it!" & Q
'            Answer(3) = Q & "Never mind, then." & Q
'            DMSeq = 8
'        Case 8  ' PC Selling at Offer
'            Answer(0) = Q & "Alright. I'll take it." & Q
'            Answer(1) = ""
'            Answer(2) = ""
'            Answer(3) = Q & "Forget it." & Q
'            DMSeq = 12
'    End Select
End Sub

Private Sub InitGame()
    LastChoice = -1
    FormMode = -1
    ' Set Q to a double quote mark
    Q = Chr(34)
    OpenDialog -1, ""
End Sub

Private Sub Form_Load()
    InitGame
End Sub

Private Sub lblAction_Click(Index As Integer)
    FlickText lblAction(Index)
    DoSpellAction Index
End Sub

Private Sub DoSpellAction(InAction As Integer)
'    Select Case InAction
'        Case 0  ' Learn
'            If lstSellSpells.ListIndex > -1 Then
'                LearnSpell lstSellSpells.ItemData(lstSellSpells.ListIndex)
'            End If
'        Case 1  ' Next Level
'        Case 2  ' Forget
'            If lstPCSpells.ListIndex > -1 Then
'                DeleteEvent lstPCSpells.ItemData(lstPCSpells.ListIndex), 0, CharNow
'                ListPCSpells
'            End If
'        Case 3  ' Leave
'            Reply = 1
'    End Select
End Sub

Private Sub lblAction_MouseMove(Index As Integer, Button As Integer, Shift As Integer, x As Single, y As Single)
    If LastChoice <> Index Then
        If LastChoice > -1 Then
            lblAction(LastChoice).ForeColor = &HC0C0C0
            lblAction(LastChoice).Refresh
        End If
        LastChoice = Index
        lblAction(Index).ForeColor = RGB(255, 255, 0)
        lblAction(Index).Refresh
    End If
End Sub

Private Sub lblText_Click(Index As Integer)
    GetReply Index
End Sub
Private Sub GetReply(InReply As Integer)
'    Select Case InReply
'        Case 0  ' Click on Text Box
'            If MoreText Then
'                MoreText = False
'                ShowText NextStr
'            End If
'        Case 1 To 4
'            FlickText lblText(InReply)
'            PCAnswer = InReply - 1
'            If txtEnter.Visible Then
'                FileName = txtEnter.Text
'            End If
'    End Select
'    ' Based on FormMode, do appropriate thing
'    Select Case FormMode
'        Case 0  ' Normal dialog mode
'            Reply = InReply
'            Selected = 0
'        Case 1  ' SellItems mode
'            If InReply = 2 Then ' Quit buying things
'                lstWares.Visible = False
'                Reply = InReply
'            ElseIf lstWares.ListIndex > -1 Then
'                ' Begin haggle
'                lstWares.Visible = False
'                Selected = lstWares.ItemData(lstWares.ListIndex)
'                SellHaggle -1
'            End If
'        Case 2  ' SellHaggle
'            Select Case InReply
'                Case 1  ' High
'                    SellHaggle 2
'                Case 2  ' Medium
'                    SellHaggle 1
'                Case 3  ' Low
'                    SellHaggle 0
'                Case 4  ' Accept
'                    ' Give Item and take away money
'                    SellItems MonsNow, Haggle(0), HaggleRate, False
'            End Select
'        Case 3  ' Sold Item!
'            SellItems MonsNow, Haggle(0), HaggleRate, False
'        Case 4  ' SellSpells
'            ' No replies possible
'    End Select
End Sub

Private Sub lblText_MouseMove(Index As Integer, Button As Integer, Shift As Integer, x As Single, y As Single)
    If LastChoice <> Index And Index > 0 And Index < 5 Then
        If LastChoice > -1 Then
            lblText(LastChoice).ForeColor = &HC0C0C0
            lblText(LastChoice).Refresh
        End If
        LastChoice = Index
        lblText(Index).ForeColor = RGB(255, 255, 0)
        lblText(Index).Refresh
    End If
End Sub

Private Sub lstSellSpells_Click()
    If lstSellSpells.ListIndex > -1 Then
        ShowSpell lstSellSpells.ItemData(lstSellSpells.ListIndex)
    End If
End Sub
