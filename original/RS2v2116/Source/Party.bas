Attribute VB_Name = "modParty"
Option Explicit
' Race (show names)
Global Race(12) As String
' Guilds (short names)
Global Guild(10) As String
' Status (short description)
Global Status(20) As String
' Skills (short names)
Global Skills(25) As String

' Current Character (active and has turn)
Global CharNow As Integer
Global CharItemNow As Integer

Public Function AddBP(CharFrom As Integer, CharTo As Integer, Amount As Integer)
    Dim c As Integer, Total As Integer
'    AddBP = True
'    Total = Amount
'    For c = 0 To 255
'        ' Find BP type item
'        If PartyItem(c).i(1) = CharFrom + 1 And PartyItem(c).i(16) = 14 Then
'            PartyItem(c).i(5) = PartyItem(c).i(5) + Total
'            PartyItem(c).i(6) = PartyItem(c).i(5) - 1
'            PartyItem(c).i(7) = Int(PartyItem(c).i(5) / 100)
'            PartyItem(c).i(8) = Int(PartyItem(c).i(5) / 10)
'            PC(CharTo).i(34) = PC(CharTo).i(34) + Total
'            AddBP = True
'            Exit For
'        End If
'    Next c
'    ' If could not find BP type item, add one
'    If AddBP = False Then
'        TempItem.Name = "Bronze Piece"
'        TempItem.i(0) = 228
'        TempItem.i(5) = Total
'        TempItem.i(6) = TempItem.i(5) - 1
'        TempItem.i(7) = Int(TempItem.i(5) / 100)
'        TempItem.i(8) = Int(TempItem.i(5) / 10)
'        TempItem.i(16) = 14
'        If AddItemToChar(CharTo, -1, TempItem) Then
'            AddBP = True
'        End If
'    End If
End Function

Public Sub AddSkill(SkillToAdd As Integer, Value As Integer)
    Dim c As Integer
    ' If have skill, replace with new value
'    For c = 0 To 7
'        If Player.SkillSet(c) = SkillToAdd Then
'            Player.SkillVal(c) = Value
'            Exit Sub
'        End If
'    Next c
'    ' Else, add to end of set with new value
'    For c = 0 To 7
'        If Player.SkillSet(c) = 0 Then
'            Player.SkillSet(c) = SkillToAdd
'            Player.SkillVal(c) = Value
'            Exit For
'        End If
'    Next c
End Sub

Public Function RemoveBP(CharFrom As Integer, Amount As Integer)
    Dim c As Integer, Total As Integer
'    If PC(CharFrom).i(34) < Amount Then
'        RemoveBP = False
'    Else
'        RemoveBP = True
'        Total = Amount
'        For c = 0 To 255
'            If PartyItem(c).i(1) = CharFrom + 1 And PartyItem(c).i(16) = 14 Then
'                If Total - PartyItem(c).i(5) < 1 Then
'                    PartyItem(c).i(5) = PartyItem(c).i(5) - Total
'                    PartyItem(c).i(6) = PartyItem(c).i(5) - 1
'                    PartyItem(c).i(7) = Int(Player.i(34) / 100)
'                    PartyItem(c).i(8) = Int(Player.i(34) / 10)
'                    PC(CharFrom).i(34) = PC(CharFrom).i(34) - Amount
'                    Exit For
'                Else
'                    Total = Total - PartyItem(c).i(5)
'                    'frmParty.DropItem CharFrom, c, True
'                    If CharFrom = CharNow Then
'                        'frmParty.ShowItems CharNow, 3
'                    End If
'                End If
'            End If
'        Next c
'    End If
End Function

Public Sub SetUpGuild(Guild() As String)
    ' Fill Guild (short names)
    Guild(0) = "Knight"
    Guild(1) = "Thief"
    Guild(2) = "Wizard"
    Guild(3) = "Ranger"
    Guild(4) = "Druid"
    Guild(5) = "Cleric"
    Guild(6) = "Monk"
    Guild(7) = "Alchemist"
End Sub

Public Sub SetUpGuildName(GuildName() As String)
    ' Fill Guild (short names)
    GuildName(0) = "King's Knights"
    GuildName(1) = "Rogue's Guild"
    GuildName(2) = "The Scribe's Library"
    GuildName(3) = "The Highwaymen"
    GuildName(4) = "Guild of the Tree"
    GuildName(5) = "The Church of Clerics"
    GuildName(6) = "Temple Monk's Guild"
    GuildName(7) = "Alchemist's Guild"
End Sub
Public Sub SetUpGuildCost(GuildCost() As Integer)
    ' Fill Guild (short names)
    Guild(0) = 2000    ' Knight
    Guild(1) = 1800    ' Thief
    Guild(2) = 2500    ' Wizard
    Guild(3) = 2200    ' Ranger
    Guild(4) = 2200    ' Druid
    Guild(5) = 2300    ' Cleric
    Guild(6) = 1800    ' Monk
    Guild(7) = 2100    ' Alchemist
End Sub


Public Sub SetUpRace(Race() As String)
    ' Fill Race (short name)
    Race(0) = "Islander"
    Race(1) = "Xal"
    Race(2) = "Gaul"
    Race(3) = "Faigan"
    Race(4) = "Skandar"
    Race(5) = "Zurish"
    Race(6) = "Northmen"
    Race(7) = "Drek"
    Race(8) = "Jafra"
    Race(9) = "Andorian"
    Race(10) = "Landothian"
    Race(11) = "Myth Walker"
    Race(12) = "Outlander"
End Sub
Public Sub SetUpRaceCost(RaceCost() As Integer)
    ' Fill Race (short name)
    RaceCost(0) = 100     ' Islander
    RaceCost(1) = 100     ' Xal
    RaceCost(2) = 100     ' Gaul
    RaceCost(3) = 100     ' Faigan
    RaceCost(4) = 100     ' Skandar
    RaceCost(5) = 100     ' Zurish
    RaceCost(6) = 100     ' Northmen
    RaceCost(7) = 100     ' Drek
    RaceCost(8) = 100     ' Jafra
    RaceCost(9) = 100     ' Andorian
    RaceCost(10) = 100    ' Landothian
    RaceCost(11) = 100    ' Myth Walker
    RaceCost(12) = 100    ' Outlander
End Sub
Public Sub SetUpSkillCost(SkillCost() As Integer)
    SkillCost(0) = 0    ' None
    SkillCost(1) = 100    ' Sorcery
    SkillCost(2) = 100    ' Archery
    SkillCost(3) = 100    ' Haggling
    SkillCost(4) = 100    ' Jewler
    SkillCost(5) = 100    ' Thieving
    SkillCost(6) = 100    ' FirstAid
    SkillCost(7) = 100    ' Acrobat
    SkillCost(8) = 100    ' Healing
    SkillCost(9) = 100    ' Turning
    SkillCost(10) = 100   ' Karate
    SkillCost(11) = 100   ' Leap
    SkillCost(12) = 100   ' Sneak
    SkillCost(13) = 100   ' Backstab
    SkillCost(14) = 100   ' PickLock
    SkillCost(15) = 100   ' Rage
    SkillCost(16) = 100   ' Surprise
    SkillCost(17) = 100   ' Focus
    SkillCost(18) = 100   ' Swordplay
    SkillCost(19) = 100   ' Beastry
    SkillCost(20) = 100   ' Blacksmith
    SkillCost(21) = 100   ' Leadership
    SkillCost(22) = 100   ' Language
End Sub

Sub SetUpSkills(Skills() As String)
    ' Fill skills   N - Non-Combat, C - Combat,
    '               ! - Not Called (only shows in skill list or auto-use)
    Skills(0) = "None"
    Skills(1) = "Sorcery"       '(*) % to sucess cast (both non-combat and combat)
    Skills(2) = "Archery"       '(!) % to +1-3 to hit roll, shooting weapons only
    Skills(3) = "Haggling"      '(!) % to high value impression item
    Skills(4) = "Jewler"        '(!) % to know (accuracy) value of item
    Skills(5) = "Thieving"      '(!) % to sneak, backstab, pick locks
    Skills(6) = "FirstAid"     '(C) % to +1-4 hit points
    Skills(7) = "Acrobat"       '(!) % to +1-4 to dodge value
    Skills(8) = "Healing"       '(N) % to restore up to 50%+ hit points
    Skills(9) = "Turning"       '(C) % to turn undead types
    Skills(10) = "Karate"       '(C) % to sucess martial arts moves
    Skills(11) = "Leap"         '(C) % to move next to a creature skilled on
    Skills(12) = "Sneak"        '(C) % to free move turn. If fail, lose turn.
    Skills(13) = "Backstab"     '(C) % to tripple dagger damage
    Skills(14) = "PickLock"     '(!) % to open lock
    Skills(15) = "Rage"         '(!) % to double damage, 0 END, 1 attack only, blunt weap.
    Skills(16) = "Surprise"     '(!) % to +1-3 to initiative roll
    Skills(17) = "Focus"        '(!) % to target, sorcery, martial arts
    Skills(18) = "Swordplay"    '(!) % to max damage on swords
    Skills(19) = "Beastry"      '(C) % to know type, vul, invul
    Skills(20) = "Blacksmith"   '(N) % to know damage, +to hit, repair weapons, armor
    Skills(21) = "Leadership"   '(N) % to know AR
    Skills(22) = "Language"     '(C) % to add bonus to next attacker instead of attack
End Sub

Sub SetUpStatus(Status() As String)
    ' Fill Status
    Status(0) = "Ok"
    Status(1) = "Asleep"
    Status(2) = "Sluggish"
    Status(3) = "Poison 10%"
    Status(4) = "Poison 20%"
    Status(5) = "Poison 30%"
    Status(6) = "Poison 40%"
    Status(7) = "Poison 50%"
    Status(8) = "Poison 60%"
    Status(9) = "Poison 70%"
    Status(10) = "Poison 80%"
    Status(11) = "Poison 90%"
    Status(12) = "Poison 100%"
    Status(13) = "Berserk"
    Status(14) = "Illusion"
    Status(15) = "Hungry"
    Status(16) = "Unconscious"
    Status(17) = "Dead"
End Sub
