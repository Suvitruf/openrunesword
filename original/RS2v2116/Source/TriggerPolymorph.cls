VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
END
Attribute VB_Name = "TriggerPolymorph"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = False
Option Explicit

Private myContext As Integer
Private myVar As Integer
Private myValue As Variant

Public Property Get Context() As Integer
    Context = myContext
End Property

Public Property Let Context(NewValue As Integer)
    myContext = NewValue
End Property

Public Property Get Var() As Integer
    Var = myVar
End Property

Public Property Let Var(NewValue As Integer)
    myVar = NewValue
End Property

Public Property Get Value() As Variant
    Value = myValue
End Property

Public Property Let Value(NewValue As Variant)
    myValue = NewValue
End Property
