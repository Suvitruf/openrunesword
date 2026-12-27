VERSION 5.00
Begin VB.Form frmSearch 
   BorderStyle     =   3  'Fixed Dialog
   ClientHeight    =   2700
   ClientLeft      =   1905
   ClientTop       =   4260
   ClientWidth     =   6015
   ControlBox      =   0   'False
   BeginProperty Font 
      Name            =   "MS Sans Serif"
      Size            =   8.25
      Charset         =   0
      Weight          =   700
      Underline       =   0   'False
      Italic          =   0   'False
      Strikethrough   =   0   'False
   EndProperty
   ForeColor       =   &H80000008&
   Icon            =   "Dt_srch.frx":0000
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   Picture         =   "Dt_srch.frx":0442
   ScaleHeight     =   180
   ScaleMode       =   3  'Pixel
   ScaleWidth      =   401
   ShowInTaskbar   =   0   'False
End
Attribute VB_Name = "frmSearch"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim ItemChosen As Integer
Dim LastChoice As Integer













Public Sub OpenItem()
    ' Can only open one item, but try all selected until find one
End Sub

Public Sub SearchItem()
    ' Can only search one item, but try all selected until find one
End Sub


Public Sub ShowItems()
    Dim c As Integer, LastItem As Integer
    ' Add all items in geo to list
    lstSearch.Clear
    If EncDeck(EncNow).ItemPtr > 0 Then
        c = EncDeck(EncNow).ItemPtr
        Do
            lstSearch.AddItem Trim(Item(c).Name)
            lstSearch.ItemData(lstSearch.NewIndex) = c
            lstSearch.ListIndex = lstSearch.NewIndex
            LastItem = c
            c = Item(LastItem).Next
        Loop Until LastItem = Item(c).Next
    Else
        frmMain.ShowMessage "You don't see anything interesting."
    End If
End Sub

Public Sub TakeItem()
    Dim c As Integer
    ' Can take multiple items
    If lstSearch.ListIndex > -1 Then
        c = AddItemToChar(CharNow, 0, Item(lstSearch.ItemData(lstSearch.ListIndex)))
    Else
        frmMain.ShowMessage "You must first select an item before you can take it."
    End If
End Sub









Private Sub Form_Load()
    ShowItems
End Sub


