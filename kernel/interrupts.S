/* VVFITT OS - x86 interrupt entry stubs (32-bit).
 * CPU exceptions with hardware error codes are normalized separately.
 */
.section .text
.extern interrupt_dispatch

.global isr_stub_0
isr_stub_0:
    pushl $0
    pushl $0
    jmp isr_common

.global isr_stub_1
isr_stub_1:
    pushl $0
    pushl $1
    jmp isr_common

.global isr_stub_2
isr_stub_2:
    pushl $0
    pushl $2
    jmp isr_common

.global isr_stub_3
isr_stub_3:
    pushl $0
    pushl $3
    jmp isr_common

.global isr_stub_4
isr_stub_4:
    pushl $0
    pushl $4
    jmp isr_common

.global isr_stub_5
isr_stub_5:
    pushl $0
    pushl $5
    jmp isr_common

.global isr_stub_6
isr_stub_6:
    pushl $0
    pushl $6
    jmp isr_common

.global isr_stub_7
isr_stub_7:
    pushl $0
    pushl $7
    jmp isr_common

.global isr_stub_8
isr_stub_8:
    pushl $8
    jmp isr_common

.global isr_stub_9
isr_stub_9:
    pushl $0
    pushl $9
    jmp isr_common

.global isr_stub_10
isr_stub_10:
    pushl $10
    jmp isr_common

.global isr_stub_11
isr_stub_11:
    pushl $11
    jmp isr_common

.global isr_stub_12
isr_stub_12:
    pushl $12
    jmp isr_common

.global isr_stub_13
isr_stub_13:
    pushl $13
    jmp isr_common

.global isr_stub_14
isr_stub_14:
    pushl $14
    jmp isr_common

.global isr_stub_15
isr_stub_15:
    pushl $0
    pushl $15
    jmp isr_common

.global isr_stub_16
isr_stub_16:
    pushl $0
    pushl $16
    jmp isr_common

.global isr_stub_17
isr_stub_17:
    pushl $17
    jmp isr_common

.global isr_stub_18
isr_stub_18:
    pushl $0
    pushl $18
    jmp isr_common

.global isr_stub_19
isr_stub_19:
    pushl $0
    pushl $19
    jmp isr_common

.global isr_stub_20
isr_stub_20:
    pushl $0
    pushl $20
    jmp isr_common

.global isr_stub_21
isr_stub_21:
    pushl $21
    jmp isr_common

.global isr_stub_22
isr_stub_22:
    pushl $0
    pushl $22
    jmp isr_common

.global isr_stub_23
isr_stub_23:
    pushl $0
    pushl $23
    jmp isr_common

.global isr_stub_24
isr_stub_24:
    pushl $0
    pushl $24
    jmp isr_common

.global isr_stub_25
isr_stub_25:
    pushl $0
    pushl $25
    jmp isr_common

.global isr_stub_26
isr_stub_26:
    pushl $0
    pushl $26
    jmp isr_common

.global isr_stub_27
isr_stub_27:
    pushl $0
    pushl $27
    jmp isr_common

.global isr_stub_28
isr_stub_28:
    pushl $0
    pushl $28
    jmp isr_common

.global isr_stub_29
isr_stub_29:
    pushl $29
    jmp isr_common

.global isr_stub_30
isr_stub_30:
    pushl $30
    jmp isr_common

.global isr_stub_31
isr_stub_31:
    pushl $0
    pushl $31
    jmp isr_common

.global isr_stub_32
isr_stub_32:
    pushl $0
    pushl $32
    jmp isr_common

.global isr_stub_33
isr_stub_33:
    pushl $0
    pushl $33
    jmp isr_common

.global isr_stub_34
isr_stub_34:
    pushl $0
    pushl $34
    jmp isr_common

.global isr_stub_35
isr_stub_35:
    pushl $0
    pushl $35
    jmp isr_common

.global isr_stub_36
isr_stub_36:
    pushl $0
    pushl $36
    jmp isr_common

.global isr_stub_37
isr_stub_37:
    pushl $0
    pushl $37
    jmp isr_common

.global isr_stub_38
isr_stub_38:
    pushl $0
    pushl $38
    jmp isr_common

.global isr_stub_39
isr_stub_39:
    pushl $0
    pushl $39
    jmp isr_common

.global isr_stub_40
isr_stub_40:
    pushl $0
    pushl $40
    jmp isr_common

.global isr_stub_41
isr_stub_41:
    pushl $0
    pushl $41
    jmp isr_common

.global isr_stub_42
isr_stub_42:
    pushl $0
    pushl $42
    jmp isr_common

.global isr_stub_43
isr_stub_43:
    pushl $0
    pushl $43
    jmp isr_common

.global isr_stub_44
isr_stub_44:
    pushl $0
    pushl $44
    jmp isr_common

.global isr_stub_45
isr_stub_45:
    pushl $0
    pushl $45
    jmp isr_common

.global isr_stub_46
isr_stub_46:
    pushl $0
    pushl $46
    jmp isr_common

.global isr_stub_47
isr_stub_47:
    pushl $0
    pushl $47
    jmp isr_common

.global isr_stub_48
isr_stub_48:
    pushl $0
    pushl $48
    jmp isr_common

.global isr_stub_49
isr_stub_49:
    pushl $0
    pushl $49
    jmp isr_common

.global isr_stub_50
isr_stub_50:
    pushl $0
    pushl $50
    jmp isr_common

.global isr_stub_51
isr_stub_51:
    pushl $0
    pushl $51
    jmp isr_common

.global isr_stub_52
isr_stub_52:
    pushl $0
    pushl $52
    jmp isr_common

.global isr_stub_53
isr_stub_53:
    pushl $0
    pushl $53
    jmp isr_common

.global isr_stub_54
isr_stub_54:
    pushl $0
    pushl $54
    jmp isr_common

.global isr_stub_55
isr_stub_55:
    pushl $0
    pushl $55
    jmp isr_common

.global isr_stub_56
isr_stub_56:
    pushl $0
    pushl $56
    jmp isr_common

.global isr_stub_57
isr_stub_57:
    pushl $0
    pushl $57
    jmp isr_common

.global isr_stub_58
isr_stub_58:
    pushl $0
    pushl $58
    jmp isr_common

.global isr_stub_59
isr_stub_59:
    pushl $0
    pushl $59
    jmp isr_common

.global isr_stub_60
isr_stub_60:
    pushl $0
    pushl $60
    jmp isr_common

.global isr_stub_61
isr_stub_61:
    pushl $0
    pushl $61
    jmp isr_common

.global isr_stub_62
isr_stub_62:
    pushl $0
    pushl $62
    jmp isr_common

.global isr_stub_63
isr_stub_63:
    pushl $0
    pushl $63
    jmp isr_common

.global isr_stub_64
isr_stub_64:
    pushl $0
    pushl $64
    jmp isr_common

.global isr_stub_65
isr_stub_65:
    pushl $0
    pushl $65
    jmp isr_common

.global isr_stub_66
isr_stub_66:
    pushl $0
    pushl $66
    jmp isr_common

.global isr_stub_67
isr_stub_67:
    pushl $0
    pushl $67
    jmp isr_common

.global isr_stub_68
isr_stub_68:
    pushl $0
    pushl $68
    jmp isr_common

.global isr_stub_69
isr_stub_69:
    pushl $0
    pushl $69
    jmp isr_common

.global isr_stub_70
isr_stub_70:
    pushl $0
    pushl $70
    jmp isr_common

.global isr_stub_71
isr_stub_71:
    pushl $0
    pushl $71
    jmp isr_common

.global isr_stub_72
isr_stub_72:
    pushl $0
    pushl $72
    jmp isr_common

.global isr_stub_73
isr_stub_73:
    pushl $0
    pushl $73
    jmp isr_common

.global isr_stub_74
isr_stub_74:
    pushl $0
    pushl $74
    jmp isr_common

.global isr_stub_75
isr_stub_75:
    pushl $0
    pushl $75
    jmp isr_common

.global isr_stub_76
isr_stub_76:
    pushl $0
    pushl $76
    jmp isr_common

.global isr_stub_77
isr_stub_77:
    pushl $0
    pushl $77
    jmp isr_common

.global isr_stub_78
isr_stub_78:
    pushl $0
    pushl $78
    jmp isr_common

.global isr_stub_79
isr_stub_79:
    pushl $0
    pushl $79
    jmp isr_common

.global isr_stub_80
isr_stub_80:
    pushl $0
    pushl $80
    jmp isr_common

.global isr_stub_81
isr_stub_81:
    pushl $0
    pushl $81
    jmp isr_common

.global isr_stub_82
isr_stub_82:
    pushl $0
    pushl $82
    jmp isr_common

.global isr_stub_83
isr_stub_83:
    pushl $0
    pushl $83
    jmp isr_common

.global isr_stub_84
isr_stub_84:
    pushl $0
    pushl $84
    jmp isr_common

.global isr_stub_85
isr_stub_85:
    pushl $0
    pushl $85
    jmp isr_common

.global isr_stub_86
isr_stub_86:
    pushl $0
    pushl $86
    jmp isr_common

.global isr_stub_87
isr_stub_87:
    pushl $0
    pushl $87
    jmp isr_common

.global isr_stub_88
isr_stub_88:
    pushl $0
    pushl $88
    jmp isr_common

.global isr_stub_89
isr_stub_89:
    pushl $0
    pushl $89
    jmp isr_common

.global isr_stub_90
isr_stub_90:
    pushl $0
    pushl $90
    jmp isr_common

.global isr_stub_91
isr_stub_91:
    pushl $0
    pushl $91
    jmp isr_common

.global isr_stub_92
isr_stub_92:
    pushl $0
    pushl $92
    jmp isr_common

.global isr_stub_93
isr_stub_93:
    pushl $0
    pushl $93
    jmp isr_common

.global isr_stub_94
isr_stub_94:
    pushl $0
    pushl $94
    jmp isr_common

.global isr_stub_95
isr_stub_95:
    pushl $0
    pushl $95
    jmp isr_common

.global isr_stub_96
isr_stub_96:
    pushl $0
    pushl $96
    jmp isr_common

.global isr_stub_97
isr_stub_97:
    pushl $0
    pushl $97
    jmp isr_common

.global isr_stub_98
isr_stub_98:
    pushl $0
    pushl $98
    jmp isr_common

.global isr_stub_99
isr_stub_99:
    pushl $0
    pushl $99
    jmp isr_common

.global isr_stub_100
isr_stub_100:
    pushl $0
    pushl $100
    jmp isr_common

.global isr_stub_101
isr_stub_101:
    pushl $0
    pushl $101
    jmp isr_common

.global isr_stub_102
isr_stub_102:
    pushl $0
    pushl $102
    jmp isr_common

.global isr_stub_103
isr_stub_103:
    pushl $0
    pushl $103
    jmp isr_common

.global isr_stub_104
isr_stub_104:
    pushl $0
    pushl $104
    jmp isr_common

.global isr_stub_105
isr_stub_105:
    pushl $0
    pushl $105
    jmp isr_common

.global isr_stub_106
isr_stub_106:
    pushl $0
    pushl $106
    jmp isr_common

.global isr_stub_107
isr_stub_107:
    pushl $0
    pushl $107
    jmp isr_common

.global isr_stub_108
isr_stub_108:
    pushl $0
    pushl $108
    jmp isr_common

.global isr_stub_109
isr_stub_109:
    pushl $0
    pushl $109
    jmp isr_common

.global isr_stub_110
isr_stub_110:
    pushl $0
    pushl $110
    jmp isr_common

.global isr_stub_111
isr_stub_111:
    pushl $0
    pushl $111
    jmp isr_common

.global isr_stub_112
isr_stub_112:
    pushl $0
    pushl $112
    jmp isr_common

.global isr_stub_113
isr_stub_113:
    pushl $0
    pushl $113
    jmp isr_common

.global isr_stub_114
isr_stub_114:
    pushl $0
    pushl $114
    jmp isr_common

.global isr_stub_115
isr_stub_115:
    pushl $0
    pushl $115
    jmp isr_common

.global isr_stub_116
isr_stub_116:
    pushl $0
    pushl $116
    jmp isr_common

.global isr_stub_117
isr_stub_117:
    pushl $0
    pushl $117
    jmp isr_common

.global isr_stub_118
isr_stub_118:
    pushl $0
    pushl $118
    jmp isr_common

.global isr_stub_119
isr_stub_119:
    pushl $0
    pushl $119
    jmp isr_common

.global isr_stub_120
isr_stub_120:
    pushl $0
    pushl $120
    jmp isr_common

.global isr_stub_121
isr_stub_121:
    pushl $0
    pushl $121
    jmp isr_common

.global isr_stub_122
isr_stub_122:
    pushl $0
    pushl $122
    jmp isr_common

.global isr_stub_123
isr_stub_123:
    pushl $0
    pushl $123
    jmp isr_common

.global isr_stub_124
isr_stub_124:
    pushl $0
    pushl $124
    jmp isr_common

.global isr_stub_125
isr_stub_125:
    pushl $0
    pushl $125
    jmp isr_common

.global isr_stub_126
isr_stub_126:
    pushl $0
    pushl $126
    jmp isr_common

.global isr_stub_127
isr_stub_127:
    pushl $0
    pushl $127
    jmp isr_common

.global isr_stub_128
isr_stub_128:
    pushl $0
    pushl $128
    jmp isr_common

.global isr_stub_129
isr_stub_129:
    pushl $0
    pushl $129
    jmp isr_common

.global isr_stub_130
isr_stub_130:
    pushl $0
    pushl $130
    jmp isr_common

.global isr_stub_131
isr_stub_131:
    pushl $0
    pushl $131
    jmp isr_common

.global isr_stub_132
isr_stub_132:
    pushl $0
    pushl $132
    jmp isr_common

.global isr_stub_133
isr_stub_133:
    pushl $0
    pushl $133
    jmp isr_common

.global isr_stub_134
isr_stub_134:
    pushl $0
    pushl $134
    jmp isr_common

.global isr_stub_135
isr_stub_135:
    pushl $0
    pushl $135
    jmp isr_common

.global isr_stub_136
isr_stub_136:
    pushl $0
    pushl $136
    jmp isr_common

.global isr_stub_137
isr_stub_137:
    pushl $0
    pushl $137
    jmp isr_common

.global isr_stub_138
isr_stub_138:
    pushl $0
    pushl $138
    jmp isr_common

.global isr_stub_139
isr_stub_139:
    pushl $0
    pushl $139
    jmp isr_common

.global isr_stub_140
isr_stub_140:
    pushl $0
    pushl $140
    jmp isr_common

.global isr_stub_141
isr_stub_141:
    pushl $0
    pushl $141
    jmp isr_common

.global isr_stub_142
isr_stub_142:
    pushl $0
    pushl $142
    jmp isr_common

.global isr_stub_143
isr_stub_143:
    pushl $0
    pushl $143
    jmp isr_common

.global isr_stub_144
isr_stub_144:
    pushl $0
    pushl $144
    jmp isr_common

.global isr_stub_145
isr_stub_145:
    pushl $0
    pushl $145
    jmp isr_common

.global isr_stub_146
isr_stub_146:
    pushl $0
    pushl $146
    jmp isr_common

.global isr_stub_147
isr_stub_147:
    pushl $0
    pushl $147
    jmp isr_common

.global isr_stub_148
isr_stub_148:
    pushl $0
    pushl $148
    jmp isr_common

.global isr_stub_149
isr_stub_149:
    pushl $0
    pushl $149
    jmp isr_common

.global isr_stub_150
isr_stub_150:
    pushl $0
    pushl $150
    jmp isr_common

.global isr_stub_151
isr_stub_151:
    pushl $0
    pushl $151
    jmp isr_common

.global isr_stub_152
isr_stub_152:
    pushl $0
    pushl $152
    jmp isr_common

.global isr_stub_153
isr_stub_153:
    pushl $0
    pushl $153
    jmp isr_common

.global isr_stub_154
isr_stub_154:
    pushl $0
    pushl $154
    jmp isr_common

.global isr_stub_155
isr_stub_155:
    pushl $0
    pushl $155
    jmp isr_common

.global isr_stub_156
isr_stub_156:
    pushl $0
    pushl $156
    jmp isr_common

.global isr_stub_157
isr_stub_157:
    pushl $0
    pushl $157
    jmp isr_common

.global isr_stub_158
isr_stub_158:
    pushl $0
    pushl $158
    jmp isr_common

.global isr_stub_159
isr_stub_159:
    pushl $0
    pushl $159
    jmp isr_common

.global isr_stub_160
isr_stub_160:
    pushl $0
    pushl $160
    jmp isr_common

.global isr_stub_161
isr_stub_161:
    pushl $0
    pushl $161
    jmp isr_common

.global isr_stub_162
isr_stub_162:
    pushl $0
    pushl $162
    jmp isr_common

.global isr_stub_163
isr_stub_163:
    pushl $0
    pushl $163
    jmp isr_common

.global isr_stub_164
isr_stub_164:
    pushl $0
    pushl $164
    jmp isr_common

.global isr_stub_165
isr_stub_165:
    pushl $0
    pushl $165
    jmp isr_common

.global isr_stub_166
isr_stub_166:
    pushl $0
    pushl $166
    jmp isr_common

.global isr_stub_167
isr_stub_167:
    pushl $0
    pushl $167
    jmp isr_common

.global isr_stub_168
isr_stub_168:
    pushl $0
    pushl $168
    jmp isr_common

.global isr_stub_169
isr_stub_169:
    pushl $0
    pushl $169
    jmp isr_common

.global isr_stub_170
isr_stub_170:
    pushl $0
    pushl $170
    jmp isr_common

.global isr_stub_171
isr_stub_171:
    pushl $0
    pushl $171
    jmp isr_common

.global isr_stub_172
isr_stub_172:
    pushl $0
    pushl $172
    jmp isr_common

.global isr_stub_173
isr_stub_173:
    pushl $0
    pushl $173
    jmp isr_common

.global isr_stub_174
isr_stub_174:
    pushl $0
    pushl $174
    jmp isr_common

.global isr_stub_175
isr_stub_175:
    pushl $0
    pushl $175
    jmp isr_common

.global isr_stub_176
isr_stub_176:
    pushl $0
    pushl $176
    jmp isr_common

.global isr_stub_177
isr_stub_177:
    pushl $0
    pushl $177
    jmp isr_common

.global isr_stub_178
isr_stub_178:
    pushl $0
    pushl $178
    jmp isr_common

.global isr_stub_179
isr_stub_179:
    pushl $0
    pushl $179
    jmp isr_common

.global isr_stub_180
isr_stub_180:
    pushl $0
    pushl $180
    jmp isr_common

.global isr_stub_181
isr_stub_181:
    pushl $0
    pushl $181
    jmp isr_common

.global isr_stub_182
isr_stub_182:
    pushl $0
    pushl $182
    jmp isr_common

.global isr_stub_183
isr_stub_183:
    pushl $0
    pushl $183
    jmp isr_common

.global isr_stub_184
isr_stub_184:
    pushl $0
    pushl $184
    jmp isr_common

.global isr_stub_185
isr_stub_185:
    pushl $0
    pushl $185
    jmp isr_common

.global isr_stub_186
isr_stub_186:
    pushl $0
    pushl $186
    jmp isr_common

.global isr_stub_187
isr_stub_187:
    pushl $0
    pushl $187
    jmp isr_common

.global isr_stub_188
isr_stub_188:
    pushl $0
    pushl $188
    jmp isr_common

.global isr_stub_189
isr_stub_189:
    pushl $0
    pushl $189
    jmp isr_common

.global isr_stub_190
isr_stub_190:
    pushl $0
    pushl $190
    jmp isr_common

.global isr_stub_191
isr_stub_191:
    pushl $0
    pushl $191
    jmp isr_common

.global isr_stub_192
isr_stub_192:
    pushl $0
    pushl $192
    jmp isr_common

.global isr_stub_193
isr_stub_193:
    pushl $0
    pushl $193
    jmp isr_common

.global isr_stub_194
isr_stub_194:
    pushl $0
    pushl $194
    jmp isr_common

.global isr_stub_195
isr_stub_195:
    pushl $0
    pushl $195
    jmp isr_common

.global isr_stub_196
isr_stub_196:
    pushl $0
    pushl $196
    jmp isr_common

.global isr_stub_197
isr_stub_197:
    pushl $0
    pushl $197
    jmp isr_common

.global isr_stub_198
isr_stub_198:
    pushl $0
    pushl $198
    jmp isr_common

.global isr_stub_199
isr_stub_199:
    pushl $0
    pushl $199
    jmp isr_common

.global isr_stub_200
isr_stub_200:
    pushl $0
    pushl $200
    jmp isr_common

.global isr_stub_201
isr_stub_201:
    pushl $0
    pushl $201
    jmp isr_common

.global isr_stub_202
isr_stub_202:
    pushl $0
    pushl $202
    jmp isr_common

.global isr_stub_203
isr_stub_203:
    pushl $0
    pushl $203
    jmp isr_common

.global isr_stub_204
isr_stub_204:
    pushl $0
    pushl $204
    jmp isr_common

.global isr_stub_205
isr_stub_205:
    pushl $0
    pushl $205
    jmp isr_common

.global isr_stub_206
isr_stub_206:
    pushl $0
    pushl $206
    jmp isr_common

.global isr_stub_207
isr_stub_207:
    pushl $0
    pushl $207
    jmp isr_common

.global isr_stub_208
isr_stub_208:
    pushl $0
    pushl $208
    jmp isr_common

.global isr_stub_209
isr_stub_209:
    pushl $0
    pushl $209
    jmp isr_common

.global isr_stub_210
isr_stub_210:
    pushl $0
    pushl $210
    jmp isr_common

.global isr_stub_211
isr_stub_211:
    pushl $0
    pushl $211
    jmp isr_common

.global isr_stub_212
isr_stub_212:
    pushl $0
    pushl $212
    jmp isr_common

.global isr_stub_213
isr_stub_213:
    pushl $0
    pushl $213
    jmp isr_common

.global isr_stub_214
isr_stub_214:
    pushl $0
    pushl $214
    jmp isr_common

.global isr_stub_215
isr_stub_215:
    pushl $0
    pushl $215
    jmp isr_common

.global isr_stub_216
isr_stub_216:
    pushl $0
    pushl $216
    jmp isr_common

.global isr_stub_217
isr_stub_217:
    pushl $0
    pushl $217
    jmp isr_common

.global isr_stub_218
isr_stub_218:
    pushl $0
    pushl $218
    jmp isr_common

.global isr_stub_219
isr_stub_219:
    pushl $0
    pushl $219
    jmp isr_common

.global isr_stub_220
isr_stub_220:
    pushl $0
    pushl $220
    jmp isr_common

.global isr_stub_221
isr_stub_221:
    pushl $0
    pushl $221
    jmp isr_common

.global isr_stub_222
isr_stub_222:
    pushl $0
    pushl $222
    jmp isr_common

.global isr_stub_223
isr_stub_223:
    pushl $0
    pushl $223
    jmp isr_common

.global isr_stub_224
isr_stub_224:
    pushl $0
    pushl $224
    jmp isr_common

.global isr_stub_225
isr_stub_225:
    pushl $0
    pushl $225
    jmp isr_common

.global isr_stub_226
isr_stub_226:
    pushl $0
    pushl $226
    jmp isr_common

.global isr_stub_227
isr_stub_227:
    pushl $0
    pushl $227
    jmp isr_common

.global isr_stub_228
isr_stub_228:
    pushl $0
    pushl $228
    jmp isr_common

.global isr_stub_229
isr_stub_229:
    pushl $0
    pushl $229
    jmp isr_common

.global isr_stub_230
isr_stub_230:
    pushl $0
    pushl $230
    jmp isr_common

.global isr_stub_231
isr_stub_231:
    pushl $0
    pushl $231
    jmp isr_common

.global isr_stub_232
isr_stub_232:
    pushl $0
    pushl $232
    jmp isr_common

.global isr_stub_233
isr_stub_233:
    pushl $0
    pushl $233
    jmp isr_common

.global isr_stub_234
isr_stub_234:
    pushl $0
    pushl $234
    jmp isr_common

.global isr_stub_235
isr_stub_235:
    pushl $0
    pushl $235
    jmp isr_common

.global isr_stub_236
isr_stub_236:
    pushl $0
    pushl $236
    jmp isr_common

.global isr_stub_237
isr_stub_237:
    pushl $0
    pushl $237
    jmp isr_common

.global isr_stub_238
isr_stub_238:
    pushl $0
    pushl $238
    jmp isr_common

.global isr_stub_239
isr_stub_239:
    pushl $0
    pushl $239
    jmp isr_common

.global isr_stub_240
isr_stub_240:
    pushl $0
    pushl $240
    jmp isr_common

.global isr_stub_241
isr_stub_241:
    pushl $0
    pushl $241
    jmp isr_common

.global isr_stub_242
isr_stub_242:
    pushl $0
    pushl $242
    jmp isr_common

.global isr_stub_243
isr_stub_243:
    pushl $0
    pushl $243
    jmp isr_common

.global isr_stub_244
isr_stub_244:
    pushl $0
    pushl $244
    jmp isr_common

.global isr_stub_245
isr_stub_245:
    pushl $0
    pushl $245
    jmp isr_common

.global isr_stub_246
isr_stub_246:
    pushl $0
    pushl $246
    jmp isr_common

.global isr_stub_247
isr_stub_247:
    pushl $0
    pushl $247
    jmp isr_common

.global isr_stub_248
isr_stub_248:
    pushl $0
    pushl $248
    jmp isr_common

.global isr_stub_249
isr_stub_249:
    pushl $0
    pushl $249
    jmp isr_common

.global isr_stub_250
isr_stub_250:
    pushl $0
    pushl $250
    jmp isr_common

.global isr_stub_251
isr_stub_251:
    pushl $0
    pushl $251
    jmp isr_common

.global isr_stub_252
isr_stub_252:
    pushl $0
    pushl $252
    jmp isr_common

.global isr_stub_253
isr_stub_253:
    pushl $0
    pushl $253
    jmp isr_common

.global isr_stub_254
isr_stub_254:
    pushl $0
    pushl $254
    jmp isr_common

.global isr_stub_255
isr_stub_255:
    pushl $0
    pushl $255
    jmp isr_common

.global isr_common
isr_common:
    cld
    pushal
    pushl %esp
    call interrupt_dispatch
    addl $4, %esp
    popal
    addl $8, %esp
    iret

.section .rodata
.align 4
.global isr_stub_table
isr_stub_table:
    .long isr_stub_0
    .long isr_stub_1
    .long isr_stub_2
    .long isr_stub_3
    .long isr_stub_4
    .long isr_stub_5
    .long isr_stub_6
    .long isr_stub_7
    .long isr_stub_8
    .long isr_stub_9
    .long isr_stub_10
    .long isr_stub_11
    .long isr_stub_12
    .long isr_stub_13
    .long isr_stub_14
    .long isr_stub_15
    .long isr_stub_16
    .long isr_stub_17
    .long isr_stub_18
    .long isr_stub_19
    .long isr_stub_20
    .long isr_stub_21
    .long isr_stub_22
    .long isr_stub_23
    .long isr_stub_24
    .long isr_stub_25
    .long isr_stub_26
    .long isr_stub_27
    .long isr_stub_28
    .long isr_stub_29
    .long isr_stub_30
    .long isr_stub_31
    .long isr_stub_32
    .long isr_stub_33
    .long isr_stub_34
    .long isr_stub_35
    .long isr_stub_36
    .long isr_stub_37
    .long isr_stub_38
    .long isr_stub_39
    .long isr_stub_40
    .long isr_stub_41
    .long isr_stub_42
    .long isr_stub_43
    .long isr_stub_44
    .long isr_stub_45
    .long isr_stub_46
    .long isr_stub_47
    .long isr_stub_48
    .long isr_stub_49
    .long isr_stub_50
    .long isr_stub_51
    .long isr_stub_52
    .long isr_stub_53
    .long isr_stub_54
    .long isr_stub_55
    .long isr_stub_56
    .long isr_stub_57
    .long isr_stub_58
    .long isr_stub_59
    .long isr_stub_60
    .long isr_stub_61
    .long isr_stub_62
    .long isr_stub_63
    .long isr_stub_64
    .long isr_stub_65
    .long isr_stub_66
    .long isr_stub_67
    .long isr_stub_68
    .long isr_stub_69
    .long isr_stub_70
    .long isr_stub_71
    .long isr_stub_72
    .long isr_stub_73
    .long isr_stub_74
    .long isr_stub_75
    .long isr_stub_76
    .long isr_stub_77
    .long isr_stub_78
    .long isr_stub_79
    .long isr_stub_80
    .long isr_stub_81
    .long isr_stub_82
    .long isr_stub_83
    .long isr_stub_84
    .long isr_stub_85
    .long isr_stub_86
    .long isr_stub_87
    .long isr_stub_88
    .long isr_stub_89
    .long isr_stub_90
    .long isr_stub_91
    .long isr_stub_92
    .long isr_stub_93
    .long isr_stub_94
    .long isr_stub_95
    .long isr_stub_96
    .long isr_stub_97
    .long isr_stub_98
    .long isr_stub_99
    .long isr_stub_100
    .long isr_stub_101
    .long isr_stub_102
    .long isr_stub_103
    .long isr_stub_104
    .long isr_stub_105
    .long isr_stub_106
    .long isr_stub_107
    .long isr_stub_108
    .long isr_stub_109
    .long isr_stub_110
    .long isr_stub_111
    .long isr_stub_112
    .long isr_stub_113
    .long isr_stub_114
    .long isr_stub_115
    .long isr_stub_116
    .long isr_stub_117
    .long isr_stub_118
    .long isr_stub_119
    .long isr_stub_120
    .long isr_stub_121
    .long isr_stub_122
    .long isr_stub_123
    .long isr_stub_124
    .long isr_stub_125
    .long isr_stub_126
    .long isr_stub_127
    .long isr_stub_128
    .long isr_stub_129
    .long isr_stub_130
    .long isr_stub_131
    .long isr_stub_132
    .long isr_stub_133
    .long isr_stub_134
    .long isr_stub_135
    .long isr_stub_136
    .long isr_stub_137
    .long isr_stub_138
    .long isr_stub_139
    .long isr_stub_140
    .long isr_stub_141
    .long isr_stub_142
    .long isr_stub_143
    .long isr_stub_144
    .long isr_stub_145
    .long isr_stub_146
    .long isr_stub_147
    .long isr_stub_148
    .long isr_stub_149
    .long isr_stub_150
    .long isr_stub_151
    .long isr_stub_152
    .long isr_stub_153
    .long isr_stub_154
    .long isr_stub_155
    .long isr_stub_156
    .long isr_stub_157
    .long isr_stub_158
    .long isr_stub_159
    .long isr_stub_160
    .long isr_stub_161
    .long isr_stub_162
    .long isr_stub_163
    .long isr_stub_164
    .long isr_stub_165
    .long isr_stub_166
    .long isr_stub_167
    .long isr_stub_168
    .long isr_stub_169
    .long isr_stub_170
    .long isr_stub_171
    .long isr_stub_172
    .long isr_stub_173
    .long isr_stub_174
    .long isr_stub_175
    .long isr_stub_176
    .long isr_stub_177
    .long isr_stub_178
    .long isr_stub_179
    .long isr_stub_180
    .long isr_stub_181
    .long isr_stub_182
    .long isr_stub_183
    .long isr_stub_184
    .long isr_stub_185
    .long isr_stub_186
    .long isr_stub_187
    .long isr_stub_188
    .long isr_stub_189
    .long isr_stub_190
    .long isr_stub_191
    .long isr_stub_192
    .long isr_stub_193
    .long isr_stub_194
    .long isr_stub_195
    .long isr_stub_196
    .long isr_stub_197
    .long isr_stub_198
    .long isr_stub_199
    .long isr_stub_200
    .long isr_stub_201
    .long isr_stub_202
    .long isr_stub_203
    .long isr_stub_204
    .long isr_stub_205
    .long isr_stub_206
    .long isr_stub_207
    .long isr_stub_208
    .long isr_stub_209
    .long isr_stub_210
    .long isr_stub_211
    .long isr_stub_212
    .long isr_stub_213
    .long isr_stub_214
    .long isr_stub_215
    .long isr_stub_216
    .long isr_stub_217
    .long isr_stub_218
    .long isr_stub_219
    .long isr_stub_220
    .long isr_stub_221
    .long isr_stub_222
    .long isr_stub_223
    .long isr_stub_224
    .long isr_stub_225
    .long isr_stub_226
    .long isr_stub_227
    .long isr_stub_228
    .long isr_stub_229
    .long isr_stub_230
    .long isr_stub_231
    .long isr_stub_232
    .long isr_stub_233
    .long isr_stub_234
    .long isr_stub_235
    .long isr_stub_236
    .long isr_stub_237
    .long isr_stub_238
    .long isr_stub_239
    .long isr_stub_240
    .long isr_stub_241
    .long isr_stub_242
    .long isr_stub_243
    .long isr_stub_244
    .long isr_stub_245
    .long isr_stub_246
    .long isr_stub_247
    .long isr_stub_248
    .long isr_stub_249
    .long isr_stub_250
    .long isr_stub_251
    .long isr_stub_252
    .long isr_stub_253
    .long isr_stub_254
    .long isr_stub_255

.section .note.GNU-stack,"",@progbits
