// External fixture test. Input files are supplied by the caller, never distributed.
#include "ciphernes_core.h"
#include "image_identity.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <memory>
#include <set>
#include <string>
#include <vector>
using V=std::vector<uint8_t>; using H=std::unique_ptr<CIPHERNES_Handle,decltype(&ciphernes_destroy)>;
static H fresh(){H h(ciphernes_create(),ciphernes_destroy);assert(!ciphernes_get_compatibility_mode(h.get()));ciphernes_set_audio_enabled(h.get(),1);return h;}
static V state(CIPHERNES_Handle* h){V a(ciphernes_get_state_size(h));assert(!a.empty()&&ciphernes_save_state_transient(h,a.data(),a.size())==a.size());return a;}
static V read(const char* p){std::ifstream f(p,std::ios::binary);return V(std::istreambuf_iterator<char>(f),{});}
struct Scene{std::set<uint32_t> colors;std::set<int16_t> tones;std::string image;std::string pcm;};
static Scene scene(CIPHERNES_Handle*h,int frames,const char* optionalRaw=nullptr){
 Scene s;std::vector<int16_t> audio;int16_t buf[8192];
 for(int i=0;i<frames;++i){assert(ciphernes_run_frame(h));int n;while((n=ciphernes_take_audio_samples_i16(h,buf,8192))>0)audio.insert(audio.end(),buf,buf+n);}
 const auto* p=ciphernes_get_framebuffer(h);s.colors.insert(p,p+256*240);s.tones.insert(audio.begin(),audio.end());s.image=ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(p),256*240*4);s.pcm=ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(audio.data()),audio.size()*2);
 if(optionalRaw)std::ofstream(optionalRaw,std::ios::binary).write(reinterpret_cast<const char*>(p),256*240*4);
 return s;
}
static void install(CIPHERNES_Handle*h,V const&v,const char* name){assert(ciphernes_load_rom_image(h,v.data(),v.size(),name));}
static int profile(CIPHERNES_Handle*h){return ciphernes_active_compatibility_profile(h);}


static std::string framehash(CIPHERNES_Handle*h){
 const auto*p=ciphernes_get_framebuffer(h);return ciphernes_image::sha256((const uint8_t*)p,256*240*4);
}

struct Capture {int frame; const char *offV,*offA,*onV,*onA;};
// Independent audiovisual references were measured from the unmodified emulator,
// with independently selected work RAM and graphics write-gate wiring.
static const Capture expected0[]={
{1,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db"},
{60,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096","aee7e21250377fc1476c9fdcb4dc4a5290834d2fc4c5aef4f3e6bad85ff09c9d","fe03fbaf1259018ff4da2195880b845fe7eec4589f5d96e8eac5d78b360af38f"},
{180,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","fffac3ebb067bc250b18085dc3e76343a7772ded762d8f8654cdd0c053b658d3","507f87d6328591140a2a0d94abf4fce200e7f31d3b09057aa7b729517b99fffb","8704f8a9ac6195d68b8760f035c96d50780821bd58877723bd95ade0b69a0360"},
{300,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","5c5ad022a306a0db0edb90f2f79b09232259d3d4f63024eb44ad0b63af53ecf7","eb0f49b58c3ac946935877cdffe7559191415f0acb81784c9df0db41adc0d937","652f08e9ee967e8b2fb47f072f15c0437783a91890c74e68a5bcdd1865f9f59c"},
{420,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","e7a8b52bbf315f160c46b0d7f360533bef0f09f5e727ab6aac4da35e07181613","39bd4b6e0cc8a188ab4b14856370735f1abc3da9f5b8d9ea36dec82c63b969f7","22201f41026027b74a3b2c340d204e0b4ef62cc94b747f83efdc71bdbbcf68ea"},
{600,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","f8b3640f47c8c49b59b97a1a39fca403125ed1b42261598646e59ad8f4039fe0","401452d0bf3b26a2020c1e43e481d6f7eb546b2355c23f7a84d0263eb9d73f94","4608ce34d057960c722150d39c21eb874789f53913a002e2bfca7479fc06c66f"},
{780,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","c3b064b127c18296b4d4a418f9d1b00fe79ea7a4c450efd24d34bbfce6961cf0","7d788e031db1be17aab1976ef9852b7eda378ab9c51fa9565e60e7d3c4ce8da4","a78a4948711859f4d76011af024b2e39c891be7bbbca543e2b09d7108e579e98"},
{900,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","154a7c59c5494c073ca31f7ec98e88c1f7b41d2a2e386c230c0d2a95ff7e083f","4843eb509bc1dafe632f958d779ce831e3d4024724c359471cccdf235535289c","61cc063446708f8bc6e7e7274b2197b6895b62c172aa8213d22a533bdd594ee9"},
{1050,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","4671a49a9e56117cc7c53dbc081608ec9668c7032df5d0b02e864787981beb67","aa1a3b2be2509c428a6d6c8a345bc267b7544b93c1100d91e676e533343a88b9","0e8015fba367d23cc0b025afe1d7b0bc3e60b8710757d513e87aa7d94ba8ad24"},
{1200,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","a5b19b853d135a515724461be0ea5f47d31af07db391847b57c73d81bf584c9e","aa1a3b2be2509c428a6d6c8a345bc267b7544b93c1100d91e676e533343a88b9","323d172ae96147c161b0f2ca98bf6060869cb45bbb8949696d49c60b090fcc59"},
{1320,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","d838a9350241f85be34457bc0107c3896cd678b3480e9ee62a833fcc94f08224","aa1a3b2be2509c428a6d6c8a345bc267b7544b93c1100d91e676e533343a88b9","1eb4f600c41da83a7cd267018f05908b85032ab122389444f714fa66ce04d7c0"},
{1500,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","b53ffd63ef209257cd2b29d76e29bccdf606e12f3b4b81fdba8ca7a54ae41a7b","d67005269532c9fbc9ecf748ec6c53fe8f5accfd4acee5dc3219d662dcf11481","46940605def9b6fbabe6785b2d918197555726b1671395e7f54148905d7c4db1"},
{1800,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","86fed6f36d61b91bc1270177aaa95fbbe41867ddb37dc08bbab1b0b0febd547d","d67005269532c9fbc9ecf748ec6c53fe8f5accfd4acee5dc3219d662dcf11481","489a11312a930fafde5c9aae83f990dac49a5157c6feabc24df700d2ea59cdbd"},
{2100,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","596eb3879c5d21d449602cf238bbed76f478ad90cbf2c56cefbdfecdda365ce5","e8861f9147bfad528528f6094acce8baa01558983188e3c796ddbd64c3bbd635","1d8caf05151890d306e50e7787f11ba42377ddd3a473728229fa7808e7443469"},
{2400,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","d705d19242a6d0a3387496a4a2bd04d222371c36e5994a1c738ebc16c11f33e4","c53d0aed086d8356a10d74eeac36a1a909cf98c5dcb7188bb6a48e0adb66e464","bc0180468cb902cb991ee3c52a0c8f35f556b6606f131449d5c9159ba30b486a"},
{3000,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","364edc541925afd8a9b38462b47a63af247b0382af1681ed0ba4d56af88ad2a3","ce7f9913e6157bd7ccc80c8551d0fdaa7f9eb4a984d70417ff3f5c417375ea1d","64f7b8aac9a06ea5e9d7445dc7dc16b446623bed4cb046b58f1a7d025f87d9ec"}};
static const Capture expected1[]={
{1,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db"},
{60,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","84ecf8ef573d9d3f8919322dcc8c907f3dfed8db4f7a12759bbb4ab5f0a83096","aee7e21250377fc1476c9fdcb4dc4a5290834d2fc4c5aef4f3e6bad85ff09c9d","fe03fbaf1259018ff4da2195880b845fe7eec4589f5d96e8eac5d78b360af38f"},
{180,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","fffac3ebb067bc250b18085dc3e76343a7772ded762d8f8654cdd0c053b658d3","507f87d6328591140a2a0d94abf4fce200e7f31d3b09057aa7b729517b99fffb","8704f8a9ac6195d68b8760f035c96d50780821bd58877723bd95ade0b69a0360"},
{300,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","5c5ad022a306a0db0edb90f2f79b09232259d3d4f63024eb44ad0b63af53ecf7","eb0f49b58c3ac946935877cdffe7559191415f0acb81784c9df0db41adc0d937","652f08e9ee967e8b2fb47f072f15c0437783a91890c74e68a5bcdd1865f9f59c"},
{420,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","e7a8b52bbf315f160c46b0d7f360533bef0f09f5e727ab6aac4da35e07181613","39bd4b6e0cc8a188ab4b14856370735f1abc3da9f5b8d9ea36dec82c63b969f7","22201f41026027b74a3b2c340d204e0b4ef62cc94b747f83efdc71bdbbcf68ea"},
{600,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","f8b3640f47c8c49b59b97a1a39fca403125ed1b42261598646e59ad8f4039fe0","401452d0bf3b26a2020c1e43e481d6f7eb546b2355c23f7a84d0263eb9d73f94","4608ce34d057960c722150d39c21eb874789f53913a002e2bfca7479fc06c66f"},
{780,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","c3b064b127c18296b4d4a418f9d1b00fe79ea7a4c450efd24d34bbfce6961cf0","7d788e031db1be17aab1976ef9852b7eda378ab9c51fa9565e60e7d3c4ce8da4","a78a4948711859f4d76011af024b2e39c891be7bbbca543e2b09d7108e579e98"},
{900,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","154a7c59c5494c073ca31f7ec98e88c1f7b41d2a2e386c230c0d2a95ff7e083f","4843eb509bc1dafe632f958d779ce831e3d4024724c359471cccdf235535289c","61cc063446708f8bc6e7e7274b2197b6895b62c172aa8213d22a533bdd594ee9"},
{1050,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","4671a49a9e56117cc7c53dbc081608ec9668c7032df5d0b02e864787981beb67","aa1a3b2be2509c428a6d6c8a345bc267b7544b93c1100d91e676e533343a88b9","0e8015fba367d23cc0b025afe1d7b0bc3e60b8710757d513e87aa7d94ba8ad24"},
{1200,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","a5b19b853d135a515724461be0ea5f47d31af07db391847b57c73d81bf584c9e","aa1a3b2be2509c428a6d6c8a345bc267b7544b93c1100d91e676e533343a88b9","323d172ae96147c161b0f2ca98bf6060869cb45bbb8949696d49c60b090fcc59"},
{1320,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","d838a9350241f85be34457bc0107c3896cd678b3480e9ee62a833fcc94f08224","aa1a3b2be2509c428a6d6c8a345bc267b7544b93c1100d91e676e533343a88b9","1eb4f600c41da83a7cd267018f05908b85032ab122389444f714fa66ce04d7c0"},
{1500,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","b53ffd63ef209257cd2b29d76e29bccdf606e12f3b4b81fdba8ca7a54ae41a7b","d67005269532c9fbc9ecf748ec6c53fe8f5accfd4acee5dc3219d662dcf11481","46940605def9b6fbabe6785b2d918197555726b1671395e7f54148905d7c4db1"},
{1800,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","86fed6f36d61b91bc1270177aaa95fbbe41867ddb37dc08bbab1b0b0febd547d","d67005269532c9fbc9ecf748ec6c53fe8f5accfd4acee5dc3219d662dcf11481","489a11312a930fafde5c9aae83f990dac49a5157c6feabc24df700d2ea59cdbd"},
{2100,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","596eb3879c5d21d449602cf238bbed76f478ad90cbf2c56cefbdfecdda365ce5","e8861f9147bfad528528f6094acce8baa01558983188e3c796ddbd64c3bbd635","1d8caf05151890d306e50e7787f11ba42377ddd3a473728229fa7808e7443469"},
{2400,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","d705d19242a6d0a3387496a4a2bd04d222371c36e5994a1c738ebc16c11f33e4","c53d0aed086d8356a10d74eeac36a1a909cf98c5dcb7188bb6a48e0adb66e464","bc0180468cb902cb991ee3c52a0c8f35f556b6606f131449d5c9159ba30b486a"},
{3000,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","364edc541925afd8a9b38462b47a63af247b0382af1681ed0ba4d56af88ad2a3","ce7f9913e6157bd7ccc80c8551d0fdaa7f9eb4a984d70417ff3f5c417375ea1d","64f7b8aac9a06ea5e9d7445dc7dc16b446623bed4cb046b58f1a7d025f87d9ec"}};
static const Capture expected2[]={
{1,"a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db","a5fbbba387f20f9e2a97e496e4f9ae08970ca9eb363c239ef058dd616fdbe4c1","2b3a221b78dc280503d681e2e93206ce1914dd75392deb3d17a219fe974301db"},
{60,"887a6948996ead2afc9e88415001436d14d8d68d3799bb0d5d9b197920933e0b","52f8a3cba95fbf1f647e1162071eba0386b7292515663a0fcb1ed0269ee6a8b7","db1d403494515f820e76d79e51dd3cbdf142a97ac6b8ec75586c037b9fd19f55","52f8a3cba95fbf1f647e1162071eba0386b7292515663a0fcb1ed0269ee6a8b7"},
{180,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","ec8f82632c09dc600221fe678de0b7b4fe4fe33b95bdcc1ee5cfdb789daedb52","2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","ec8f82632c09dc600221fe678de0b7b4fe4fe33b95bdcc1ee5cfdb789daedb52"},
{300,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","02b425a0509a7adc64fe89764bfa48eb8cc82ff19ad29b4d401cb2e3a486142e","a0f595cb9e317cd10a09e80396d803d2692b5d001d917d266f012b0893c9e131","02b425a0509a7adc64fe89764bfa48eb8cc82ff19ad29b4d401cb2e3a486142e"},
{420,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","a274ece26aa40e3579ad2587bb793675da4a2c83ac2449da63285a664807ffc4","8ada2ebe7bb3f8217042c2954a040cd4a853e4dfa1feacf5a8c22493f0d9ee89","a274ece26aa40e3579ad2587bb793675da4a2c83ac2449da63285a664807ffc4"},
{600,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","013f833a49e32a9f7535e4414d59d2a62d1e7833f5784ca95ce927bccc51fb5f","8ada2ebe7bb3f8217042c2954a040cd4a853e4dfa1feacf5a8c22493f0d9ee89","013f833a49e32a9f7535e4414d59d2a62d1e7833f5784ca95ce927bccc51fb5f"},
{780,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","d0618d9468d8f1615287403ccb3cb14b3710a6bf62594266ff3c3f2e32ec684f","8ada2ebe7bb3f8217042c2954a040cd4a853e4dfa1feacf5a8c22493f0d9ee89","d0618d9468d8f1615287403ccb3cb14b3710a6bf62594266ff3c3f2e32ec684f"},
{900,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","4f96c5c5cfff4d6cc6c7bc3a684f2833e1b1009b89c3d966e992bc244713bee8","d11a0f771cd26104520d3cc14120707f0502ccb069c2392ba4a7a44f080465a9","4f96c5c5cfff4d6cc6c7bc3a684f2833e1b1009b89c3d966e992bc244713bee8"},
{1050,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","099e5e4e6d81b5f6713e745824656f4367b598c4e558d3762501c64e43c87242","6361ac2fdd618fab83a062f1b8b66bf53bf008d249114612d89243cd2840a35e","099e5e4e6d81b5f6713e745824656f4367b598c4e558d3762501c64e43c87242"},
{1200,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","b4f31c12178977df3e07d515c9b4907230ee5439129cce3d22b99e9f2ebbf5ea","6361ac2fdd618fab83a062f1b8b66bf53bf008d249114612d89243cd2840a35e","b4f31c12178977df3e07d515c9b4907230ee5439129cce3d22b99e9f2ebbf5ea"},
{1320,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","cac62f31d8ab721855fcc906f7153f4f370b3ee87e870d6f635fab073a603553","6361ac2fdd618fab83a062f1b8b66bf53bf008d249114612d89243cd2840a35e","cac62f31d8ab721855fcc906f7153f4f370b3ee87e870d6f635fab073a603553"},
{1500,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","5ea3bf37d7745b0ee3e5987f5ec9ac87e1d33d730cf9fe8a59fe89f7da35b517","014d517e6d926e1f9b3453df52abda40420289f686bfbcd1259ddadc15e05ebd","5ea3bf37d7745b0ee3e5987f5ec9ac87e1d33d730cf9fe8a59fe89f7da35b517"},
{1800,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","9a0f98458402ceba1d4f0a52ffab00e785a8d59c432f900dbcb76254d7be46da","014d517e6d926e1f9b3453df52abda40420289f686bfbcd1259ddadc15e05ebd","9a0f98458402ceba1d4f0a52ffab00e785a8d59c432f900dbcb76254d7be46da"},
{2100,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","389fcf6125f3cfd0e037eccaa95554782b0dcaa3d1f2bedcd936dd765dd16ab1","c64c5bfab27530c20c8c76dea4cae1780c3f6cec1497ee21602cc468170c04ac","389fcf6125f3cfd0e037eccaa95554782b0dcaa3d1f2bedcd936dd765dd16ab1"},
{2400,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","c644b3d3281ff2e87074a7804eaff2d57e57de2b1a18961f2f18c0bedae60ee3","c64c5bfab27530c20c8c76dea4cae1780c3f6cec1497ee21602cc468170c04ac","c644b3d3281ff2e87074a7804eaff2d57e57de2b1a18961f2f18c0bedae60ee3"},
{3000,"2c335930bd55d9b1bbf48f8cc871cd170d889dde9137b1265505cd007e4eda18","11a9be9be5f8b83b2ffc40ba67ed8228421a438bb779a87e95aa3805ffd87510","29eb5d060e08e9fd6895353e9f0ce843af2064265653976bfb56def957b283a8","11a9be9be5f8b83b2ffc40ba67ed8228421a438bb779a87e95aa3805ffd87510"}};
static void tick(CIPHERNES_Handle*h,int f,std::vector<int16_t>*pcm=nullptr){
 unsigned b=0;if(f%300>=240&&f%300<244)b=CIPHERNES_BTN_START;if(f%540>=350&&f%540<355)b=CIPHERNES_BTN_A;assert(ciphernes_run_frame_with_input(h,b,0));int16_t buf[8192];int n;while((n=ciphernes_take_audio_samples_i16(h,buf,8192))>0){if(pcm)pcm->insert(pcm->end(),buf,buf+n);}
}
int main(int ac,char**av){
 assert(ac==5);const int id=std::atoi(av[4]);assert(id>=12&&id<=14);const auto* expected=id==12?expected0:(id==13?expected1:expected2);assert(ciphernes_compatibility_entry_count()==16);auto v=read(av[1]),retail=read(av[2]),n=read(av[3]);assert(v.size()==(id==14?1048592u:524304u));
 auto a=fresh(),b=fresh(),c=fresh();auto*x=a.get(),*y=b.get(),*z=c.get();for(auto*h:{x,y,z})assert(ciphernes_set_power_on_ram_profile(h,-1));
 assert(ciphernes_set_compatibility_mode(y,1)&&ciphernes_set_compatibility_mode(z,1)&&ciphernes_load_rom(x,av[1])&&ciphernes_load_rom(y,av[1]));install(z,v,"changed-name.nes");assert(!profile(x)&&profile(y)==id&&profile(z)==id);
 std::vector<int16_t> pcm[3];int i=0;V mid;
 for(int f=1;f<=3000;++f){int j=0;for(auto*h:{x,y,z})tick(h,f,&pcm[j++]);if(f==1200)mid=state(y);
  if(f!=expected[i].frame)continue;const auto &p=expected[i++];j=0;for(auto*h:{x,y,z}){assert(framehash(h)==(j?p.onV:p.offV));assert(ciphernes_image::sha256(reinterpret_cast<const uint8_t*>(pcm[j].data()),pcm[j].size()*2)==(j?p.onA:p.offA));++j;}}
 assert(i==16&&state(y)==state(z));const auto sy=state(y),sx=state(x);
 assert(!ciphernes_load_state(x,sy.data(),sy.size())&&state(x)==sx&&!ciphernes_load_state(y,sx.data(),sx.size())&&state(y)==sy);
 assert(ciphernes_load_state(y,mid.data(),mid.size()));for(int f=1201;f<=3000;++f)tick(y,f);assert(state(y)==sy);
 install(z,retail,"A Chinese Odyssey.nes");auto native=state(z);assert(!profile(z)&&!ciphernes_load_state(z,sy.data(),sy.size())&&state(z)==native);
 ciphernes_reset_hard(y);assert(profile(y)==id);for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].onV);ciphernes_reset_soft(y);assert(profile(y)==id);assert(scene(y,420).colors.size()>1);
 assert(ciphernes_set_compatibility_mode(y,0)&&!profile(y));for(int f=1;f<=180;++f)tick(y,f);assert(framehash(y)==expected[2].offV);
 for(size_t pos:{size_t(8),size_t(96),size_t(32900),size_t(255000)}){V copy=v;copy[pos]^=1;install(z,copy,av[1]);assert(!profile(z));}
 V larger=v;larger.push_back(0);install(z,larger,av[1]);assert(!profile(z));
 auto l=fresh(),r=fresh();auto*u=l.get(),*t=r.get();for(auto*h:{u,t}){assert(ciphernes_set_compatibility_mode(h,1));install(h,v,"last.nes");tick(h,1);install(h,n,av[1]);assert(!profile(h));}
 assert(ciphernes_set_compatibility_mode(u,0)&&state(u)==state(t));auto aa=scene(u,180),bb=scene(t,180);assert(aa.image==bb.image&&aa.pcm==bb.pcm&&state(u)==state(t));
 ciphernes_unload_rom(z);assert(!profile(z));install(z,v,"renamed.again.nes");assert(profile(z)==id);
 puts("PASS: 16 independent video and cumulative sound checks to 3000 frames each in strict file, optional file and anonymous image; retail/hash/length negatives; save-state isolation and replay; hard/soft reset, disable, unload, and unlisted parity.");
}
