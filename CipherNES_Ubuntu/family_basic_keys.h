#pragma once
#include <array>
#include <cstdint>
// SDL2 physical scancode values, indexed by matrix bit 0 through 7.
// Special JIS keys use unambiguous PC substitutes: RAlt=KANA, LAlt=GRPH,
// Pause=STOP, grave=@, apostrophe=:, equals=^, RCtrl=_.
inline constexpr std::array<int,72> familyKeys={
65,40,47,48,230,229,49,72,
64,53,52,51,228,56,45,46,
63,18,15,14,55,54,19,39,
62,12,24,13,16,17,38,37,
61,28,10,11,5,25,36,35,
60,23,21,7,9,6,34,33,
59,26,22,4,27,29,8,32,
58,41,20,224,225,226,30,31,
74,82,79,80,81,44,42,73};
inline constexpr std::array<const char*,72> familyLabels={
"F8","RETURN","[","]","KANA","RSHIFT","YEN","STOP",
"F7","@",":",";","_","/","-","^",
"F6","O","L","K",".",",","P","0",
"F5","I","U","J","M","N","9","8",
"F4","Y","G","H","B","V","7","6",
"F3","T","R","D","F","C","5","4",
"F2","W","S","A","X","Z","E","3",
"F1","ESC","Q","CTRL","LSHIFT","GRPH","1","2",
"HOME","UP","RIGHT","LEFT","DOWN","SPACE","DEL","INS"};
inline std::array<uint8_t,9> familyMatrix(const uint8_t* keys,int count,const std::array<int,72>& map,const std::array<uint8_t,9>& virtualKeys){auto result=virtualKeys;for(unsigned i=0;i<map.size();++i)if(keys&&map[i]>0&&map[i]<count&&keys[map[i]])result[i/8]|=uint8_t(1u<<(i%8));return result;}
