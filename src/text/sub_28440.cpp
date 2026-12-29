/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 636 calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_28440`
 * Address  : 0x00028440 (disc)
 * Extent   : 0x00028440 .. 0x0002B748 (13064 bytes, 3266 instructions)
 * Callee   : `sub_10FC0`, at 0x00010FC0 (disc)
 * Callee   : `sub_118A0`, at 0x000118A0 (disc)
 * Callee   : `sub_12790`, at 0x00012790 (disc)
 * Callee   : `sub_12990`, at 0x00012990 (disc)
 * Callee   : `sub_12A50`, at 0x00012A50 (disc)
 * Callee   : `sub_12EC0`, at 0x00012EC0 (disc)
 * Callee   : `sub_14200`, at 0x00014200 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888698, 0x0088869C, 0x008886A0, 0x008886A4, 0x008886A8,
 *            0x008886AC, 0x008886B0, 0x008886B4, 0x008886B8, 0x008886BC,
 *            0x008886C0, 0x008886C4, 0x008886C8, 0x008886CC, 0x008886D0,
 *            0x008886D4, 0x008886D8, 0x008886DC, 0x008886E0, 0x008886E4,
 *            0x008886E8, 0x008886EC, 0x008886F0, 0x008886F4, 0x008886F8,
 *            0x008886FC, 0x00888700, 0x00888704, 0x00888708, 0x0088870C,
 *            0x00888710, 0x00888714, 0x00888718, 0x0088871C, 0x00888720,
 *            0x00888724, 0x00888728, 0x0088872C, 0x00888730, 0x00888734,
 *            0x00888738, 0x0088873C, 0x00888740, 0x00888744, 0x00888748,
 *            0x0088874C, 0x00888750, 0x00888754, 0x00888758, 0x0088875C,
 *            0x00888760, 0x00888764, 0x00888768, 0x0088876C, 0x00888770,
 *            0x00888774, 0x00888778, 0x0088877C, 0x00888780, 0x00888784,
 *            0x00888788, 0x0088878C, 0x00888790, 0x00888794, 0x00888798,
 *            0x0088879C, 0x008887A0, 0x008887A4, 0x008887A8, 0x008887AC,
 *            0x008887B0, 0x008887B4, 0x008887B8, 0x008887BC, 0x008887C0,
 *            0x008887C4, 0x008887C8, 0x008887CC, 0x008887D0, 0x008887D4,
 *            0x008887D8, 0x008887DC, 0x008887E0, 0x008887E4, 0x008887E8,
 *            0x008887EC, 0x008887F0, 0x008887F4, 0x008887F8, 0x008887FC,
 *            0x00888800, 0x00888804, 0x00888808, 0x0088880C, 0x00888810,
 *            0x00888814, 0x00888818, 0x0088881C, 0x00888820, 0x00888824,
 *            0x00888828, 0x0088882C, 0x00888830, 0x00888834, 0x00888838,
 *            0x0088883C, 0x00888840, 0x00888844, 0x00888848, 0x0088884C,
 *            0x00888850, 0x00888854, 0x00888858, 0x0088885C, 0x00888860,
 *            0x00888864, 0x00888868, 0x0088886C, 0x00888870, 0x00888874,
 *            0x00888878, 0x0088887C, 0x00888880, 0x00888884, 0x00888888,
 *            0x0088888C, 0x00888890, 0x00888894, 0x00888898, 0x0088889C,
 *            0x008888A0, 0x008888A4, 0x008888A8, 0x008888AC, 0x008888B0,
 *            0x008888B4, 0x008888B8, 0x008888BC, 0x008888C0, 0x008888C4,
 *            0x008888C8, 0x008888CC, 0x008888D0, 0x008888D4, 0x008888D8,
 *            0x008888DC, 0x008888E0, 0x008888E4, 0x008888E8, 0x008888EC,
 *            0x008888F0, 0x008888F4, 0x008888F8, 0x008888FC, 0x00888900,
 *            0x00888904, 0x00888908, 0x0088890C, 0x00888910, 0x00888914,
 *            0x00888918, 0x0088891C, 0x00888920, 0x00888924, 0x00888928,
 *            0x0088892C, 0x00888930, 0x00888934, 0x00888938, 0x0088893C,
 *            0x00888940, 0x00888944, 0x00888948, 0x0088894C, 0x00888950,
 *            0x00888954, 0x00888958, 0x0088895C, 0x00888960, 0x00888964,
 *            0x00888968, 0x0088896C, 0x00888970, 0x00888974, 0x00888978,
 *            0x0088897C, 0x00888980, 0x00888984, 0x00888988, 0x0088898C,
 *            0x00888990, 0x00888994, 0x00888998, 0x0088899C, 0x008889A0,
 *            0x008889A4, 0x008889A8, 0x008889AC, 0x008889B0, 0x008889B4,
 *            0x008889B8, 0x008889BC, 0x008889C0, 0x008889C4, 0x008889C8,
 *            0x008889CC, 0x008889D0, 0x008889D4, 0x008889D8, 0x008889DC,
 *            0x008889E0, 0x008889E4, 0x008889E8, 0x008889EC, 0x008889F0,
 *            0x008889F4, 0x008889F8, 0x008889FC, 0x00888A00, 0x00888A04,
 *            0x00888A08, 0x00888A0C, 0x00888A10, 0x00888A14, 0x00888A18,
 *            0x00888A1C, 0x00888A20, 0x00888A24, 0x00888A28, 0x00888A2C,
 *            0x00888A30, 0x00888A34, 0x00888A38, 0x00888A3C, 0x00888A40,
 *            0x00888A44, 0x00888A48, 0x00888A4C, 0x00888A50, 0x00888A54,
 *            0x00888A58, 0x00888A5C, 0x00888A60, 0x00888A64, 0x00888A68,
 *            0x00888A6C, 0x00888A70, 0x00888A74, 0x00888A78, 0x00888A7C,
 *            0x00888A80, 0x00888A84, 0x00888A88, 0x00888A8C, 0x00888A90,
 *            0x00888A94, 0x00888A98, 0x00888A9C, 0x00888AA0, 0x00888AA4,
 *            0x00888AA8, 0x00888AAC, 0x00888AB0, 0x00888AB4, 0x00888AB8,
 *            0x00888ABC, 0x00888AC0, 0x00888AC4, 0x00888AC8, 0x00888ACC,
 *            0x00888AD0, 0x00888AD4, 0x00888AD8, 0x00888ADC, 0x00888AE0,
 *            0x00888AE4, 0x00888AE8, 0x00888AEC, 0x00888AF0, 0x00888AF4,
 *            0x00888AF8, 0x00888AFC, 0x00888B00, 0x00888B04, 0x00888B08,
 *            0x00888B0C, 0x00888B10, 0x00888B14, 0x00888B18, 0x00888B1C,
 *            0x00888B20, 0x00888B24, 0x00888B28, 0x00888B2C, 0x00888B30,
 *            0x00888B34, 0x00888B38, 0x00888B3C, 0x00888B40, 0x00888B44,
 *            0x00888B48, 0x00888B4C, 0x00888B50, 0x00888B54, 0x00888B58,
 *            0x00888B5C, 0x00888B60, 0x00888B64, 0x00888B68, 0x00888B6C,
 *            0x00888B70, 0x00888B74, 0x00888B78, 0x00888B7C, 0x00888B80,
 *            0x00888B84, 0x00888B88, 0x00888B8C, 0x00888B90, 0x00888B94,
 *            0x00888B98, 0x00888B9C, 0x00888BA0, 0x00888BA4, 0x00888BA8,
 *            0x00888BAC, 0x00888BB0, 0x00888BB4, 0x00888BB8, 0x00888BBC,
 *            0x00888BC0, 0x00888BC4, 0x00888BC8, 0x00888BCC, 0x00888BD0,
 *            0x00888BD4, 0x00888BD8, 0x00888BDC, 0x00888BE0, 0x00888BE4,
 *            0x00888BE8, 0x00888BEC, 0x00888BF0, 0x00888BF4, 0x00888BF8,
 *            0x00888BFC, 0x00888C00, 0x00888C04, 0x00888C08, 0x00888C0C,
 *            0x00888C10, 0x00888C14, 0x00888C18, 0x00888C1C, 0x00888C20,
 *            0x00888C24, 0x00888C28, 0x00888C2C, 0x00888C30, 0x00888C34,
 *            0x00888C38, 0x00888C3C, 0x00888C40, 0x00888C44, 0x00888C48,
 *            0x00888C4C, 0x00888C50, 0x00888C54, 0x00888C58, 0x00888C5C,
 *            0x00888C60, 0x00888C64, 0x00888C68, 0x00888C6C, 0x00888C70,
 *            0x00888C74, 0x00888C78, 0x00888C7C, 0x00888C80, 0x00888C84,
 *            0x00888C88, 0x00888C8C, 0x00888C90, 0x00888C94, 0x00888C98,
 *            0x00888C9C, 0x00888CA0, 0x00888CA4, 0x00888CA8, 0x00888CAC,
 *            0x00888CB0, 0x00888CB4, 0x00888CB8, 0x00888CBC, 0x00888CC0,
 *            0x00888CC4, 0x00888CC8, 0x00888CCC, 0x00888CD0, 0x00888CD4,
 *            0x00888CD8, 0x00888CDC, 0x00888CE0, 0x00888CE4, 0x00888CE8,
 *            0x00888CEC, 0x00888CF0, 0x00888CF4, 0x00888CF8, 0x00888CFC,
 *            0x00888D00, 0x00888D04, 0x00888D08, 0x00888D0C, 0x00888D10,
 *            0x00888D14, 0x00888D18, 0x00888D1C, 0x00888D20, 0x00888D24,
 *            0x00888D28, 0x00888D2C, 0x00888D30, 0x00888D34, 0x00888D38,
 *            0x00888D3C, 0x00888D40, 0x00888D44, 0x00888D48, 0x00888D4C,
 *            0x00888D50, 0x00888D54, 0x00888D58, 0x00888D5C, 0x00888D60,
 *            0x00888D64, 0x00888D68, 0x00888D6C, 0x00888D70, 0x00888D74,
 *            0x00888D78, 0x00888D7C, 0x00888D80, 0x00888D84, 0x00888D88,
 *            0x00888D8C, 0x00888D90, 0x00888D94, 0x00888D98, 0x00888D9C,
 *            0x00888DA0, 0x00888DA4, 0x00888DA8, 0x00888DAC, 0x00888DB0,
 *            0x00888DB4, 0x00888DB8, 0x00888DBC, 0x00888DC0, 0x00888DC4,
 *            0x00888DC8, 0x00888DCC, 0x00888DD0, 0x00888DD4, 0x00888DD8,
 *            0x00888DDC, 0x00888DE0, 0x00888DE4, 0x00888DE8, 0x00888DEC,
 *            0x00888DF0, 0x00888DF4, 0x00888DF8, 0x00888DFC, 0x00888E00,
 *            0x00888E04, 0x00888E08, 0x00888E0C, 0x00888E10, 0x00888E14,
 *            0x00888E18, 0x00888E1C, 0x00888E20, 0x00888E24, 0x00888E28,
 *            0x00888E2C, 0x00888E30, 0x00888E34, 0x00888E38, 0x00888E3C,
 *            0x00888E40, 0x00888E44, 0x00888E48, 0x00888E4C, 0x00888E50,
 *            0x00888E54, 0x00888E58, 0x00888E5C, 0x00888E60, 0x00888E64,
 *            0x00888E68, 0x00888E6C, 0x00888E70, 0x00888E74, 0x00888E78,
 *            0x00888E7C, 0x00888E80, 0x00888E84, 0x00888E88, 0x00888E8C,
 *            0x00888E90, 0x00888E94, 0x00888E98, 0x00888E9C, 0x00888EA0,
 *            0x00888EA4, 0x00888EA8, 0x00888EAC, 0x00888EB0, 0x00888EB4,
 *            0x00888EB8, 0x00888EBC, 0x00888EC0, 0x00888EC4, 0x00888EC8,
 *            0x00888ECC, 0x00888ED0, 0x00888ED4, 0x00888ED8, 0x00888EDC,
 *            0x00888EE0, 0x00888EE4, 0x00888EE8, 0x00888EEC, 0x00888EF0,
 *            0x00888EF4, 0x00888EF8, 0x00888EFC, 0x00888F00, 0x00888F04,
 *            0x00888F08, 0x00888F0C, 0x00888F10, 0x00888F14, 0x00888F18,
 *            0x00888F1C, 0x00888F20, 0x00888F24, 0x00888F28, 0x00888F2C,
 *            0x00888F30, 0x00888F34, 0x00888F38, 0x00888F3C, 0x00888F40,
 *            0x00888F44, 0x00888F48, 0x00888F4C, 0x00888F50, 0x00888F54,
 *            0x00888F58, 0x00888F5C, 0x00888F60, 0x00888F64, 0x00888F68,
 *            0x00888F6C, 0x00888F70, 0x00888F74, 0x00888F78, 0x00888F7C,
 *            0x00888F80, 0x00888F84, 0x00888F88, 0x00888F8C, 0x00888F90,
 *            0x00888F94, 0x00888F98, 0x00888F9C, 0x00888FA0, 0x00888FA4,
 *            0x00888FA8, 0x00888FAC, 0x00888FB0, 0x00888FB4, 0x00888FB8,
 *            0x00888FBC, 0x00888FC0, 0x00888FC4, 0x00888FC8, 0x00888FCC,
 *            0x00888FD0, 0x00888FD4, 0x00888FD8, 0x00888FDC, 0x00888FE0,
 *            0x00888FE4, 0x00888FE8, 0x00888FEC, 0x00888FF0, 0x00888FF4,
 *            0x00888FF8, 0x00888FFC, 0x00889000, 0x00889004, 0x00889008,
 *            0x0088900C, 0x00889010, 0x00889014, 0x00889018, 0x0088901C,
 *            0x00889020, 0x00889024, 0x00889028, 0x0088902C, 0x00889030,
 *            0x00889034, 0x00889038, 0x0088903C, 0x00889040, 0x00889044,
 *            0x00889048, 0x0088904C, 0x00889050, 0x00889054, 0x00889058,
 *            0x0088905C, 0x00889060, 0x00889064, 0x00889068, 0x0088906C,
 *            0x00889070, 0x00889074, 0x00889078, 0x0088907C, 0x00889080,
 *            0x00889084, 0x00889088, 0x0088908C, 0x00889090, 0x00889094,
 *            0x00889098, 0x0088909C, 0x008890A0, 0x008890A4, 0x008890A8,
 *            0x008890AC, 0x008890B0, 0x008890B4, 0x008890B8, 0x008890BC,
 *            0x008890C0, 0x008890C4, 0x008890C8, 0x008890CC, 0x008890D0,
 *            0x008890D4, 0x008890D8, 0x008890DC, 0x008890E0, 0x008890E4,
 *            0x008890E8, 0x008890EC, 0x008890F0, 0x008890F4, 0x008890F8,
 *            0x008890FC, 0x00889100, 0x00889104, 0x00889108, 0x0088910C,
 *            0x00889110, 0x00889114, 0x00889118, 0x0088911C, 0x00889120,
 *            0x00889124, 0x00889128, 0x0088912C, 0x00889130, 0x00889134,
 *            0x00889138, 0x0088913C, 0x00889140, 0x00889144, 0x00889148,
 *            0x0088914C, 0x00889150, 0x00889154, 0x00889158, 0x0088915C,
 *            0x00889160, 0x00889164, 0x00889168, 0x0088916C, 0x00889170,
 *            0x00889174, 0x00889178, 0x0088917C, 0x00889180, 0x00889184,
 *            0x00889188, 0x0088918C, 0x00889190, 0x00889194, 0x00889198,
 *            0x0088919C, 0x008891A0, 0x008891A4, 0x008891A8, 0x008891AC,
 *            0x008891B0, 0x008891B4, 0x008891B8, 0x008891BC, 0x008891C0,
 *            0x008891C4, 0x008891C8, 0x008891CC, 0x008891D0, 0x008891D4,
 *            0x008891D8, 0x008891DC, 0x008891E0, 0x008891E4, 0x008891E8,
 *            0x008891EC, 0x008891F0, 0x008891F4, 0x008891F8, 0x008891FC,
 *            0x00889200, 0x00889204, 0x00889208, 0x0088920C, 0x00889210,
 *            0x00889214, 0x00889218, 0x0088921C, 0x00889220, 0x00889224,
 *            0x00889228, 0x0088922C, 0x00889230, 0x00889234, 0x00889238,
 *            0x0088923C, 0x00889240, 0x00889244, 0x00889248, 0x0088924C,
 *            0x00889250, 0x00889254, 0x00889258, 0x0088925C, 0x00889260,
 *            0x00889264, 0x00889268, 0x0088926C, 0x00889270, 0x00889274,
 *            0x00889278, 0x0088927C, 0x00889280, 0x00889284, 0x00889288,
 *            0x0088928C, 0x00889290, 0x00889294, 0x00889298, 0x0088929C,
 *            0x008892A0, 0x008892A4, 0x008892A8, 0x008892AC, 0x008892B0,
 *            0x008892B4, 0x008892B8, 0x008892BC, 0x008892C0, 0x008892C4,
 *            0x008892C8, 0x008892CC, 0x008892D0, 0x008892D4, 0x008892D8,
 *            0x008892DC, 0x008892E0, 0x008892E4, 0x008892E8, 0x008892EC,
 *            0x008892F0, 0x008892F4, 0x008892F8, 0x008892FC, 0x00889300,
 *            0x00889304, 0x00889308, 0x0088930C, 0x00889310, 0x00889314,
 *            0x00889318, 0x0088931C, 0x00889320, 0x00889324, 0x00889328,
 *            0x0088932C, 0x00889330, 0x00889334, 0x00889338, 0x0088933C,
 *            0x00889340, 0x00889344, 0x00889348, 0x0088934C, 0x00889350,
 *            0x00889354, 0x00889358, 0x0088935C, 0x00889360, 0x00889364,
 *            0x00889368, 0x0088936C, 0x00889370, 0x00889374, 0x00889378,
 *            0x0088937C, 0x00889380, 0x00889384, 0x00889388, 0x0088938C,
 *            0x00889390, 0x00889394, 0x00889398, 0x0088939C, 0x008893A0,
 *            0x008893A4, 0x008893A8, 0x008893AC, 0x008893B0, 0x008893B4,
 *            0x008893B8, 0x008893BC, 0x008893C0, 0x008893C4, 0x008893C8,
 *            0x008893CC, 0x008893D0, 0x008893D4, 0x008893D8, 0x008893DC,
 *            0x008893E0, 0x008893E4, 0x008893E8, 0x008893EC, 0x008893F0,
 *            0x008893F4, 0x008893F8, 0x008893FC, 0x00889400, 0x00889404,
 *            0x00889408, 0x0088940C, 0x00889410, 0x00889414, 0x00889418,
 *            0x0088941C, 0x00889420, 0x00889424, 0x00889428, 0x0088942C,
 *            0x00889430, 0x00889434, 0x00889438, 0x0088943C, 0x00889440,
 *            0x00889444, 0x00889448, 0x0088944C, 0x00889450, 0x00889454,
 *            0x00889458, 0x0088945C, 0x00889460, 0x00889464, 0x00889468,
 *            0x0088946C, 0x00889470, 0x00889474, 0x00889478, 0x0088947C,
 *            0x00889480, 0x00889484, 0x00889488, 0x0088948C, 0x00889490,
 *            0x00889494, 0x00889498, 0x0088949C, 0x008894A0, 0x008894A4,
 *            0x008894A8, 0x008894AC, 0x008894B0, 0x008894B4, 0x008894B8,
 *            0x008894BC, 0x008894C0, 0x008894C4, 0x008894C8, 0x008894CC,
 *            0x008894D0, 0x008894D4, 0x008894D8, 0x008894DC, 0x008894E0,
 *            0x008894E4, 0x008894E8, 0x008894EC, 0x008894F0, 0x008894F4,
 *            0x008894F8, 0x008894FC, 0x00889500, 0x00889504, 0x00889508,
 *            0x0088950C, 0x00889510, 0x00889514, 0x00889518, 0x0088951C,
 *            0x00889520, 0x00889524, 0x00889528, 0x0088952C, 0x00889530,
 *            0x00889534, 0x00889538, 0x0088953C, 0x00889540, 0x00889544,
 *            0x00889548, 0x0088954C, 0x00889550, 0x00889554, 0x00889558,
 *            0x0088955C, 0x00889560, 0x00889564, 0x00889568, 0x0088956C,
 *            0x00889570, 0x00889574, 0x00889578, 0x0088957C, 0x00889580,
 *            0x00889584, 0x00889588, 0x0088958C, 0x00889590, 0x00889594,
 *            0x00889598, 0x0088959C, 0x008895A0, 0x008895A4, 0x008895A8,
 *            0x008895AC, 0x008895B0, 0x008895B4, 0x008895B8, 0x008895BC,
 *            0x008895C0, 0x008895C4, 0x008895C8, 0x008895CC, 0x008895D0,
 *            0x008895D4, 0x008895D8, 0x008895DC, 0x008895E0, 0x008895E4,
 *            0x008895E8, 0x008895EC, 0x008895F0, 0x008895F4, 0x008895F8,
 *            0x008895FC, 0x00889600, 0x00889604, 0x00889608, 0x0088960C,
 *            0x00889610, 0x00889614, 0x00889618, 0x0088961C, 0x00889620,
 *            0x00889624, 0x00889628, 0x0088962C, 0x00889630, 0x00889634,
 *            0x00889638, 0x0088963C, 0x00889640, 0x00889644, 0x00889648,
 *            0x0088964C, 0x00889650, 0x00889654, 0x00889658, 0x0088965C,
 *            0x00889660, 0x00889664, 0x00889668, 0x0088966C, 0x00889670,
 *            0x00889674, 0x00889678, 0x0088967C, 0x00889680, 0x00889684,
 *            0x00889688, 0x0088968C, 0x00889690, 0x00889694, 0x00889698,
 *            0x0088969C, 0x008896A0, 0x008896A4, 0x008896A8, 0x008896AC,
 *            0x008896B0, 0x008896B4, 0x008896B8, 0x008896BC, 0x008896C0,
 *            0x008896C4, 0x008896C8, 0x008896CC, 0x008896D0, 0x008896D4,
 *            0x008896D8, 0x008896DC, 0x008896E0, 0x008896E4, 0x008896E8,
 *            0x008896EC, 0x008896F0, 0x008896F4, 0x008896F8, 0x008896FC,
 *            0x00889700, 0x00889704, 0x00889708, 0x0088970C, 0x00889710,
 *            0x00889714, 0x00889718, 0x0088971C, 0x00889720, 0x00889724,
 *            0x00889728, 0x0088972C, 0x00889730, 0x00889734, 0x00889738,
 *            0x0088973C, 0x00889740, 0x00889744, 0x00889748, 0x0088974C,
 *            0x00889750, 0x00889754, 0x00889758, 0x0088975C, 0x00889760,
 *            0x00889764, 0x00889768, 0x0088976C, 0x00889770, 0x00889774,
 *            0x00889778, 0x0088977C, 0x00889780, 0x00889784, 0x00889788,
 *            0x0088978C, 0x00889790, 0x00889794, 0x00889798, 0x0088979C,
 *            0x008897A0, 0x008897A4, 0x008897A8, 0x008897AC, 0x008897B0,
 *            0x008897B4, 0x008897B8, 0x008897BC, 0x008897C0, 0x008897C4,
 *            0x008897C8, 0x008897CC, 0x008897D0, 0x008897D4, 0x008897D8,
 *            0x008897DC (disc)
 * Global   : `g_10060078`, at 0x10060078 (disc)
 * Function : `sub_2B748`, at 0x0002B748 (disc), its descriptor at 0x0085A460
 * Function : `sub_2B7F0`, at 0x0002B7F0 (disc), its descriptor at 0x0085A468
 * Function : `sub_2B880`, at 0x0002B880 (disc), its descriptor at 0x0085A470
 * Function : `sub_2B990`, at 0x0002B990 (disc), its descriptor at 0x0085A478
 * Function : `sub_2BA38`, at 0x0002BA38 (disc), its descriptor at 0x0085A480
 * Function : `sub_2BAC8`, at 0x0002BAC8 (disc), its descriptor at 0x0085A488
 * Function : `sub_2BB58`, at 0x0002BB58 (disc), its descriptor at 0x0085A490
 * Function : `sub_2BBE8`, at 0x0002BBE8 (disc), its descriptor at 0x0085A498
 * Function : `sub_2BC90`, at 0x0002BC90 (disc), its descriptor at 0x0085A4A0
 * Function : `sub_2BD48`, at 0x0002BD48 (disc), its descriptor at 0x0085A4A8
 * Function : `sub_2BE00`, at 0x0002BE00 (disc), its descriptor at 0x0085A4B0
 * Function : `sub_2BEA8`, at 0x0002BEA8 (disc), its descriptor at 0x0085A4B8
 * Function : `sub_2BF60`, at 0x0002BF60 (disc), its descriptor at 0x0085A4C0
 * Function : `sub_2C008`, at 0x0002C008 (disc), its descriptor at 0x0085A4C8
 * Function : `sub_2C0B0`, at 0x0002C0B0 (disc), its descriptor at 0x0085A4D0
 * Function : `sub_2C158`, at 0x0002C158 (disc), its descriptor at 0x0085A4D8
 * Function : `sub_2C210`, at 0x0002C210 (disc), its descriptor at 0x0085A4E0
 * Function : `sub_2C2B8`, at 0x0002C2B8 (disc), its descriptor at 0x0085A4E8
 * Function : `sub_2C370`, at 0x0002C370 (disc), its descriptor at 0x0085A4F0
 * Function : `sub_2C418`, at 0x0002C418 (disc), its descriptor at 0x0085A4F8
 * Function : `sub_2C4D8`, at 0x0002C4D8 (disc), its descriptor at 0x0085A500
 * Function : `sub_2C5B8`, at 0x0002C5B8 (disc), its descriptor at 0x0085A508
 * Function : `sub_2C670`, at 0x0002C670 (disc), its descriptor at 0x0085A510
 * Function : `sub_2C718`, at 0x0002C718 (disc), its descriptor at 0x0085A518
 * Function : `sub_2C7C0`, at 0x0002C7C0 (disc), its descriptor at 0x0085A520
 * Function : `sub_2C878`, at 0x0002C878 (disc), its descriptor at 0x0085A528
 * Function : `sub_2C920`, at 0x0002C920 (disc), its descriptor at 0x0085A530
 * Function : `sub_2C9D8`, at 0x0002C9D8 (disc), its descriptor at 0x0085A538
 * Function : `sub_2CA80`, at 0x0002CA80 (disc), its descriptor at 0x0085A540
 * Function : `sub_2CB38`, at 0x0002CB38 (disc), its descriptor at 0x0085A548
 * Function : `sub_2CBE0`, at 0x0002CBE0 (disc), its descriptor at 0x0085A550
 * Function : `sub_2CC98`, at 0x0002CC98 (disc), its descriptor at 0x0085A558
 * Function : `sub_2CD40`, at 0x0002CD40 (disc), its descriptor at 0x0085A560
 * Function : `sub_2CDE8`, at 0x0002CDE8 (disc), its descriptor at 0x0085A568
 * Function : `sub_2CE90`, at 0x0002CE90 (disc), its descriptor at 0x0085A570
 * Function : `sub_2CF38`, at 0x0002CF38 (disc), its descriptor at 0x0085A578
 * Function : `sub_2CFE0`, at 0x0002CFE0 (disc), its descriptor at 0x0085A580
 * Function : `sub_2D088`, at 0x0002D088 (disc), its descriptor at 0x0085A588
 * Function : `sub_2D130`, at 0x0002D130 (disc), its descriptor at 0x0085A590
 * Function : `sub_2D260`, at 0x0002D260 (disc), its descriptor at 0x0085A598
 * Function : `sub_2D378`, at 0x0002D378 (disc), its descriptor at 0x0085A5A0
 * Function : `sub_2D488`, at 0x0002D488 (disc), its descriptor at 0x0085A5A8
 * Function : `sub_2D598`, at 0x0002D598 (disc), its descriptor at 0x0085A5B0
 * Function : `sub_2D6A8`, at 0x0002D6A8 (disc), its descriptor at 0x0085A5B8
 * Function : `sub_2D780`, at 0x0002D780 (disc), its descriptor at 0x0085A5C0
 * Function : `sub_2D858`, at 0x0002D858 (disc), its descriptor at 0x0085A5C8
 * Function : `sub_2D930`, at 0x0002D930 (disc), its descriptor at 0x0085A5D0
 * Function : `sub_2DA10`, at 0x0002DA10 (disc), its descriptor at 0x0085A5D8
 * Function : `sub_2DAE8`, at 0x0002DAE8 (disc), its descriptor at 0x0085A5E0
 * Function : `sub_2DBC0`, at 0x0002DBC0 (disc), its descriptor at 0x0085A5E8
 * Function : `sub_2DC80`, at 0x0002DC80 (disc), its descriptor at 0x0085A5F0
 * Function : `sub_2DD60`, at 0x0002DD60 (disc), its descriptor at 0x0085A5F8
 * Function : `sub_2DE40`, at 0x0002DE40 (disc), its descriptor at 0x0085A600
 * Function : `sub_2DEF0`, at 0x0002DEF0 (disc), its descriptor at 0x0085A608
 * Function : `sub_2DFB8`, at 0x0002DFB8 (disc), its descriptor at 0x0085A610
 * Function : `sub_2E078`, at 0x0002E078 (disc), its descriptor at 0x0085A618
 * Function : `sub_2E150`, at 0x0002E150 (disc), its descriptor at 0x0085A620
 * Function : `sub_2E230`, at 0x0002E230 (disc), its descriptor at 0x0085A628
 * Function : `sub_2E348`, at 0x0002E348 (disc), its descriptor at 0x0085A630
 * Function : `sub_2E448`, at 0x0002E448 (disc), its descriptor at 0x0085A638
 * Function : `sub_2E5A8`, at 0x0002E5A8 (disc), its descriptor at 0x0085A640
 * Function : `sub_2E6D0`, at 0x0002E6D0 (disc), its descriptor at 0x0085A648
 * Function : `sub_2E7F8`, at 0x0002E7F8 (disc), its descriptor at 0x0085A650
 * Function : `sub_2E920`, at 0x0002E920 (disc), its descriptor at 0x0085A658
 * Function : `sub_2EA30`, at 0x0002EA30 (disc), its descriptor at 0x0085A660
 * Function : `sub_2EB10`, at 0x0002EB10 (disc), its descriptor at 0x0085A668
 * Function : `sub_2EC38`, at 0x0002EC38 (disc), its descriptor at 0x0085A670
 * Function : `sub_2ED68`, at 0x0002ED68 (disc), its descriptor at 0x0085A678
 * Function : `sub_2EE78`, at 0x0002EE78 (disc), its descriptor at 0x0085A680
 * Function : `sub_2EF50`, at 0x0002EF50 (disc), its descriptor at 0x0085A688
 * Function : `sub_2F028`, at 0x0002F028 (disc), its descriptor at 0x0085A690
 * Function : `sub_2F108`, at 0x0002F108 (disc), its descriptor at 0x0085A698
 * Function : `sub_2F220`, at 0x0002F220 (disc), its descriptor at 0x0085A6A0
 * Function : `sub_2F330`, at 0x0002F330 (disc), its descriptor at 0x0085A6A8
 * Function : `sub_2F408`, at 0x0002F408 (disc), its descriptor at 0x0085A6B0
 * Function : `sub_2F4E8`, at 0x0002F4E8 (disc), its descriptor at 0x0085A6B8
 * Function : `sub_2F5C0`, at 0x0002F5C0 (disc), its descriptor at 0x0085A6C0
 * Function : `sub_2F698`, at 0x0002F698 (disc), its descriptor at 0x0085A6C8
 * Function : `sub_2F7A8`, at 0x0002F7A8 (disc), its descriptor at 0x0085A6D0
 * Function : `sub_2F880`, at 0x0002F880 (disc), its descriptor at 0x0085A6D8
 * Function : `sub_2F958`, at 0x0002F958 (disc), its descriptor at 0x0085A6E0
 * Function : `sub_2FA30`, at 0x0002FA30 (disc), its descriptor at 0x0085A6E8
 * Function : `sub_2FAE8`, at 0x0002FAE8 (disc), its descriptor at 0x0085A6F0
 * Function : `sub_2FBA0`, at 0x0002FBA0 (disc), its descriptor at 0x0085A6F8
 * Function : `sub_2FC58`, at 0x0002FC58 (disc), its descriptor at 0x0085A700
 * Function : `sub_2FD10`, at 0x0002FD10 (disc), its descriptor at 0x0085A708
 * Function : `sub_2FDE8`, at 0x0002FDE8 (disc), its descriptor at 0x0085A710
 * Function : `sub_2FEC0`, at 0x0002FEC0 (disc), its descriptor at 0x0085A718
 * Function : `sub_2FF98`, at 0x0002FF98 (disc), its descriptor at 0x0085A720
 * Function : `sub_300A8`, at 0x000300A8 (disc), its descriptor at 0x0085A728
 * Function : `sub_30180`, at 0x00030180 (disc), its descriptor at 0x0085A730
 * Function : `sub_30258`, at 0x00030258 (disc), its descriptor at 0x0085A738
 * Function : `sub_30330`, at 0x00030330 (disc), its descriptor at 0x0085A740
 * Function : `sub_30408`, at 0x00030408 (disc), its descriptor at 0x0085A748
 * Function : `sub_304E0`, at 0x000304E0 (disc), its descriptor at 0x0085A750
 * Function : `sub_305B8`, at 0x000305B8 (disc), its descriptor at 0x0085A758
 * Function : `sub_30690`, at 0x00030690 (disc), its descriptor at 0x0085A760
 * Function : `sub_30768`, at 0x00030768 (disc), its descriptor at 0x0085A768
 * Function : `sub_30840`, at 0x00030840 (disc), its descriptor at 0x0085A770
 * Function : `sub_308F8`, at 0x000308F8 (disc), its descriptor at 0x0085A778
 * Function : `sub_309D8`, at 0x000309D8 (disc), its descriptor at 0x0085A780
 * Function : `sub_30AE8`, at 0x00030AE8 (disc), its descriptor at 0x0085A788
 * Function : `sub_30BF8`, at 0x00030BF8 (disc), its descriptor at 0x0085A790
 * Function : `sub_30D20`, at 0x00030D20 (disc), its descriptor at 0x0085A798
 * Function : `sub_30E48`, at 0x00030E48 (disc), its descriptor at 0x0085A7A0
 * Function : `sub_30F70`, at 0x00030F70 (disc), its descriptor at 0x0085A7A8
 * Function : `sub_31098`, at 0x00031098 (disc), its descriptor at 0x0085A7B0
 * Function : `sub_311C0`, at 0x000311C0 (disc), its descriptor at 0x0085A7B8
 * Function : `sub_312D0`, at 0x000312D0 (disc), its descriptor at 0x0085A7C0
 * Function : `sub_31360`, at 0x00031360 (disc), its descriptor at 0x0085A7C8
 * Function : `sub_31408`, at 0x00031408 (disc), its descriptor at 0x0085A7D0
 * Function : `sub_314E8`, at 0x000314E8 (disc), its descriptor at 0x0085A7D8
 * Function : `sub_315A8`, at 0x000315A8 (disc), its descriptor at 0x0085A7E0
 * Function : `sub_316B8`, at 0x000316B8 (disc), its descriptor at 0x0085A7E8
 * Function : `sub_317C8`, at 0x000317C8 (disc), its descriptor at 0x0085A7F0
 * Function : `sub_318D8`, at 0x000318D8 (disc), its descriptor at 0x0085A7F8
 * Function : `sub_319B0`, at 0x000319B0 (disc), its descriptor at 0x0085A800
 * Function : `sub_31AC0`, at 0x00031AC0 (disc), its descriptor at 0x0085A808
 * Function : `sub_31B98`, at 0x00031B98 (disc), its descriptor at 0x0085A810
 * Function : `sub_31C70`, at 0x00031C70 (disc), its descriptor at 0x0085A818
 * Function : `sub_31D48`, at 0x00031D48 (disc), its descriptor at 0x0085A820
 * Function : `sub_31E20`, at 0x00031E20 (disc), its descriptor at 0x0085A828
 * Function : `sub_31EF8`, at 0x00031EF8 (disc), its descriptor at 0x0085A830
 * Function : `sub_31FD8`, at 0x00031FD8 (disc), its descriptor at 0x0085A838
 * Function : `sub_32080`, at 0x00032080 (disc), its descriptor at 0x0085A840
 * Function : `sub_32158`, at 0x00032158 (disc), its descriptor at 0x0085A848
 * Function : `sub_32230`, at 0x00032230 (disc), its descriptor at 0x0085A850
 * Function : `sub_32308`, at 0x00032308 (disc), its descriptor at 0x0085A858
 * Function : `sub_32418`, at 0x00032418 (disc), its descriptor at 0x0085A860
 * Function : `sub_324F0`, at 0x000324F0 (disc), its descriptor at 0x0085A868
 * Function : `sub_325C8`, at 0x000325C8 (disc), its descriptor at 0x0085A870
 * Function : `sub_326A0`, at 0x000326A0 (disc), its descriptor at 0x0085A878
 * Function : `sub_327B0`, at 0x000327B0 (disc), its descriptor at 0x0085A880
 * Function : `sub_32888`, at 0x00032888 (disc), its descriptor at 0x0085A888
 * Function : `sub_32998`, at 0x00032998 (disc), its descriptor at 0x0085A890
 * Function : `sub_32A70`, at 0x00032A70 (disc), its descriptor at 0x0085A898
 * Function : `sub_32B48`, at 0x00032B48 (disc), its descriptor at 0x0085A8A0
 * Function : `sub_32C78`, at 0x00032C78 (disc), its descriptor at 0x0085A8A8
 * Function : `sub_32DA8`, at 0x00032DA8 (disc), its descriptor at 0x0085A8B0
 * Function : `sub_32ED8`, at 0x00032ED8 (disc), its descriptor at 0x0085A8B8
 * Function : `sub_33000`, at 0x00033000 (disc), its descriptor at 0x0085A8C0
 * Function : `sub_33140`, at 0x00033140 (disc), its descriptor at 0x0085A8C8
 * Function : `sub_332A0`, at 0x000332A0 (disc), its descriptor at 0x0085A8D0
 * Function : `sub_333D0`, at 0x000333D0 (disc), its descriptor at 0x0085A8D8
 * Function : `sub_33500`, at 0x00033500 (disc), its descriptor at 0x0085A8E0
 * Function : `sub_33610`, at 0x00033610 (disc), its descriptor at 0x0085A8E8
 * Function : `sub_336B8`, at 0x000336B8 (disc), its descriptor at 0x0085A8F0
 * Function : `sub_337D8`, at 0x000337D8 (disc), its descriptor at 0x0085A8F8
 * Function : `sub_338B0`, at 0x000338B0 (disc), its descriptor at 0x0085A900
 * Function : `sub_339C0`, at 0x000339C0 (disc), its descriptor at 0x0085A908
 * Function : `sub_33A98`, at 0x00033A98 (disc), its descriptor at 0x0085A910
 * Function : `sub_33BA8`, at 0x00033BA8 (disc), its descriptor at 0x0085A918
 * Function : `sub_33C80`, at 0x00033C80 (disc), its descriptor at 0x0085A920
 * Function : `sub_33D58`, at 0x00033D58 (disc), its descriptor at 0x0085A928
 * Function : `sub_33E68`, at 0x00033E68 (disc), its descriptor at 0x0085A930
 * Function : `sub_33F40`, at 0x00033F40 (disc), its descriptor at 0x0085A938
 * Function : `sub_34018`, at 0x00034018 (disc), its descriptor at 0x0085A940
 * Function : `sub_340F8`, at 0x000340F8 (disc), its descriptor at 0x0085A948
 * Function : `sub_34248`, at 0x00034248 (disc), its descriptor at 0x0085A950
 * Function : `sub_34358`, at 0x00034358 (disc), its descriptor at 0x0085A958
 * Function : `sub_34430`, at 0x00034430 (disc), its descriptor at 0x0085A960
 * Function : `sub_34508`, at 0x00034508 (disc), its descriptor at 0x0085A968
 * Function : `sub_345E0`, at 0x000345E0 (disc), its descriptor at 0x0085A970
 * Function : `sub_34698`, at 0x00034698 (disc), its descriptor at 0x0085A978
 * Function : `sub_34750`, at 0x00034750 (disc), its descriptor at 0x0085A980
 * Function : `sub_34828`, at 0x00034828 (disc), its descriptor at 0x0085A988
 * Function : `sub_34900`, at 0x00034900 (disc), its descriptor at 0x0085A990
 * Function : `sub_349D8`, at 0x000349D8 (disc), its descriptor at 0x0085A998
 * Function : `sub_34AB0`, at 0x00034AB0 (disc), its descriptor at 0x0085A9A0
 * Function : `sub_34B70`, at 0x00034B70 (disc), its descriptor at 0x0085A9A8
 * Function : `sub_34C50`, at 0x00034C50 (disc), its descriptor at 0x0085A9B0
 * Function : `sub_34D30`, at 0x00034D30 (disc), its descriptor at 0x0085A9B8
 * Function : `sub_34DC0`, at 0x00034DC0 (disc), its descriptor at 0x0085A9C0
 * Function : `sub_34E80`, at 0x00034E80 (disc), its descriptor at 0x0085A9C8
 * Function : `sub_34F58`, at 0x00034F58 (disc), its descriptor at 0x0085A9D0
 * Function : `sub_35018`, at 0x00035018 (disc), its descriptor at 0x0085A9D8
 * Function : `sub_350D0`, at 0x000350D0 (disc), its descriptor at 0x0085A9E0
 * Function : `sub_35188`, at 0x00035188 (disc), its descriptor at 0x0085A9E8
 * Function : `sub_35218`, at 0x00035218 (disc), its descriptor at 0x0085A9F0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_28440.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern char g_10060078[];
extern "C" void sub_2B748(void);
extern "C" void sub_2B7F0(void);
extern "C" void sub_2B880(void);
extern "C" void sub_2B990(void);
extern "C" void sub_2BA38(void);
extern "C" void sub_2BAC8(void);
extern "C" void sub_2BB58(void);
extern "C" void sub_2BBE8(void);
extern "C" void sub_2BC90(void);
extern "C" void sub_2BD48(void);
extern "C" void sub_2BE00(void);
extern "C" void sub_2BEA8(void);
extern "C" void sub_2BF60(void);
extern "C" void sub_2C008(void);
extern "C" void sub_2C0B0(void);
extern "C" void sub_2C158(void);
extern "C" void sub_2C210(void);
extern "C" void sub_2C2B8(void);
extern "C" void sub_2C370(void);
extern "C" void sub_2C418(void);
extern "C" void sub_2C4D8(void);
extern "C" void sub_2C5B8(void);
extern "C" void sub_2C670(void);
extern "C" void sub_2C718(void);
extern "C" void sub_2C7C0(void);
extern "C" void sub_2C878(void);
extern "C" void sub_2C920(void);
extern "C" void sub_2C9D8(void);
extern "C" void sub_2CA80(void);
extern "C" void sub_2CB38(void);
extern "C" void sub_2CBE0(void);
extern "C" void sub_2CC98(void);
extern "C" void sub_2CD40(void);
extern "C" void sub_2CDE8(void);
extern "C" void sub_2CE90(void);
extern "C" void sub_2CF38(void);
extern "C" void sub_2CFE0(void);
extern "C" void sub_2D088(void);
extern "C" void sub_2D130(void);
extern "C" void sub_2D260(void);
extern "C" void sub_2D378(void);
extern "C" void sub_2D488(void);
extern "C" void sub_2D598(void);
extern "C" void sub_2D6A8(void);
extern "C" void sub_2D780(void);
extern "C" void sub_2D858(void);
extern "C" void sub_2D930(void);
extern "C" void sub_2DA10(void);
extern "C" void sub_2DAE8(void);
extern "C" void sub_2DBC0(void);
extern "C" void sub_2DC80(void);
extern "C" void sub_2DD60(void);
extern "C" void sub_2DE40(void);
extern "C" void sub_2DEF0(void);
extern "C" void sub_2DFB8(void);
extern "C" void sub_2E078(void);
extern "C" void sub_2E150(void);
extern "C" void sub_2E230(void);
extern "C" void sub_2E348(void);
extern "C" void sub_2E448(void);
extern "C" void sub_2E5A8(void);
extern "C" void sub_2E6D0(void);
extern "C" void sub_2E7F8(void);
extern "C" void sub_2E920(void);
extern "C" void sub_2EA30(void);
extern "C" void sub_2EB10(void);
extern "C" void sub_2EC38(void);
extern "C" void sub_2ED68(void);
extern "C" void sub_2EE78(void);
extern "C" void sub_2EF50(void);
extern "C" void sub_2F028(void);
extern "C" void sub_2F108(void);
extern "C" void sub_2F220(void);
extern "C" void sub_2F330(void);
extern "C" void sub_2F408(void);
extern "C" void sub_2F4E8(void);
extern "C" void sub_2F5C0(void);
extern "C" void sub_2F698(void);
extern "C" void sub_2F7A8(void);
extern "C" void sub_2F880(void);
extern "C" void sub_2F958(void);
extern "C" void sub_2FA30(void);
extern "C" void sub_2FAE8(void);
extern "C" void sub_2FBA0(void);
extern "C" void sub_2FC58(void);
extern "C" void sub_2FD10(void);
extern "C" void sub_2FDE8(void);
extern "C" void sub_2FEC0(void);
extern "C" void sub_2FF98(void);
extern "C" void sub_300A8(void);
extern "C" void sub_30180(void);
extern "C" void sub_30258(void);
extern "C" void sub_30330(void);
extern "C" void sub_30408(void);
extern "C" void sub_304E0(void);
extern "C" void sub_305B8(void);
extern "C" void sub_30690(void);
extern "C" void sub_30768(void);
extern "C" void sub_30840(void);
extern "C" void sub_308F8(void);
extern "C" void sub_309D8(void);
extern "C" void sub_30AE8(void);
extern "C" void sub_30BF8(void);
extern "C" void sub_30D20(void);
extern "C" void sub_30E48(void);
extern "C" void sub_30F70(void);
extern "C" void sub_31098(void);
extern "C" void sub_311C0(void);
extern "C" void sub_312D0(void);
extern "C" void sub_31360(void);
extern "C" void sub_31408(void);
extern "C" void sub_314E8(void);
extern "C" void sub_315A8(void);
extern "C" void sub_316B8(void);
extern "C" void sub_317C8(void);
extern "C" void sub_318D8(void);
extern "C" void sub_319B0(void);
extern "C" void sub_31AC0(void);
extern "C" void sub_31B98(void);
extern "C" void sub_31C70(void);
extern "C" void sub_31D48(void);
extern "C" void sub_31E20(void);
extern "C" void sub_31EF8(void);
extern "C" void sub_31FD8(void);
extern "C" void sub_32080(void);
extern "C" void sub_32158(void);
extern "C" void sub_32230(void);
extern "C" void sub_32308(void);
extern "C" void sub_32418(void);
extern "C" void sub_324F0(void);
extern "C" void sub_325C8(void);
extern "C" void sub_326A0(void);
extern "C" void sub_327B0(void);
extern "C" void sub_32888(void);
extern "C" void sub_32998(void);
extern "C" void sub_32A70(void);
extern "C" void sub_32B48(void);
extern "C" void sub_32C78(void);
extern "C" void sub_32DA8(void);
extern "C" void sub_32ED8(void);
extern "C" void sub_33000(void);
extern "C" void sub_33140(void);
extern "C" void sub_332A0(void);
extern "C" void sub_333D0(void);
extern "C" void sub_33500(void);
extern "C" void sub_33610(void);
extern "C" void sub_336B8(void);
extern "C" void sub_337D8(void);
extern "C" void sub_338B0(void);
extern "C" void sub_339C0(void);
extern "C" void sub_33A98(void);
extern "C" void sub_33BA8(void);
extern "C" void sub_33C80(void);
extern "C" void sub_33D58(void);
extern "C" void sub_33E68(void);
extern "C" void sub_33F40(void);
extern "C" void sub_34018(void);
extern "C" void sub_340F8(void);
extern "C" void sub_34248(void);
extern "C" void sub_34358(void);
extern "C" void sub_34430(void);
extern "C" void sub_34508(void);
extern "C" void sub_345E0(void);
extern "C" void sub_34698(void);
extern "C" void sub_34750(void);
extern "C" void sub_34828(void);
extern "C" void sub_34900(void);
extern "C" void sub_349D8(void);
extern "C" void sub_34AB0(void);
extern "C" void sub_34B70(void);
extern "C" void sub_34C50(void);
extern "C" void sub_34D30(void);
extern "C" void sub_34DC0(void);
extern "C" void sub_34E80(void);
extern "C" void sub_34F58(void);
extern "C" void sub_35018(void);
extern "C" void sub_350D0(void);
extern "C" void sub_35188(void);
extern "C" void sub_35218(void);
extern "C" void sub_10FC0(void *, int);
extern "C" void sub_118A0(void *);
extern "C" void sub_12790(void *);
extern "C" void sub_12990(void *, char *, float);
extern "C" void sub_12A50(void *, int, int);
extern "C" void sub_12EC0(void *, char *, void (*)(void));
extern "C" int sub_14200(void *, char *, unsigned int, const char *);

extern "C" int sub_28440(void *p0)
{
    sub_118A0(p0);
    sub_12A50(p0, 0, 0);
    sub_10FC0(p0, 0);
    sub_12990(p0, "WPN_INVALID", -1.0f);
    sub_12990(p0, "WPN_WRENCH", 0.0f);
    sub_12990(p0, "WPN_COMBUSTER", 1.0f);
    sub_12990(p0, "WPN_GRENADE", 2.0f);
    sub_12990(p0, "WPN_RAVAGER", 3.0f);
    sub_12990(p0, "WPN_TORNADO", 4.0f);
    sub_12990(p0, "WPN_BUZZ_BLADES", 5.0f);
    sub_12990(p0, "WPN_PREDATOR", 6.0f);
    sub_12990(p0, "WPN_ALPHA_NOVA", 7.0f);
    sub_12990(p0, "WPN_FLAMETHROWER", 8.0f);
    sub_12990(p0, "WPN_GOOP_MINES", 9.0f);
    sub_12990(p0, "WPN_REAPER", 10.0f);
    sub_12990(p0, "WPN_ROCKET_LAUNCHER", 11.0f);
    sub_12990(p0, "WPN_ROBO_HIVE", 12.0f);
    sub_12990(p0, "WPN_MAG_NET", 13.0f);
    sub_12990(p0, "WPN_ENERGY_CLAWS", 14.0f);
    sub_12990(p0, "WPN_RYNO", 15.0f);
    sub_12990(p0, "WPN_ZURKON", 16.0f);
    sub_12990(p0, "WPN_CONFUSION_GAS", 17.0f);
    sub_12990(p0, "WPN_SLINKONATOR", 18.0f);
    sub_12990(p0, "WPN_GROOVITRON", 19.0f);
    sub_12990(p0, "WPN_MINI_LEECH", 20.0f);
    sub_12990(p0, "WPN_MAXI_LEECH", 21.0f);
    sub_12990(p0, "WPN_MORPH_BOMB", 22.0f);
    sub_12990(p0, "WPN_VISICOPTER", 23.0f);
    sub_12990(p0, "WPN_INFLATOPOD", 24.0f);
    sub_12990(p0, "WPN_SWINGSHOT", 25.0f);
    sub_12990(p0, "WPN_CUTTING_LASER", 26.0f);
    sub_12990(p0, "WPN_GELANATOR", 27.0f);
    sub_12990(p0, "WPN_ROBOWINGS", 28.0f);
    sub_12990(p0, "WPN_MAGCYCLE", 29.0f);
    sub_12990(p0, "WPN_PIRATEGUISE", 30.0f);
    sub_12990(p0, "WPN_DECRYPTOR", 31.0f);
    sub_12990(p0, "WPN_TYPE_COUNT", 32.0f);
    sub_12990(p0, "MOD_NONE", 0.0f);
    sub_12990(p0, "MOD_START", 1.0f);
    sub_12990(p0, "MOD_DAMAGE", 2.0f);
    sub_12990(p0, "MOD_ALT_DAMAGE", 3.0f);
    sub_12990(p0, "MOD_AOE", 4.0f);
    sub_12990(p0, "MOD_SPEED", 5.0f);
    sub_12990(p0, "MOD_RANGE", 6.0f);
    sub_12990(p0, "MOD_KNOCKBACK", 7.0f);
    sub_12990(p0, "MOD_AUTOAIM", 8.0f);
    sub_12990(p0, "MOD_AMMO", 9.0f);
    sub_12990(p0, "MOD_SPAWNCOUNT", 10.0f);
    sub_12990(p0, "MOD_SPAWNCHANCE", 11.0f);
    sub_12990(p0, "MOD_DURATION", 12.0f);
    sub_12990(p0, "MOD_MISC", 13.0f);
    sub_12990(p0, "MOD_BOLTS", 14.0f);
    sub_12990(p0, "MOD_MINERALS", 15.0f);
    sub_12990(p0, "MOD_SPECIAL", 16.0f);
    sub_12990(p0, "PAUSEMENU_NONE", 0.0f);
    sub_12990(p0, "PAUSEMENU_MAIN", 1.0f);
    sub_12990(p0, "PAUSEMENU_WEAPON_VENDOR", 2.0f);
    sub_12990(p0, "PAUSEMENU_ITEM_VENDOR", 3.0f);
    sub_12990(p0, "PAUSEMENU_ARMOR_VENDOR", 4.0f);
    sub_12990(p0, "PAUSEMENU_ARENA_CHALLENGE", 5.0f);
    sub_12990(p0, "PAUSEMENU_SPACE_COMBAT", 6.0f);
    sub_12990(p0, "PAUSEMENU_MOVIES", 7.0f);
    sub_12990(p0, "PAUSEMENU_NUM_SCREENS", 8.0f);
    sub_12990(p0, "LEVEL_METROPOLIS", 0.0f);
    sub_12990(p0, "LEVEL_COBALIA", 1.0f);
    sub_12990(p0, "LEVEL_STRATUS_CITY", 2.0f);
    sub_12990(p0, "LEVEL_FASTOON", 3.0f);
    sub_12990(p0, "LEVEL_SPACE_COMBAT_I", 4.0f);
    sub_12990(p0, "LEVEL_IMPERIAL_FIGHT_FEST", 5.0f);
    sub_12990(p0, "LEVEL_APOGEE_SPACE_STATION", 6.0f);
    sub_12990(p0, "LEVEL_PIRATE_BASE", 7.0f);
    sub_12990(p0, "LEVEL_SPACE_COMBAT_II", 8.0f);
    sub_12990(p0, "LEVEL_RYKAN_V", 9.0f);
    sub_12990(p0, "LEVEL_SARGASSO", 10.0f);
    sub_12990(p0, "LEVEL_IRIS", 11.0f);
    sub_12990(p0, "LEVEL_ZORDOOM_PRISON", 12.0f);
    sub_12990(p0, "LEVEL_SPACE_COMBAT_III", 13.0f);
    sub_12990(p0, "LEVEL_KERCHU_CITY", 14.0f);
    sub_12990(p0, "LEVEL_SLAGS_FLEET", 15.0f);
    sub_12990(p0, "LEVEL_CRAGMITE_RUINS", 16.0f);
    sub_12990(p0, "LEVEL_MERIDIAN_CITY", 17.0f);
    sub_12990(p0, "LEVEL_FASTOON_II", 18.0f);
    sub_12990(p0, "LEVEL_COUNT", 19.0f);
    sub_12990(p0, "ARMOR_NONE", 0.0f);
    sub_12990(p0, "ARMOR_DURAFIBER", 1.0f);
    sub_12990(p0, "ARMOR_HYPERPLATE", 2.0f);
    sub_12990(p0, "ARMOR_TETRAMESH", 3.0f);
    sub_12990(p0, "ARMOR_QUANTONIUM", 4.0f);
    sub_12990(p0, "ARMOR_TYPE_COUNT", 5.0f);
    sub_12990(p0, "OBJ_HELI_PACK", 0.0f);
    sub_12990(p0, "OBJ_THRUSTER_PACK", 1.0f);
    sub_12990(p0, "OBJ_HYDRO_PACK", 2.0f);
    sub_12990(p0, "OBJ_GRIND_BOOTS", 3.0f);
    sub_12990(p0, "OBJ_GRAVITY_BOOTS", 4.0f);
    sub_12990(p0, "OBJ_CHARGE_BOOTS", 5.0f);
    sub_12990(p0, "OBJ_TREASURE_MAPPER", 6.0f);
    sub_12990(p0, "OBJ_BOX_BASHER", 7.0f);
    sub_12990(p0, "OBJ_ARMOR_MAGNETIZER", 8.0f);
    sub_12990(p0, "OBJ_O2_MASK", 9.0f);
    sub_12990(p0, "OBJ_QWARK_INFO_BOT", 10.0f);
    sub_12990(p0, "OBJ_GOLDEN_GROOVITRON", 11.0f);
    sub_12990(p0, "OBJ_VERDIGRIS_UPGRADE", 12.0f);
    sub_12990(p0, "OBJ_PRAXUS_UPGRADE", 13.0f);
    sub_12990(p0, "OBJ_HEXAGONAL_WASHER", 14.0f);
    sub_12990(p0, "OBJ_STATUES", 15.0f);
    sub_12990(p0, "OBJ_SOULS", 16.0f);
    sub_12990(p0, "OBJ_SHIP_PARTS", 17.0f);
    sub_12990(p0, "OBJ_TURRETS", 18.0f);
    sub_12990(p0, "OBJ_TIMER", 19.0f);
    sub_12990(p0, "OBJ_TIMER_DETONATOR", 20.0f);
    sub_12990(p0, "OBJ_TIMER_CLOCK", 21.0f);
    sub_12990(p0, "OBJ_ARENA_COUNT", 22.0f);
    sub_12990(p0, "OBJ_TYPE_COUNT", 23.0f);
    sub_12990(p0, "GLOBAL_FLAG_TEST", 0.0f);
    sub_12990(p0, "HERO_WRENCH_THROW", 1.0f);
    sub_12990(p0, "HERO_WRENCH_OVERHEAD", 2.0f);
    sub_12990(p0, "HERO_FIRED_WEAPON", 3.0f);
    sub_12990(p0, "HERO_CAMERA_ADJUST", 4.0f);
    sub_12990(p0, "HERO_CAMERA_CENTER", 5.0f);
    sub_12990(p0, "HERO_FIRST_PERSON", 6.0f);
    sub_12990(p0, "HERO_USED_QUICK_SELECT", 7.0f);
    sub_12990(p0, "HERO_FAILED_GRIND_TRANSFER", 8.0f);
    sub_12990(p0, "HERO_FAILED_GRIND_JUMP", 9.0f);
    sub_12990(p0, "HERO_HAS_TWO_ITEMS", 10.0f);
    sub_12990(p0, "HERO_USED_ZIPLINE", 11.0f);
    sub_12990(p0, "HERO_USED_APHELION", 12.0f);
    sub_12990(p0, "HERO_HIT_SHIELD", 13.0f);
    sub_12990(p0, "HERO_STRAFED", 14.0f);
    sub_12990(p0, "HERO_HIT_ELECTRIC_IMMUNE", 15.0f);
    sub_12990(p0, "HERO_USED_VISICOPTER", 16.0f);
    sub_12990(p0, "HERO_USED_MAP", 17.0f);
    sub_12990(p0, "HERO_GEL_JUMPED", 18.0f);
    sub_12990(p0, "HERO_SAW_OPTIONS_MENU", 19.0f);
    sub_12990(p0, "HERO_SAW_CONTROL_MENU", 20.0f);
    sub_12990(p0, "HERO_GEO_LASER_HIT_3", 21.0f);
    sub_12990(p0, "HERO_GEO_LASER_FAILED", 22.0f);
    sub_12990(p0, "HERO_GEL_NO_AMMO", 23.0f);
    sub_12990(p0, "DIA_SOUL_EXPLANATION", 24.0f);
    sub_12990(p0, "RYNO_AVAILABLE", 25.0f);
    sub_12990(p0, "RYNO_INTRO", 26.0f);
    sub_12990(p0, "RYNO_MESSAGE1", 27.0f);
    sub_12990(p0, "RYNO_MESSAGE2", 28.0f);
    sub_12990(p0, "RYNO_MESSAGE3", 29.0f);
    sub_12990(p0, "RYNO_MESSAGE4", 30.0f);
    sub_12990(p0, "RYNO_FULL_PLAN", 31.0f);
    sub_12990(p0, "RYNO_COMPLETE", 32.0f);
    sub_12990(p0, "RYNO_HAS1", 33.0f);
    sub_12990(p0, "RYNO_HAS4", 34.0f);
    sub_12990(p0, "RYNO_HAS7", 35.0f);
    sub_12990(p0, "RYNO_HAS10", 36.0f);
    sub_12990(p0, "RYNO_HAS13", 37.0f);
    sub_12990(p0, "LVL_METROPOLIS_GRINDRAIL_USED", 38.0f);
    sub_12990(p0, "LVL_COBALIA_BRIDGE_EXTENDED", 39.0f);
    sub_12990(p0, "LVL_COBALIA_GEL_FACTORY_ACTIVE", 40.0f);
    sub_12990(p0, "LVL_COBALIA_LEFT_LEVEL", 41.0f);
    sub_12990(p0, "LVL_COBALIA_LEVIATHAN_SOUL", 42.0f);
    sub_12990(p0, "LVL_COBALIA_ROCK_WALL", 43.0f);
    sub_12990(p0, "LVL_COBALIA_DIA_WHERE", 44.0f);
    sub_12990(p0, "LVL_COBALIA_DIA_TACHYON", 45.0f);
    sub_12990(p0, "LVL_COBALIA_LEV2_KILLED", 46.0f);
    sub_12990(p0, "LVL_COBALIA_LEV3_KILLED", 47.0f);
    sub_12990(p0, "LVL_COBALIA_EXPLORED", 48.0f);
    sub_12990(p0, "LVL_COBALIA_QUICK_SELECT", 49.0f);
    sub_12990(p0, "LVL_COBALIA_TRADEPORT_INTRO", 50.0f);
    sub_12990(p0, "LVL_COBALIA_PLATFORM1", 51.0f);
    sub_12990(p0, "LVL_COBALIA_PLATFORM2", 52.0f);
    sub_12990(p0, "LVL_COBALIA_PLATFORM3", 53.0f);
    sub_12990(p0, "LVL_COBALIA_PLATFORM4", 54.0f);
    sub_12990(p0, "LVL_COBALIA_PLATFORM5", 55.0f);
    sub_12990(p0, "LVL_COBALIA_PLATFORM6", 56.0f);
    sub_12990(p0, "LVL_COBALIA_PLATFORM7", 57.0f);
    sub_12990(p0, "LVL_COBALIA_LEV_INTRO", 58.0f);
    sub_12990(p0, "LVL_COBALIA_ITEMS_INTRO", 59.0f);
    sub_12990(p0, "LVL_COBALIA_ITEMS_GOLDEN", 60.0f);
    sub_12990(p0, "LVL_COBALIA_STRATUS_OFFER", 61.0f);
    sub_12990(p0, "LVL_COBALIA_SMUGGLER_CONV", 62.0f);
    sub_12990(p0, "LVL_COBALIA_VENDOR_CONV", 63.0f);
    sub_12990(p0, "LVL_COBALIA_WATERFALL1", 64.0f);
    sub_12990(p0, "LVL_COBALIA_WATERFALL2", 65.0f);
    sub_12990(p0, "LVL_COBALIA_AIRLOCK1", 66.0f);
    sub_12990(p0, "LVL_COBALIA_SINGLE", 67.0f);
    sub_12990(p0, "LVL_COBALIA_DOUBLE", 68.0f);
    sub_12990(p0, "LVL_COBALIA_TRIPLE", 69.0f);
    sub_12990(p0, "LVL_COBALIA_STEPPING", 70.0f);
    sub_12990(p0, "LVL_COBALIA_AIRLOCK2", 71.0f);
    sub_12990(p0, "LVL_IFF_HAS_ENTERED_ARENA", 72.0f);
    sub_12990(p0, "LVL_IFF_HEARD_COMPLETE_ARENA", 73.0f);
    sub_12990(p0, "LVL_IFF_CHALLENGE_1_DONE", 74.0f);
    sub_12990(p0, "LVL_IFF_CHALLENGE_2_DONE", 75.0f);
    sub_12990(p0, "LVL_IFF_LEFT_AFTER_CRUSHTO", 76.0f);
    sub_12990(p0, "LVL_IFF_INFLATOPOD_DONE", 77.0f);
    sub_12990(p0, "LVL_IFF_GOT_STATUE_1", 78.0f);
    sub_12990(p0, "LVL_IFF_GOT_STATUE_2", 79.0f);
    sub_12990(p0, "LVL_IFF_GOT_STATUE_3", 80.0f);
    sub_12990(p0, "LVL_IFF_GOT_STATUE_4", 81.0f);
    sub_12990(p0, "LVL_IFF_GOT_STATUE_5", 82.0f);
    sub_12990(p0, "LVL_IFF_GOT_STATUE_6", 83.0f);
    sub_12990(p0, "LVL_IFF_GOT_ALL_STATUES", 84.0f);
    sub_12990(p0, "LVL_IFF_CKPT_IN_ARENA", 85.0f);
    sub_12990(p0, "LVL_IFF_LEAVING_INFO", 86.0f);
    sub_12990(p0, "LVL_IFF_SET_TO_RETURN_CHALLENGES", 87.0f);
    sub_12990(p0, "LVL_IFF_RETURN_CHALLENGE_9_DONE", 88.0f);
    sub_12990(p0, "LVL_IFF_RETURN_CHALLENGE_10_DONE", 89.0f);
    sub_12990(p0, "LVL_IFF_RETURN_CHALLENGE_11_DONE", 90.0f);
    sub_12990(p0, "LVL_IFF_RETURN_CHALLENGE_12_DONE", 91.0f);
    sub_12990(p0, "LVL_IFF_RETURN_CHALLENGE_13_DONE", 92.0f);
    sub_12990(p0, "LVL_IFF_RETURN_CHALLENGE_14_DONE", 93.0f);
    sub_12990(p0, "LVL_IFF_RETURN_CHALLENGE_15_DONE", 94.0f);
    sub_12990(p0, "LVL_IFF_SAW_CRUSHTO_CINE", 95.0f);
    sub_12990(p0, "LVL_IFF_SAW_ZORTHAN_CINE", 96.0f);
    sub_12990(p0, "LVL_IFF_ENTERED_ENEMY_SEG", 97.0f);
    sub_12990(p0, "LVL_IFF_USED_INFLATOPOD_PLATFORM", 98.0f);
    sub_12990(p0, "LVL_IFF_DECRYPTOR_FORCEFIELD_DONE", 99.0f);
    sub_12990(p0, "LVL_IFF_ARENA_THEME_1_PLAYED", 100.0f);
    sub_12990(p0, "LVL_IFF_ARENA_THEME_2_PLAYED", 101.0f);
    sub_12990(p0, "LVL_IFF_ARENA_THEME_3_PLAYED", 102.0f);
    sub_12990(p0, "LVL_IFF_ARENA_THEME_4_PLAYED", 103.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_LEFT_LEVEL", 104.0f);
    sub_12990(p0, "LVL_FAST_GETTING_PARTS", 105.0f);
    sub_12990(p0, "LVL_FAST_SHIP_FIXED", 106.0f);
    sub_12990(p0, "LVL_FAST_LEFT_LEVEL", 107.0f);
    sub_12990(p0, "LVL_FAST_RANDOM_QWARK_DONE", 108.0f);
    sub_12990(p0, "LVL_FAST_AUTO_NPC", 109.0f);
    sub_12990(p0, "LVL_FAST_KILL_HELP_1", 110.0f);
    sub_12990(p0, "LVL_FAST_KILL_HELP_2", 111.0f);
    sub_12990(p0, "LVL_FAST_KILL_HELP_3", 112.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_GONDOLA", 113.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_LEFT_LEVEL", 114.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_GEOPUZZLE1_DONE", 115.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_GEOPUZZLE2_DONE", 116.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_GEOPUZZLE3_DONE", 117.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_DESIGNER_CINEMA_1", 118.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_DESIGNER_CINEMA_2", 119.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_DESIGNER_CINEMA_3", 120.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_DESIGNER_CINEMA_4", 121.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_DESIGNER_CINEMA_5", 122.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_PIRATE_GAME_1", 123.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_PIRATE_GAME_2", 124.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_MINIBOSS_SPAWNED", 125.0f);
    sub_12990(p0, "LVL_PIRATE_BASE_STARTPOINT_VO", 126.0f);
    sub_12990(p0, "LVL_APOGEE_DIA_STATION", 127.0f);
    sub_12990(p0, "LVL_APOGEE_DIA_LOMBAX", 128.0f);
    sub_12990(p0, "LVL_APOGEE_DIA_WAR", 129.0f);
    sub_12990(p0, "LVL_APOGEE_DIA_CRAGMITE", 130.0f);
    sub_12990(p0, "LVL_APOGEE_DIA_KILL", 131.0f);
    sub_12990(p0, "LVL_APOGEE_DIA_PARROT", 132.0f);
    sub_12990(p0, "LVL_APOGEE_SOUL_COUNTER", 133.0f);
    sub_12990(p0, "LVL_APOGEE_SEG2_UNLOCKED", 134.0f);
    sub_12990(p0, "LVL_APOGEE_GEOPUZZLE_DONE", 135.0f);
    sub_12990(p0, "LVL_APOGEE_SHUTTLE_USED", 136.0f);
    sub_12990(p0, "LVL_APOGEE_SHUTTLE_POS", 137.0f);
    sub_12990(p0, "LVL_APOGEE_LEVS_DEAD", 138.0f);
    sub_12990(p0, "LVL_APOGEE_BIG_ROOM_CP", 139.0f);
    sub_12990(p0, "LVL_RYKANV_STARTED_RYKANV", 140.0f);
    sub_12990(p0, "LVL_RYKANV_SKYDIVE_DONE", 141.0f);
    sub_12990(p0, "LVL_RYKANV_MISSION_1_DONE", 142.0f);
    sub_12990(p0, "LVL_RYKANV_MISSION_2_DONE", 143.0f);
    sub_12990(p0, "LVL_RYKANV_BASE_TURRETS_DEAD", 144.0f);
    sub_12990(p0, "LVL_RYKANV_HAVE_ENTERED_TRADEPORT", 145.0f);
    sub_12990(p0, "LVL_RYKANV_CAVE_FACILITY_CINE", 146.0f);
    sub_12990(p0, "LVL_RYKANV_IN_TRADEPORT_SEG", 147.0f);
    sub_12990(p0, "LVL_RYKANV_IN_MAGCYCLE_SEG", 148.0f);
    sub_12990(p0, "LVL_RYKANV_MAGCYCLE_CHKPT_1", 149.0f);
    sub_12990(p0, "LVL_RYKANV_MAGCYCLE_CHKPT_2", 150.0f);
    sub_12990(p0, "LVL_RYKANV_IN_CAVE_FACILITY_SEG", 151.0f);
    sub_12990(p0, "LVL_RYKANV_GOT_MAGCYCLE", 152.0f);
    sub_12990(p0, "LVL_RYKANV_SAW_MAGCYCLE_EQUIP", 153.0f);
    sub_12990(p0, "LVL_RYKANV_HAVE_ENTERED_MAGCYCLE", 154.0f);
    sub_12990(p0, "LVL_SARGASSO_BRIDGE_EXTEND", 155.0f);
    sub_12990(p0, "LVL_ZORDOOM_INTRO", 156.0f);
    sub_12990(p0, "LVL_ZORDOOM_BREAKOUT", 157.0f);
    sub_12990(p0, "LVL_ZORDOOM_RESCUED_TAL", 158.0f);
    sub_12990(p0, "LVL_ZORDOOM_DECRYPTOR_GRINDRAIL_DONE", 159.0f);
    sub_12990(p0, "LVL_ZORDOOM_DECRYPTOR_BRIDGE_DONE", 160.0f);
    sub_12990(p0, "LVL_ZORDOOM_DECRYPTOR_CELL_ELEV_DONE", 161.0f);
    sub_12990(p0, "LVL_ZORDOOM_DECRYPTOR_TRAPDOOR_DONE", 162.0f);
    sub_12990(p0, "LVL_ZORDOOM_DECRYPTOR_FREE_TAL_DONE", 163.0f);
    sub_12990(p0, "LVL_ZORDOOM_BREAKOUT_COMPLETE", 164.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_INTRO", 165.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_MIDWAY_MOVIE", 166.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_SKYDIVE_DONE", 167.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_MISSION_1_DONE", 168.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_MISSION_2_DONE", 169.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_MISSION_3_DONE", 170.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_GUN1_DESTROYED", 171.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_GUN2_DESTROYED", 172.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_GUN3_DESTROYED", 173.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_GUN4_DESTROYED", 174.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_GUN5_DESTROYED", 175.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_TAL_INTRO_CINE", 176.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_BUTTONDOOR_DONE", 177.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_DECRYPTOR_DONE", 178.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_BOLTCRANK_DONE", 179.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_EMD_ENEMY_SEG", 180.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_BOSS_1", 181.0f);
    sub_12990(p0, "LVL_FASTOON_RETURN_BOSS_2", 182.0f);
    sub_12990(p0, "MOVIE_METROPOLIS_INTRO", 183.0f);
    sub_12990(p0, "MOVIE_METROPOLIS_DEFENSE", 184.0f);
    sub_12990(p0, "MOVIE_METROPOLIS_TACHYON", 185.0f);
    sub_12990(p0, "MOVIE_COBALIA_INTRO", 186.0f);
    sub_12990(p0, "MOVIE_COBALIA_SMUGGLER", 187.0f);
    sub_12990(p0, "MOVIE_STRATUS_CITY_INTRO", 188.0f);
    sub_12990(p0, "MOVIE_STRATUS_CITY_SWIMMING", 189.0f);
    sub_12990(p0, "MOVIE_STRATUS_CITY_TRAVERSAL", 190.0f);
    sub_12990(p0, "MOVIE_APOGEE_CLANK_UPGRADE", 191.0f);
    sub_12990(p0, "MOVIE_APOGEE_TALWYN", 192.0f);
    sub_12990(p0, "MOVIE_APOGEE_SMUGGLER", 193.0f);
    sub_12990(p0, "MOVIE_PIRATE_BASE_MAPROOM", 194.0f);
    sub_12990(p0, "MOVIE_PIRATE_BASE_END", 195.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_SKYDIVE_COMPLETED", 196.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_ZONI_CHALLENGE_COMPLETED", 197.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_KILL_HELP_1", 198.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_KILL_HELP_2", 199.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_KILL_HELP_3", 200.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_KILL_HELP_4", 201.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_KILL_HELP_5", 202.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_KILL_HELP_6", 203.0f);
    sub_12990(p0, "LVL_STRATUS_CITY_BRIDGE_BLOWN", 204.0f);
    sub_12990(p0, "LVL_CRAGRUINS_SKYDIVE_DONE", 205.0f);
    sub_12990(p0, "LVL_CRAGRUINS_MISSION_1_DONE", 206.0f);
    sub_12990(p0, "LVL_CRAGRUINS_MISSION_2_DONE", 207.0f);
    sub_12990(p0, "LVL_CRAGRUINS_MISSION_3_DONE", 208.0f);
    sub_12990(p0, "LVL_CRAGRUINS_CLANK_DONE", 209.0f);
    sub_12990(p0, "LVL_CRAGRUINS_TRAVERSAL_CHKPT_1", 210.0f);
    sub_12990(p0, "LVL_CRAGRUINS_TRAVERSAL_DONE", 211.0f);
    sub_12990(p0, "LVL_MERIDIAN_OPENING_CINE_DONE", 212.0f);
    sub_12990(p0, "LVL_MERIDIAN_ENEMY_CHKPT_1", 213.0f);
    sub_12990(p0, "LVL_MERIDIAN_ENEMY_DONE", 214.0f);
    sub_12990(p0, "LVL_MERIDIAN_MAGCYCLE_CHKPT_1", 215.0f);
    sub_12990(p0, "LVL_MERIDIAN_MAGCYCLE_DONE", 216.0f);
    sub_12990(p0, "LVL_MERIDIAN_ROBOWING_FORWARD_DONE", 217.0f);
    sub_12990(p0, "LVL_MERIDIAN_ROBOWING_BATTLE_DONE", 218.0f);
    sub_12990(p0, "LVL_MERIDIAN_ROBOWING_DONE", 219.0f);
    sub_12990(p0, "LVL_MERIDIAN_DC_DONE", 220.0f);
    sub_12990(p0, "LVL_FASTOON_SHIP_PART_1", 221.0f);
    sub_12990(p0, "LVL_FASTOON_SHIP_PART_2", 222.0f);
    sub_12990(p0, "LVL_FASTOON_SHIP_PART_3", 223.0f);
    sub_12990(p0, "LVL_FASTOON_SHIP_PART_4", 224.0f);
    sub_12990(p0, "LVL_FASTOON_SHIP_PART_5", 225.0f);
    sub_12990(p0, "LVL_FASTOON_SHIP_PART_6", 226.0f);
    sub_12990(p0, "LVL_IRIS_PIRATE_GAME_1", 227.0f);
    sub_12990(p0, "LVL_IRIS_PIRATE_GAME_2", 228.0f);
    sub_12990(p0, "LVL_IRIS_PIRATE_GAME_3", 229.0f);
    sub_12990(p0, "LVL_IRIS_PIRATE_GAME_4", 230.0f);
    sub_12990(p0, "LVL_IRIS_GEOLASER_DONE", 231.0f);
    sub_12990(p0, "LVL_IRIS_ICEBRIDGE_DESTROYED", 232.0f);
    sub_12990(p0, "LVL_IRIS_SEG2_UNLOCKED", 233.0f);
    sub_12990(p0, "LVL_IRIS_SEG3_UNLOCKED", 234.0f);
    sub_12990(p0, "LVL_IRIS_TAXI_UNLOCKED", 235.0f);
    sub_12990(p0, "LVL_IRIS_LOCKINROOM_COMPLETE", 236.0f);
    sub_12990(p0, "LVL_IRIS_CLANK_COMPLETE", 237.0f);
    sub_12990(p0, "LVL_IRIS_INTRO_CINEMA", 238.0f);
    sub_12990(p0, "LVL_IRIS_DESIGNER_CINEMA_1", 239.0f);
    sub_12990(p0, "LVL_IRIS_DESIGNER_CINEMA_2", 240.0f);
    sub_12990(p0, "LVL_IRIS_DESIGNER_CINEMA_3", 241.0f);
    sub_12990(p0, "LVL_IRIS_DESIGNER_CINEMA_4", 242.0f);
    sub_12990(p0, "LVL_IRIS_DESIGNER_CINEMA_5", 243.0f);
    sub_12990(p0, "LVL_SARGASSO_SOULS_COLLECTED", 244.0f);
    sub_12990(p0, "LVL_SARGASSO_ZONI_CHALLENGE_COMPLETED", 245.0f);
    sub_12990(p0, "LVL_SARGASSO_GOT_SMUGGLER_MINERALS", 246.0f);
    sub_12990(p0, "LVL_SARGASSO_DEC_1_DONE", 247.0f);
    sub_12990(p0, "LVL_SARGASSO_DEC_2_DONE", 248.0f);
    sub_12990(p0, "LVL_SARGASSO_DEC_3_DONE", 249.0f);
    sub_12990(p0, "LVL_SARGASSO_DEC_4_DONE", 250.0f);
    sub_12990(p0, "LVL_KERCHU_BOSS_DEAD", 251.0f);
    sub_12990(p0, "LVL_KERCHU_BOSS_SEEN", 252.0f);
    sub_12990(p0, "LVL_KERCHU_SEG1_DOORSBROKEN", 253.0f);
    sub_12990(p0, "LVL_KERCHU_OPENINGCAMERA_DONE", 254.0f);
    sub_12990(p0, "LVL_SLAG_PIRATEDOOR_1", 255.0f);
    sub_12990(p0, "LVL_SLAG_PIRATEDOOR_2", 256.0f);
    sub_12990(p0, "LVL_SLAG_PIRATEDOOR_3", 257.0f);
    sub_12990(p0, "LVL_SLAG_BOSS_DEFEATED", 258.0f);
    sub_12990(p0, "LVL_SLAG_DESIGNER_CINEMA_1", 259.0f);
    sub_12990(p0, "LVL_SLAG_DESIGNER_CINEMA_2", 260.0f);
    sub_12990(p0, "LVL_SLAG_DESIGNER_CINEMA_3", 261.0f);
    sub_12990(p0, "LVL_SLAG_DESIGNER_CINEMA_4", 262.0f);
    sub_12990(p0, "LVL_SLAG_DESIGNER_CINEMA_5", 263.0f);
    sub_12990(p0, "LVL_SLAG_CHECKPOINT", 264.0f);
    sub_12990(p0, "LVL_SLAG_ARENA_CHECKPOINT", 265.0f);
    sub_12990(p0, "LVL_SC1_COMPLETE", 266.0f);
    sub_12990(p0, "LVL_SC2_COMPLETE", 267.0f);
    sub_12990(p0, "LVL_SC3_COMPLETE", 268.0f);
    sub_12990(p0, "LVL_SC1_PLAYED_RUSTY_PETE_LINE", 269.0f);
    sub_12990(p0, "LVL_SC_PLAYED_APHELION_LINE", 270.0f);
    sub_12990(p0, "MEDIA_DAY_MODE", 271.0f);
    sub_12990(p0, "PIRATE_BASE_INFLATOPOD_DOOR_1", 272.0f);
    sub_12990(p0, "PIRATE_BASE_INFLATOPOD_DOOR_2", 273.0f);
    sub_12990(p0, "COMPLETED_1_GEOLASER", 274.0f);
    sub_12990(p0, "MAGNETIZER_ACQUIRED", 275.0f);
    sub_12990(p0, "MAPOMATIC_ACQUIRED", 276.0f);
    sub_12990(p0, "PIRATE_BASE_INFLATOPOD_GRINDRAIL", 277.0f);
    sub_12990(p0, "SC_PLAYED_BONUS_TARGET_MSG", 278.0f);
    sub_12990(p0, "LVL_IRIS_SHAMUS1_THEME", 279.0f);
    sub_12990(p0, "LVL_IRIS_SHAMUS2_THEME", 280.0f);
    sub_12990(p0, "LVL_IRIS_SHAMUS3_THEME", 281.0f);
    sub_12990(p0, "LVL_RYKANV_HEARD_OPENER", 282.0f);
    sub_12990(p0, "LVL_RYKANV_HEARD_MAGCYCLE", 283.0f);
    sub_12990(p0, "HERO_HAS_FIRED_IN_LOOK_MODE", 284.0f);
    sub_12990(p0, "BOXBASHER_ACQUIRED", 285.0f);
    sub_12990(p0, "GOLDENGROOVITRON_ACQUIRED", 286.0f);
    sub_12990(p0, "TREASURE_MAPPER_ACQUIRED", 287.0f);
    sub_12990(p0, "LVL_APOGEE_STATION_EXIT", 288.0f);
    sub_12990(p0, "LVL_APOGEE_EXTRA1", 289.0f);
    sub_12990(p0, "LVL_APOGEE_EXTRA2", 290.0f);
    sub_12990(p0, "LVL_FAST_CLANK_MOVIE_1_PLAYED", 291.0f);
    sub_12990(p0, "GLOBAL_FLAG_COUNT", 292.0f);
    sub_12990(p0, "SKIN_NONE", 0.0f);
    sub_12990(p0, "SKIN_DAN", 1.0f);
    sub_12990(p0, "SKIN_SNOWMAN", 2.0f);
    sub_12990(p0, "SKIN_CRAGMITE", 3.0f);
    sub_12990(p0, "SKIN_PETE", 4.0f);
    sub_12990(p0, "SKIN_CRONK", 5.0f);
    sub_12990(p0, "SKIN_ZEPHYR", 6.0f);
    sub_12990(p0, "SKIN_JAILBIRD", 7.0f);
    sub_12990(p0, "SKIN_FURIOSO", 8.0f);
    sub_12990(p0, "SKIN_TYPE_COUNT", 9.0f);
    sub_12990(p0, "BOOT_NORMAL", 0.0f);
    sub_12990(p0, "BOOT_GRIND", 1.0f);
    sub_12990(p0, "BOOT_GRAV", 2.0f);
    sub_12990(p0, "BOOT_CHARGE", 3.0f);
    sub_12990(p0, "BOOT_TYPE_COUNT", 4.0f);
    sub_12990(p0, "PACK_HELI", 0.0f);
    sub_12990(p0, "PACK_THRUSTER", 1.0f);
    sub_12990(p0, "PACK_HYDRO", 2.0f);
    sub_12990(p0, "PACK_WING", 3.0f);
    sub_12990(p0, "PACK_TYPE_COUNT", 4.0f);
    sub_12990(p0, "CHEAT_E3TRAILER", 0.0f);
    sub_12990(p0, "CHEAT_HERO_BIGHEAD", 1.0f);
    sub_12990(p0, "CHEAT_CONCEPT_CHAR", 2.0f);
    sub_12990(p0, "CHEAT_ENEMY_BIGHEAD", 3.0f);
    sub_12990(p0, "CHEAT_TRAILER01", 4.0f);
    sub_12990(p0, "CHEAT_DEV_COMMENTS", 5.0f);
    sub_12990(p0, "CHEAT_CONCEPT_ENV", 6.0f);
    sub_12990(p0, "CHEAT_WRENCH_REPLACE", 7.0f);
    sub_12990(p0, "CHEAT_HOW_TO_DRAW", 8.0f);
    sub_12990(p0, "CHEAT_JAMES_ZURKON", 9.0f);
    sub_12990(p0, "CHEAT_CONCEPT_WEAP", 10.0f);
    sub_12990(p0, "CHEAT_MIRROR_LEVEL", 11.0f);
    sub_12990(p0, "CHEAT_SCRIPTSCREEN", 12.0f);
    sub_12990(p0, "CHEAT_CONCEPT_PAINT", 13.0f);
    sub_12990(p0, "CHEAT_COUNT", 14.0f);
    sub_12990(p0, "BTN_SELECT_BUTTON", 0.0f);
    sub_12990(p0, "BTN_START_BUTTON", 1.0f);
    sub_12990(p0, "BTN_L1", 2.0f);
    sub_12990(p0, "BTN_L2", 3.0f);
    sub_12990(p0, "BTN_L3", 4.0f);
    sub_12990(p0, "BTN_R1", 5.0f);
    sub_12990(p0, "BTN_R2", 6.0f);
    sub_12990(p0, "BTN_R3", 7.0f);
    sub_12990(p0, "BTN_UP", 8.0f);
    sub_12990(p0, "BTN_RIGHT", 9.0f);
    sub_12990(p0, "BTN_DOWN", 10.0f);
    sub_12990(p0, "BTN_LEFT", 11.0f);
    sub_12990(p0, "BTN_LEFT_STICK", 12.0f);
    sub_12990(p0, "BTN_RIGHT_STICK", 13.0f);
    sub_12EC0(p0, "get_starting_screen", sub_35218);
    sub_12EC0(p0, "exit_pause_menu", sub_35188);
    sub_12EC0(p0, "call_pause_menu", sub_350D0);
    sub_12EC0(p0, "get_return_screen", sub_35018);
    sub_12EC0(p0, "play_dialog", sub_34F58);
    sub_12EC0(p0, "has_dialog_played", sub_34E80);
    sub_12EC0(p0, "clear_dialog_played", sub_34DC0);
    sub_12EC0(p0, "stop_dialog", sub_34D30);
    sub_12EC0(p0, "get_hero_bolts", sub_34C50);
    sub_12EC0(p0, "get_hero_minerals", sub_34B70);
    sub_12EC0(p0, "hero_request_equip", sub_34AB0);
    sub_12EC0(p0, "is_weapon", sub_349D8);
    sub_12EC0(p0, "is_gadget", sub_34900);
    sub_12EC0(p0, "is_device", sub_34828);
    sub_12EC0(p0, "check_flag", sub_34750);
    sub_12EC0(p0, "set_flag", sub_34698);
    sub_12EC0(p0, "clear_flag", sub_345E0);
    sub_12EC0(p0, "get_vendor_weapon_name", sub_34508);
    sub_12EC0(p0, "get_vendor_weapon_desc", sub_34430);
    sub_12EC0(p0, "get_ammo_name", sub_34358);
    sub_12EC0(p0, "get_weapon_cost", sub_34248);
    sub_12EC0(p0, "get_ammo_cost", sub_340F8);
    sub_12EC0(p0, "get_all_ammo_cost", sub_34018);
    sub_12EC0(p0, "is_weapon_owned", sub_33F40);
    sub_12EC0(p0, "is_weapon_available", sub_33E68);
    sub_12EC0(p0, "get_ammo_needed", sub_33D58);
    sub_12EC0(p0, "get_weapon_ammo", sub_33C80);
    sub_12EC0(p0, "get_weapon_max_ammo", sub_33BA8);
    sub_12EC0(p0, "get_weapon_level", sub_33A98);
    sub_12EC0(p0, "get_weapon_progress", sub_339C0);
    sub_12EC0(p0, "get_weapon_power", sub_338B0);
    sub_12EC0(p0, "purchase_weapon", sub_337D8);
    sub_12EC0(p0, "purchase_ammo", sub_336B8);
    sub_12EC0(p0, "purchase_all_ammo", sub_33610);
    sub_12EC0(p0, "get_num_mods", sub_33500);
    sub_12EC0(p0, "get_mod_name", sub_333D0);
    sub_12EC0(p0, "get_mod_desc", sub_332A0);
    sub_12EC0(p0, "get_mod_cost", sub_33140);
    sub_12EC0(p0, "get_mod_type", sub_33000);
    sub_12EC0(p0, "get_mod_value", sub_32ED8);
    sub_12EC0(p0, "is_mod_owned", sub_32DA8);
    sub_12EC0(p0, "is_mod_available", sub_32C78);
    sub_12EC0(p0, "purchase_mod", sub_32B48);
    sub_12EC0(p0, "get_item_name", sub_32A70);
    sub_12EC0(p0, "get_item_desc", sub_32998);
    sub_12EC0(p0, "get_item_cost", sub_32888);
    sub_12EC0(p0, "is_item_available", sub_327B0);
    sub_12EC0(p0, "get_num_items_purchasable", sub_326A0);
    sub_12EC0(p0, "purchase_item", sub_325C8);
    sub_12EC0(p0, "get_armor_name", sub_324F0);
    sub_12EC0(p0, "get_armor_desc", sub_32418);
    sub_12EC0(p0, "get_armor_cost", sub_32308);
    sub_12EC0(p0, "is_armor_owned", sub_32230);
    sub_12EC0(p0, "is_armor_available", sub_32158);
    sub_12EC0(p0, "purchase_armor", sub_32080);
    sub_12EC0(p0, "get_arena_name", sub_31FD8);
    sub_12EC0(p0, "get_num_challenges", sub_31EF8);
    sub_12EC0(p0, "get_challenge_name", sub_31E20);
    sub_12EC0(p0, "get_challenge_desc", sub_31D48);
    sub_12EC0(p0, "get_challenge_image", sub_31C70);
    sub_12EC0(p0, "get_challenge_time", sub_31B98);
    sub_12EC0(p0, "is_boss_challenge", sub_31AC0);
    sub_12EC0(p0, "get_challenge_weapon", sub_319B0);
    sub_12EC0(p0, "is_challenge_active", sub_318D8);
    sub_12EC0(p0, "get_challenge_bolt_reward", sub_317C8);
    sub_12EC0(p0, "get_challenge_weapon_reward", sub_316B8);
    sub_12EC0(p0, "get_times_challenge_completed", sub_315A8);
    sub_12EC0(p0, "select_challenge", sub_314E8);
    sub_12EC0(p0, "get_default_challenge", sub_31408);
    sub_12EC0(p0, "is_in_challenge", sub_31360);
    sub_12EC0(p0, "abort_challenge", sub_312D0);
    sub_12EC0(p0, "get_num_missions", sub_311C0);
    sub_12EC0(p0, "is_mission_complete", sub_31098);
    sub_12EC0(p0, "is_mission_optional", sub_30F70);
    sub_12EC0(p0, "is_mission_available", sub_30E48);
    sub_12EC0(p0, "get_mission_name", sub_30D20);
    sub_12EC0(p0, "get_mission_desc", sub_30BF8);
    sub_12EC0(p0, "get_special_bolts_collected", sub_30AE8);
    sub_12EC0(p0, "get_special_bolts_total", sub_309D8);
    sub_12EC0(p0, "get_special_bolts_owned", sub_308F8);
    sub_12EC0(p0, "get_current_level", sub_30840);
    sub_12EC0(p0, "is_level_unlocked", sub_30768);
    sub_12EC0(p0, "is_level_visited", sub_30690);
    sub_12EC0(p0, "get_level_name", sub_305B8);
    sub_12EC0(p0, "get_location_name", sub_304E0);
    sub_12EC0(p0, "get_level_description", sub_30408);
    sub_12EC0(p0, "purchase_skin", sub_30330);
    sub_12EC0(p0, "is_skin_available", sub_30258);
    sub_12EC0(p0, "is_skin_owned", sub_30180);
    sub_12EC0(p0, "select_skin", sub_300A8);
    sub_12EC0(p0, "get_skin_cost", sub_2FF98);
    sub_12EC0(p0, "get_skin_name", sub_2FEC0);
    sub_12EC0(p0, "get_skin_desc", sub_2FDE8);
    sub_12EC0(p0, "get_skin_movie", sub_2FD10);
    sub_12EC0(p0, "get_pack_type", sub_2FC58);
    sub_12EC0(p0, "get_boot_type", sub_2FBA0);
    sub_12EC0(p0, "set_pack_type", sub_2FAE8);
    sub_12EC0(p0, "set_boot_type", sub_2FA30);
    sub_12EC0(p0, "get_weapon_name", sub_2F958);
    sub_12EC0(p0, "get_weapon_desc", sub_2F880);
    sub_12EC0(p0, "has_owned_item", sub_2F7A8);
    sub_12EC0(p0, "get_num_objects", sub_2F698);
    sub_12EC0(p0, "get_simple_object_name", sub_2F5C0);
    sub_12EC0(p0, "get_simple_object_desc", sub_2F4E8);
    sub_12EC0(p0, "get_num_blueprints", sub_2F408);
    sub_12EC0(p0, "has_blueprint", sub_2F330);
    sub_12EC0(p0, "get_qs_weapon_in_slot", sub_2F220);
    sub_12EC0(p0, "set_qs_weapon_in_slot", sub_2F108);
    sub_12EC0(p0, "get_num_monsters", sub_2F028);
    sub_12EC0(p0, "get_monster_name", sub_2EF50);
    sub_12EC0(p0, "get_monster_desc", sub_2EE78);
    sub_12EC0(p0, "get_num_monster_stats", sub_2ED68);
    sub_12EC0(p0, "get_monster_stat_name", sub_2EC38);
    sub_12EC0(p0, "get_monster_stat_data", sub_2EB10);
    sub_12EC0(p0, "get_current_skillpoints", sub_2EA30);
    sub_12EC0(p0, "get_num_skillpoints", sub_2E920);
    sub_12EC0(p0, "is_skillpoint_complete", sub_2E7F8);
    sub_12EC0(p0, "get_skillpoint_name", sub_2E6D0);
    sub_12EC0(p0, "get_skillpoint_desc", sub_2E5A8);
    sub_12EC0(p0, "get_skillpoint_value", sub_2E448);
    sub_12EC0(p0, "string_length", sub_2E348);
    sub_12EC0(p0, "truncate_string", sub_2E230);
    sub_12EC0(p0, "get_num_help", sub_2E150);
    sub_12EC0(p0, "get_help_text", sub_2E078);
    sub_12EC0(p0, "play_help", sub_2DFB8);
    sub_12EC0(p0, "has_movie_played", sub_2DEF0);
    sub_12EC0(p0, "play_movie", sub_2DE40);
    sub_12EC0(p0, "get_num_control_schemes", sub_2DD60);
    sub_12EC0(p0, "get_cur_control_scheme", sub_2DC80);
    sub_12EC0(p0, "set_control_scheme", sub_2DBC0);
    sub_12EC0(p0, "get_control_scheme_name", sub_2DAE8);
    sub_12EC0(p0, "is_level_space_combat", sub_2DA10);
    sub_12EC0(p0, "get_num_cheats", sub_2D930);
    sub_12EC0(p0, "is_cheat_unlocked", sub_2D858);
    sub_12EC0(p0, "get_cheat_name", sub_2D780);
    sub_12EC0(p0, "get_cheat_desc", sub_2D6A8);
    sub_12EC0(p0, "get_cheat_value", sub_2D598);
    sub_12EC0(p0, "get_num_cheat_states", sub_2D488);
    sub_12EC0(p0, "get_cheat_state", sub_2D378);
    sub_12EC0(p0, "set_cheat_state", sub_2D260);
    sub_12EC0(p0, "get_cheat_state_name", sub_2D130);
    sub_12EC0(p0, "get_sound_vol", sub_2D088);
    sub_12EC0(p0, "set_sound_vol", sub_2CFE0);
    sub_12EC0(p0, "get_music_vol", sub_2CF38);
    sub_12EC0(p0, "set_music_vol", sub_2CE90);
    sub_12EC0(p0, "get_voice_vol", sub_2CDE8);
    sub_12EC0(p0, "set_voice_vol", sub_2CD40);
    sub_12EC0(p0, "is_help_text_on", sub_2CC98);
    sub_12EC0(p0, "set_help_text_on", sub_2CBE0);
    sub_12EC0(p0, "is_subtitles_on", sub_2CB38);
    sub_12EC0(p0, "set_subtitles_on", sub_2CA80);
    sub_12EC0(p0, "is_quick_select_pause_on", sub_2C9D8);
    sub_12EC0(p0, "set_quick_select_pause_on", sub_2C920);
    sub_12EC0(p0, "is_rumble_on", sub_2C878);
    sub_12EC0(p0, "set_rumble_on", sub_2C7C0);
    sub_12EC0(p0, "is_rumble_connected", sub_2C718);
    sub_12EC0(p0, "get_surround_on", sub_2C670);
    sub_12EC0(p0, "set_surround_on", sub_2C5B8);
    sub_12EC0(p0, "get_button_layout", sub_2C4D8);
    sub_12EC0(p0, "set_button_layout", sub_2C418);
    sub_12EC0(p0, "is_x_inverted", sub_2C370);
    sub_12EC0(p0, "set_x_inverted", sub_2C2B8);
    sub_12EC0(p0, "is_y_inverted", sub_2C210);
    sub_12EC0(p0, "set_y_inverted", sub_2C158);
    sub_12EC0(p0, "get_camera_speed", sub_2C0B0);
    sub_12EC0(p0, "set_camera_speed", sub_2C008);
    sub_12EC0(p0, "is_look_x_inverted", sub_2BF60);
    sub_12EC0(p0, "set_look_x_inverted", sub_2BEA8);
    sub_12EC0(p0, "is_look_y_inverted", sub_2BE00);
    sub_12EC0(p0, "set_look_y_inverted", sub_2BD48);
    sub_12EC0(p0, "set_six_axis_controls", sub_2BC90);
    sub_12EC0(p0, "get_six_axis_controls", sub_2BBE8);
    sub_12EC0(p0, "request_save_interface", sub_2BB58);
    sub_12EC0(p0, "request_load_interface", sub_2BAC8);
    sub_12EC0(p0, "request_delete_interface", sub_2BA38);
    sub_12EC0(p0, "save_load_is_interface_displayed", sub_2B990);
    sub_12EC0(p0, "get_space_stat", sub_2B880);
    sub_12EC0(p0, "exit_to_galacticmap", sub_2B7F0);
    sub_12EC0(p0, "is_in_replay", sub_2B748);
    sub_14200(p0, g_10060078, 2, "tolua embedded:  -- included these functions as direct LUA b/c there's no way to do some of these things from C");
    sub_12790(p0);
    return 1;
}
