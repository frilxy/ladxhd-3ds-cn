// Generated. Do not edit.
#include "types_impl.h"
#include <cstdio>
namespace plat { bool tune(const char*); }
// ---- GameBoyCPU.cs
auto ::GBSPlayer::GameBoyCPU::__ctor(::GBSPlayer::GeneralMemory* memory, ::GBSPlayer::Cartridge* cartridge, ::GBSPlayer::Sound* gbSound) -> ::GBSPlayer::GameBoyCPU* {
    this->maxSoundCycles = 95.10893424036281;
    this->maxPlayCycles = 70221.06f;
    this->IdleAddress = ((uint16_t)61453);
    (this->_memory = memory);
    (this->_cartridge = cartridge);
    (this->_gbSound = gbSound);
    (this->ops = ::System::Array<::System::Delegate<void()>*>::Of({([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2322, __t1, [__t1]() -> void { __t1->NOP(); }); }()), ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2323, __t2, [__t2]() -> void { __t2->LD_BC_d16(); }); }()), ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2324, __t3, [__t3]() -> void { __t3->LD_aBC_A(); }); }()), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2325, __t4, [__t4]() -> void { __t4->INC_BC(); }); }()), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2326, __t5, [__t5]() -> void { __t5->INC_B(); }); }()), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2327, __t6, [__t6]() -> void { __t6->DEC_B(); }); }()), ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2328, __t7, [__t7]() -> void { __t7->LD_B_d8(); }); }()), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2329, __t8, [__t8]() -> void { __t8->RLCA(); }); }()), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2330, __t9, [__t9]() -> void { __t9->LD_a16_SP(); }); }()), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2331, __t10, [__t10]() -> void { __t10->ADD_HL_BC(); }); }()), ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2332, __t11, [__t11]() -> void { __t11->LD_A_aBC(); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)2333, __t12, [__t12]() -> void { __t12->DEC_BC(); }); }()), ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)2334, __t13, [__t13]() -> void { __t13->INC_C(); }); }()), ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2335, __t14, [__t14]() -> void { __t14->DEC_C(); }); }()), ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)2336, __t15, [__t15]() -> void { __t15->LD_C_d8(); }); }()), ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)2337, __t16, [__t16]() -> void { __t16->RRCA(); }); }()), ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)2338, __t17, [__t17]() -> void { __t17->STOP(); }); }()), ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)2339, __t18, [__t18]() -> void { __t18->LD_DE_d16(); }); }()), ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)2340, __t19, [__t19]() -> void { __t19->LD_aDE_A(); }); }()), ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)2341, __t20, [__t20]() -> void { __t20->INC_DE(); }); }()), ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)2342, __t21, [__t21]() -> void { __t21->INC_D(); }); }()), ([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)2343, __t22, [__t22]() -> void { __t22->DEC_D(); }); }()), ([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)2344, __t23, [__t23]() -> void { __t23->LD_D_d8(); }); }()), ([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)2345, __t24, [__t24]() -> void { __t24->RLA(); }); }()), ([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)2346, __t25, [__t25]() -> void { __t25->JR_d8(); }); }()), ([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)2347, __t26, [__t26]() -> void { __t26->ADD_HL_DE(); }); }()), ([&]() { auto __t27 = this; return ::System::Delegate<void()>::Method((intptr_t)2348, __t27, [__t27]() -> void { __t27->LD_A_aDE(); }); }()), ([&]() { auto __t28 = this; return ::System::Delegate<void()>::Method((intptr_t)2349, __t28, [__t28]() -> void { __t28->DEC_DE(); }); }()), ([&]() { auto __t29 = this; return ::System::Delegate<void()>::Method((intptr_t)2350, __t29, [__t29]() -> void { __t29->INC_E(); }); }()), ([&]() { auto __t30 = this; return ::System::Delegate<void()>::Method((intptr_t)2351, __t30, [__t30]() -> void { __t30->DEC_E(); }); }()), ([&]() { auto __t31 = this; return ::System::Delegate<void()>::Method((intptr_t)2352, __t31, [__t31]() -> void { __t31->LD_E_d8(); }); }()), ([&]() { auto __t32 = this; return ::System::Delegate<void()>::Method((intptr_t)2353, __t32, [__t32]() -> void { __t32->RRA(); }); }()), ([&]() { auto __t33 = this; return ::System::Delegate<void()>::Method((intptr_t)2354, __t33, [__t33]() -> void { __t33->JR_NZ_a8(); }); }()), ([&]() { auto __t34 = this; return ::System::Delegate<void()>::Method((intptr_t)2355, __t34, [__t34]() -> void { __t34->LD_HL_d16(); }); }()), ([&]() { auto __t35 = this; return ::System::Delegate<void()>::Method((intptr_t)2356, __t35, [__t35]() -> void { __t35->LD_aHLp_A(); }); }()), ([&]() { auto __t36 = this; return ::System::Delegate<void()>::Method((intptr_t)2357, __t36, [__t36]() -> void { __t36->INC_HL(); }); }()), ([&]() { auto __t37 = this; return ::System::Delegate<void()>::Method((intptr_t)2358, __t37, [__t37]() -> void { __t37->INC_H(); }); }()), ([&]() { auto __t38 = this; return ::System::Delegate<void()>::Method((intptr_t)2359, __t38, [__t38]() -> void { __t38->DEC_H(); }); }()), ([&]() { auto __t39 = this; return ::System::Delegate<void()>::Method((intptr_t)2360, __t39, [__t39]() -> void { __t39->LD_H_d8(); }); }()), ([&]() { auto __t40 = this; return ::System::Delegate<void()>::Method((intptr_t)2361, __t40, [__t40]() -> void { __t40->DAA(); }); }()), ([&]() { auto __t41 = this; return ::System::Delegate<void()>::Method((intptr_t)2362, __t41, [__t41]() -> void { __t41->JR_Z_a8(); }); }()), ([&]() { auto __t42 = this; return ::System::Delegate<void()>::Method((intptr_t)2363, __t42, [__t42]() -> void { __t42->ADD_HL_HL(); }); }()), ([&]() { auto __t43 = this; return ::System::Delegate<void()>::Method((intptr_t)2364, __t43, [__t43]() -> void { __t43->LD_A_aHLp(); }); }()), ([&]() { auto __t44 = this; return ::System::Delegate<void()>::Method((intptr_t)2365, __t44, [__t44]() -> void { __t44->DEC_HL(); }); }()), ([&]() { auto __t45 = this; return ::System::Delegate<void()>::Method((intptr_t)2366, __t45, [__t45]() -> void { __t45->INC_L(); }); }()), ([&]() { auto __t46 = this; return ::System::Delegate<void()>::Method((intptr_t)2367, __t46, [__t46]() -> void { __t46->DEC_L(); }); }()), ([&]() { auto __t47 = this; return ::System::Delegate<void()>::Method((intptr_t)2368, __t47, [__t47]() -> void { __t47->LD_L_d8(); }); }()), ([&]() { auto __t48 = this; return ::System::Delegate<void()>::Method((intptr_t)2369, __t48, [__t48]() -> void { __t48->CPL(); }); }()), ([&]() { auto __t49 = this; return ::System::Delegate<void()>::Method((intptr_t)2370, __t49, [__t49]() -> void { __t49->JR_NC_a8(); }); }()), ([&]() { auto __t50 = this; return ::System::Delegate<void()>::Method((intptr_t)2371, __t50, [__t50]() -> void { __t50->LD_SP_d16(); }); }()), ([&]() { auto __t51 = this; return ::System::Delegate<void()>::Method((intptr_t)2372, __t51, [__t51]() -> void { __t51->LD_aHLm_A(); }); }()), ([&]() { auto __t52 = this; return ::System::Delegate<void()>::Method((intptr_t)2373, __t52, [__t52]() -> void { __t52->INC_SP(); }); }()), ([&]() { auto __t53 = this; return ::System::Delegate<void()>::Method((intptr_t)2374, __t53, [__t53]() -> void { __t53->INC_aHL(); }); }()), ([&]() { auto __t54 = this; return ::System::Delegate<void()>::Method((intptr_t)2375, __t54, [__t54]() -> void { __t54->DEC_aHL(); }); }()), ([&]() { auto __t55 = this; return ::System::Delegate<void()>::Method((intptr_t)2376, __t55, [__t55]() -> void { __t55->LD_aHL_d8(); }); }()), ([&]() { auto __t56 = this; return ::System::Delegate<void()>::Method((intptr_t)2377, __t56, [__t56]() -> void { __t56->SCF(); }); }()), ([&]() { auto __t57 = this; return ::System::Delegate<void()>::Method((intptr_t)2378, __t57, [__t57]() -> void { __t57->JR_C_a8(); }); }()), ([&]() { auto __t58 = this; return ::System::Delegate<void()>::Method((intptr_t)2379, __t58, [__t58]() -> void { __t58->ADD_HL_SP(); }); }()), ([&]() { auto __t59 = this; return ::System::Delegate<void()>::Method((intptr_t)2380, __t59, [__t59]() -> void { __t59->LD_A_aHLm(); }); }()), ([&]() { auto __t60 = this; return ::System::Delegate<void()>::Method((intptr_t)2381, __t60, [__t60]() -> void { __t60->DEC_SP(); }); }()), ([&]() { auto __t61 = this; return ::System::Delegate<void()>::Method((intptr_t)2382, __t61, [__t61]() -> void { __t61->INC_A(); }); }()), ([&]() { auto __t62 = this; return ::System::Delegate<void()>::Method((intptr_t)2383, __t62, [__t62]() -> void { __t62->DEC_A(); }); }()), ([&]() { auto __t63 = this; return ::System::Delegate<void()>::Method((intptr_t)2384, __t63, [__t63]() -> void { __t63->LD_A_d8(); }); }()), ([&]() { auto __t64 = this; return ::System::Delegate<void()>::Method((intptr_t)2385, __t64, [__t64]() -> void { __t64->CCF(); }); }()), ([&]() { auto __t65 = this; return ::System::Delegate<void()>::Method((intptr_t)2386, __t65, [__t65]() -> void { __t65->LD_B_B(); }); }()), ([&]() { auto __t66 = this; return ::System::Delegate<void()>::Method((intptr_t)2387, __t66, [__t66]() -> void { __t66->LD_B_C(); }); }()), ([&]() { auto __t67 = this; return ::System::Delegate<void()>::Method((intptr_t)2388, __t67, [__t67]() -> void { __t67->LD_B_D(); }); }()), ([&]() { auto __t68 = this; return ::System::Delegate<void()>::Method((intptr_t)2389, __t68, [__t68]() -> void { __t68->LD_B_E(); }); }()), ([&]() { auto __t69 = this; return ::System::Delegate<void()>::Method((intptr_t)2390, __t69, [__t69]() -> void { __t69->LD_B_H(); }); }()), ([&]() { auto __t70 = this; return ::System::Delegate<void()>::Method((intptr_t)2391, __t70, [__t70]() -> void { __t70->LD_B_L(); }); }()), ([&]() { auto __t71 = this; return ::System::Delegate<void()>::Method((intptr_t)2392, __t71, [__t71]() -> void { __t71->LD_B_aHL(); }); }()), ([&]() { auto __t72 = this; return ::System::Delegate<void()>::Method((intptr_t)2393, __t72, [__t72]() -> void { __t72->LD_B_A(); }); }()), ([&]() { auto __t73 = this; return ::System::Delegate<void()>::Method((intptr_t)2394, __t73, [__t73]() -> void { __t73->LD_C_B(); }); }()), ([&]() { auto __t74 = this; return ::System::Delegate<void()>::Method((intptr_t)2395, __t74, [__t74]() -> void { __t74->LD_C_C(); }); }()), ([&]() { auto __t75 = this; return ::System::Delegate<void()>::Method((intptr_t)2396, __t75, [__t75]() -> void { __t75->LD_C_D(); }); }()), ([&]() { auto __t76 = this; return ::System::Delegate<void()>::Method((intptr_t)2397, __t76, [__t76]() -> void { __t76->LD_C_E(); }); }()), ([&]() { auto __t77 = this; return ::System::Delegate<void()>::Method((intptr_t)2398, __t77, [__t77]() -> void { __t77->LD_C_H(); }); }()), ([&]() { auto __t78 = this; return ::System::Delegate<void()>::Method((intptr_t)2399, __t78, [__t78]() -> void { __t78->LD_C_L(); }); }()), ([&]() { auto __t79 = this; return ::System::Delegate<void()>::Method((intptr_t)2400, __t79, [__t79]() -> void { __t79->LD_C_aHL(); }); }()), ([&]() { auto __t80 = this; return ::System::Delegate<void()>::Method((intptr_t)2401, __t80, [__t80]() -> void { __t80->LD_C_A(); }); }()), ([&]() { auto __t81 = this; return ::System::Delegate<void()>::Method((intptr_t)2402, __t81, [__t81]() -> void { __t81->LD_D_B(); }); }()), ([&]() { auto __t82 = this; return ::System::Delegate<void()>::Method((intptr_t)2403, __t82, [__t82]() -> void { __t82->LD_D_C(); }); }()), ([&]() { auto __t83 = this; return ::System::Delegate<void()>::Method((intptr_t)2404, __t83, [__t83]() -> void { __t83->LD_D_D(); }); }()), ([&]() { auto __t84 = this; return ::System::Delegate<void()>::Method((intptr_t)2405, __t84, [__t84]() -> void { __t84->LD_D_E(); }); }()), ([&]() { auto __t85 = this; return ::System::Delegate<void()>::Method((intptr_t)2406, __t85, [__t85]() -> void { __t85->LD_D_H(); }); }()), ([&]() { auto __t86 = this; return ::System::Delegate<void()>::Method((intptr_t)2407, __t86, [__t86]() -> void { __t86->LD_D_L(); }); }()), ([&]() { auto __t87 = this; return ::System::Delegate<void()>::Method((intptr_t)2408, __t87, [__t87]() -> void { __t87->LD_D_aHL(); }); }()), ([&]() { auto __t88 = this; return ::System::Delegate<void()>::Method((intptr_t)2409, __t88, [__t88]() -> void { __t88->LD_D_A(); }); }()), ([&]() { auto __t89 = this; return ::System::Delegate<void()>::Method((intptr_t)2410, __t89, [__t89]() -> void { __t89->LD_E_B(); }); }()), ([&]() { auto __t90 = this; return ::System::Delegate<void()>::Method((intptr_t)2411, __t90, [__t90]() -> void { __t90->LD_E_C(); }); }()), ([&]() { auto __t91 = this; return ::System::Delegate<void()>::Method((intptr_t)2412, __t91, [__t91]() -> void { __t91->LD_E_D(); }); }()), ([&]() { auto __t92 = this; return ::System::Delegate<void()>::Method((intptr_t)2413, __t92, [__t92]() -> void { __t92->LD_E_E(); }); }()), ([&]() { auto __t93 = this; return ::System::Delegate<void()>::Method((intptr_t)2414, __t93, [__t93]() -> void { __t93->LD_E_H(); }); }()), ([&]() { auto __t94 = this; return ::System::Delegate<void()>::Method((intptr_t)2415, __t94, [__t94]() -> void { __t94->LD_E_L(); }); }()), ([&]() { auto __t95 = this; return ::System::Delegate<void()>::Method((intptr_t)2416, __t95, [__t95]() -> void { __t95->LD_E_aHL(); }); }()), ([&]() { auto __t96 = this; return ::System::Delegate<void()>::Method((intptr_t)2417, __t96, [__t96]() -> void { __t96->LD_E_A(); }); }()), ([&]() { auto __t97 = this; return ::System::Delegate<void()>::Method((intptr_t)2418, __t97, [__t97]() -> void { __t97->LD_H_B(); }); }()), ([&]() { auto __t98 = this; return ::System::Delegate<void()>::Method((intptr_t)2419, __t98, [__t98]() -> void { __t98->LD_H_C(); }); }()), ([&]() { auto __t99 = this; return ::System::Delegate<void()>::Method((intptr_t)2420, __t99, [__t99]() -> void { __t99->LD_H_D(); }); }()), ([&]() { auto __t100 = this; return ::System::Delegate<void()>::Method((intptr_t)2421, __t100, [__t100]() -> void { __t100->LD_H_E(); }); }()), ([&]() { auto __t101 = this; return ::System::Delegate<void()>::Method((intptr_t)2422, __t101, [__t101]() -> void { __t101->LD_H_H(); }); }()), ([&]() { auto __t102 = this; return ::System::Delegate<void()>::Method((intptr_t)2423, __t102, [__t102]() -> void { __t102->LD_H_L(); }); }()), ([&]() { auto __t103 = this; return ::System::Delegate<void()>::Method((intptr_t)2424, __t103, [__t103]() -> void { __t103->LD_H_aHL(); }); }()), ([&]() { auto __t104 = this; return ::System::Delegate<void()>::Method((intptr_t)2425, __t104, [__t104]() -> void { __t104->LD_H_A(); }); }()), ([&]() { auto __t105 = this; return ::System::Delegate<void()>::Method((intptr_t)2426, __t105, [__t105]() -> void { __t105->LD_L_B(); }); }()), ([&]() { auto __t106 = this; return ::System::Delegate<void()>::Method((intptr_t)2427, __t106, [__t106]() -> void { __t106->LD_L_C(); }); }()), ([&]() { auto __t107 = this; return ::System::Delegate<void()>::Method((intptr_t)2428, __t107, [__t107]() -> void { __t107->LD_L_D(); }); }()), ([&]() { auto __t108 = this; return ::System::Delegate<void()>::Method((intptr_t)2429, __t108, [__t108]() -> void { __t108->LD_L_E(); }); }()), ([&]() { auto __t109 = this; return ::System::Delegate<void()>::Method((intptr_t)2430, __t109, [__t109]() -> void { __t109->LD_L_H(); }); }()), ([&]() { auto __t110 = this; return ::System::Delegate<void()>::Method((intptr_t)2431, __t110, [__t110]() -> void { __t110->LD_L_L(); }); }()), ([&]() { auto __t111 = this; return ::System::Delegate<void()>::Method((intptr_t)2432, __t111, [__t111]() -> void { __t111->LD_L_aHL(); }); }()), ([&]() { auto __t112 = this; return ::System::Delegate<void()>::Method((intptr_t)2433, __t112, [__t112]() -> void { __t112->LD_L_A(); }); }()), ([&]() { auto __t113 = this; return ::System::Delegate<void()>::Method((intptr_t)2434, __t113, [__t113]() -> void { __t113->LD_aHL_B(); }); }()), ([&]() { auto __t114 = this; return ::System::Delegate<void()>::Method((intptr_t)2435, __t114, [__t114]() -> void { __t114->LD_aHL_C(); }); }()), ([&]() { auto __t115 = this; return ::System::Delegate<void()>::Method((intptr_t)2436, __t115, [__t115]() -> void { __t115->LD_aHL_D(); }); }()), ([&]() { auto __t116 = this; return ::System::Delegate<void()>::Method((intptr_t)2437, __t116, [__t116]() -> void { __t116->LD_aHL_E(); }); }()), ([&]() { auto __t117 = this; return ::System::Delegate<void()>::Method((intptr_t)2438, __t117, [__t117]() -> void { __t117->LD_aHL_H(); }); }()), ([&]() { auto __t118 = this; return ::System::Delegate<void()>::Method((intptr_t)2439, __t118, [__t118]() -> void { __t118->LD_aHL_L(); }); }()), ([&]() { auto __t119 = this; return ::System::Delegate<void()>::Method((intptr_t)2440, __t119, [__t119]() -> void { __t119->HALT(); }); }()), ([&]() { auto __t120 = this; return ::System::Delegate<void()>::Method((intptr_t)2441, __t120, [__t120]() -> void { __t120->LD_aHL_A(); }); }()), ([&]() { auto __t121 = this; return ::System::Delegate<void()>::Method((intptr_t)2442, __t121, [__t121]() -> void { __t121->LD_A_B(); }); }()), ([&]() { auto __t122 = this; return ::System::Delegate<void()>::Method((intptr_t)2443, __t122, [__t122]() -> void { __t122->LD_A_C(); }); }()), ([&]() { auto __t123 = this; return ::System::Delegate<void()>::Method((intptr_t)2444, __t123, [__t123]() -> void { __t123->LD_A_D(); }); }()), ([&]() { auto __t124 = this; return ::System::Delegate<void()>::Method((intptr_t)2445, __t124, [__t124]() -> void { __t124->LD_A_E(); }); }()), ([&]() { auto __t125 = this; return ::System::Delegate<void()>::Method((intptr_t)2446, __t125, [__t125]() -> void { __t125->LD_A_H(); }); }()), ([&]() { auto __t126 = this; return ::System::Delegate<void()>::Method((intptr_t)2447, __t126, [__t126]() -> void { __t126->LD_A_L(); }); }()), ([&]() { auto __t127 = this; return ::System::Delegate<void()>::Method((intptr_t)2448, __t127, [__t127]() -> void { __t127->LD_A_aHL(); }); }()), ([&]() { auto __t128 = this; return ::System::Delegate<void()>::Method((intptr_t)2449, __t128, [__t128]() -> void { __t128->LD_A_A(); }); }()), ([&]() { auto __t129 = this; return ::System::Delegate<void()>::Method((intptr_t)2450, __t129, [__t129]() -> void { __t129->ADD_A_B(); }); }()), ([&]() { auto __t130 = this; return ::System::Delegate<void()>::Method((intptr_t)2451, __t130, [__t130]() -> void { __t130->ADD_A_C(); }); }()), ([&]() { auto __t131 = this; return ::System::Delegate<void()>::Method((intptr_t)2452, __t131, [__t131]() -> void { __t131->ADD_A_D(); }); }()), ([&]() { auto __t132 = this; return ::System::Delegate<void()>::Method((intptr_t)2453, __t132, [__t132]() -> void { __t132->ADD_A_E(); }); }()), ([&]() { auto __t133 = this; return ::System::Delegate<void()>::Method((intptr_t)2454, __t133, [__t133]() -> void { __t133->ADD_A_H(); }); }()), ([&]() { auto __t134 = this; return ::System::Delegate<void()>::Method((intptr_t)2455, __t134, [__t134]() -> void { __t134->ADD_A_L(); }); }()), ([&]() { auto __t135 = this; return ::System::Delegate<void()>::Method((intptr_t)2456, __t135, [__t135]() -> void { __t135->ADD_A_aHL(); }); }()), ([&]() { auto __t136 = this; return ::System::Delegate<void()>::Method((intptr_t)2457, __t136, [__t136]() -> void { __t136->ADD_A_A(); }); }()), ([&]() { auto __t137 = this; return ::System::Delegate<void()>::Method((intptr_t)2458, __t137, [__t137]() -> void { __t137->ADC_A_B(); }); }()), ([&]() { auto __t138 = this; return ::System::Delegate<void()>::Method((intptr_t)2459, __t138, [__t138]() -> void { __t138->ADC_A_C(); }); }()), ([&]() { auto __t139 = this; return ::System::Delegate<void()>::Method((intptr_t)2460, __t139, [__t139]() -> void { __t139->ADC_A_D(); }); }()), ([&]() { auto __t140 = this; return ::System::Delegate<void()>::Method((intptr_t)2461, __t140, [__t140]() -> void { __t140->ADC_A_E(); }); }()), ([&]() { auto __t141 = this; return ::System::Delegate<void()>::Method((intptr_t)2462, __t141, [__t141]() -> void { __t141->ADC_A_H(); }); }()), ([&]() { auto __t142 = this; return ::System::Delegate<void()>::Method((intptr_t)2463, __t142, [__t142]() -> void { __t142->ADC_A_L(); }); }()), ([&]() { auto __t143 = this; return ::System::Delegate<void()>::Method((intptr_t)2464, __t143, [__t143]() -> void { __t143->ADC_A_aHL(); }); }()), ([&]() { auto __t144 = this; return ::System::Delegate<void()>::Method((intptr_t)2465, __t144, [__t144]() -> void { __t144->ADC_A_A(); }); }()), ([&]() { auto __t145 = this; return ::System::Delegate<void()>::Method((intptr_t)2466, __t145, [__t145]() -> void { __t145->SUB_B(); }); }()), ([&]() { auto __t146 = this; return ::System::Delegate<void()>::Method((intptr_t)2467, __t146, [__t146]() -> void { __t146->SUB_C(); }); }()), ([&]() { auto __t147 = this; return ::System::Delegate<void()>::Method((intptr_t)2468, __t147, [__t147]() -> void { __t147->SUB_D(); }); }()), ([&]() { auto __t148 = this; return ::System::Delegate<void()>::Method((intptr_t)2469, __t148, [__t148]() -> void { __t148->SUB_E(); }); }()), ([&]() { auto __t149 = this; return ::System::Delegate<void()>::Method((intptr_t)2470, __t149, [__t149]() -> void { __t149->SUB_H(); }); }()), ([&]() { auto __t150 = this; return ::System::Delegate<void()>::Method((intptr_t)2471, __t150, [__t150]() -> void { __t150->SUB_L(); }); }()), ([&]() { auto __t151 = this; return ::System::Delegate<void()>::Method((intptr_t)2472, __t151, [__t151]() -> void { __t151->SUB_aHL(); }); }()), ([&]() { auto __t152 = this; return ::System::Delegate<void()>::Method((intptr_t)2473, __t152, [__t152]() -> void { __t152->SUB_A(); }); }()), ([&]() { auto __t153 = this; return ::System::Delegate<void()>::Method((intptr_t)2474, __t153, [__t153]() -> void { __t153->SBC_A_B(); }); }()), ([&]() { auto __t154 = this; return ::System::Delegate<void()>::Method((intptr_t)2475, __t154, [__t154]() -> void { __t154->SBC_A_C(); }); }()), ([&]() { auto __t155 = this; return ::System::Delegate<void()>::Method((intptr_t)2476, __t155, [__t155]() -> void { __t155->SBC_A_D(); }); }()), ([&]() { auto __t156 = this; return ::System::Delegate<void()>::Method((intptr_t)2477, __t156, [__t156]() -> void { __t156->SBC_A_E(); }); }()), ([&]() { auto __t157 = this; return ::System::Delegate<void()>::Method((intptr_t)2478, __t157, [__t157]() -> void { __t157->SBC_A_H(); }); }()), ([&]() { auto __t158 = this; return ::System::Delegate<void()>::Method((intptr_t)2479, __t158, [__t158]() -> void { __t158->SBC_A_L(); }); }()), ([&]() { auto __t159 = this; return ::System::Delegate<void()>::Method((intptr_t)2480, __t159, [__t159]() -> void { __t159->SBC_A_aHL(); }); }()), ([&]() { auto __t160 = this; return ::System::Delegate<void()>::Method((intptr_t)2481, __t160, [__t160]() -> void { __t160->SBC_A_A(); }); }()), ([&]() { auto __t161 = this; return ::System::Delegate<void()>::Method((intptr_t)2482, __t161, [__t161]() -> void { __t161->AND_B(); }); }()), ([&]() { auto __t162 = this; return ::System::Delegate<void()>::Method((intptr_t)2483, __t162, [__t162]() -> void { __t162->AND_C(); }); }()), ([&]() { auto __t163 = this; return ::System::Delegate<void()>::Method((intptr_t)2484, __t163, [__t163]() -> void { __t163->AND_D(); }); }()), ([&]() { auto __t164 = this; return ::System::Delegate<void()>::Method((intptr_t)2485, __t164, [__t164]() -> void { __t164->AND_E(); }); }()), ([&]() { auto __t165 = this; return ::System::Delegate<void()>::Method((intptr_t)2486, __t165, [__t165]() -> void { __t165->AND_H(); }); }()), ([&]() { auto __t166 = this; return ::System::Delegate<void()>::Method((intptr_t)2487, __t166, [__t166]() -> void { __t166->AND_L(); }); }()), ([&]() { auto __t167 = this; return ::System::Delegate<void()>::Method((intptr_t)2488, __t167, [__t167]() -> void { __t167->AND_aHL(); }); }()), ([&]() { auto __t168 = this; return ::System::Delegate<void()>::Method((intptr_t)2489, __t168, [__t168]() -> void { __t168->AND_A(); }); }()), ([&]() { auto __t169 = this; return ::System::Delegate<void()>::Method((intptr_t)2490, __t169, [__t169]() -> void { __t169->XOR_B(); }); }()), ([&]() { auto __t170 = this; return ::System::Delegate<void()>::Method((intptr_t)2491, __t170, [__t170]() -> void { __t170->XOR_C(); }); }()), ([&]() { auto __t171 = this; return ::System::Delegate<void()>::Method((intptr_t)2492, __t171, [__t171]() -> void { __t171->XOR_D(); }); }()), ([&]() { auto __t172 = this; return ::System::Delegate<void()>::Method((intptr_t)2493, __t172, [__t172]() -> void { __t172->XOR_E(); }); }()), ([&]() { auto __t173 = this; return ::System::Delegate<void()>::Method((intptr_t)2494, __t173, [__t173]() -> void { __t173->XOR_H(); }); }()), ([&]() { auto __t174 = this; return ::System::Delegate<void()>::Method((intptr_t)2495, __t174, [__t174]() -> void { __t174->XOR_L(); }); }()), ([&]() { auto __t175 = this; return ::System::Delegate<void()>::Method((intptr_t)2496, __t175, [__t175]() -> void { __t175->XOR_aHL(); }); }()), ([&]() { auto __t176 = this; return ::System::Delegate<void()>::Method((intptr_t)2497, __t176, [__t176]() -> void { __t176->XOR_A(); }); }()), ([&]() { auto __t177 = this; return ::System::Delegate<void()>::Method((intptr_t)2498, __t177, [__t177]() -> void { __t177->OR_B(); }); }()), ([&]() { auto __t178 = this; return ::System::Delegate<void()>::Method((intptr_t)2499, __t178, [__t178]() -> void { __t178->OR_C(); }); }()), ([&]() { auto __t179 = this; return ::System::Delegate<void()>::Method((intptr_t)2500, __t179, [__t179]() -> void { __t179->OR_D(); }); }()), ([&]() { auto __t180 = this; return ::System::Delegate<void()>::Method((intptr_t)2501, __t180, [__t180]() -> void { __t180->OR_E(); }); }()), ([&]() { auto __t181 = this; return ::System::Delegate<void()>::Method((intptr_t)2502, __t181, [__t181]() -> void { __t181->OR_H(); }); }()), ([&]() { auto __t182 = this; return ::System::Delegate<void()>::Method((intptr_t)2503, __t182, [__t182]() -> void { __t182->OR_L(); }); }()), ([&]() { auto __t183 = this; return ::System::Delegate<void()>::Method((intptr_t)2504, __t183, [__t183]() -> void { __t183->OR_aHL(); }); }()), ([&]() { auto __t184 = this; return ::System::Delegate<void()>::Method((intptr_t)2505, __t184, [__t184]() -> void { __t184->OR_A(); }); }()), ([&]() { auto __t185 = this; return ::System::Delegate<void()>::Method((intptr_t)2506, __t185, [__t185]() -> void { __t185->CP_B(); }); }()), ([&]() { auto __t186 = this; return ::System::Delegate<void()>::Method((intptr_t)2507, __t186, [__t186]() -> void { __t186->CP_C(); }); }()), ([&]() { auto __t187 = this; return ::System::Delegate<void()>::Method((intptr_t)2508, __t187, [__t187]() -> void { __t187->CP_D(); }); }()), ([&]() { auto __t188 = this; return ::System::Delegate<void()>::Method((intptr_t)2509, __t188, [__t188]() -> void { __t188->CP_E(); }); }()), ([&]() { auto __t189 = this; return ::System::Delegate<void()>::Method((intptr_t)2510, __t189, [__t189]() -> void { __t189->CP_H(); }); }()), ([&]() { auto __t190 = this; return ::System::Delegate<void()>::Method((intptr_t)2511, __t190, [__t190]() -> void { __t190->CP_L(); }); }()), ([&]() { auto __t191 = this; return ::System::Delegate<void()>::Method((intptr_t)2512, __t191, [__t191]() -> void { __t191->CP_aHL(); }); }()), ([&]() { auto __t192 = this; return ::System::Delegate<void()>::Method((intptr_t)2513, __t192, [__t192]() -> void { __t192->CP_A(); }); }()), ([&]() { auto __t193 = this; return ::System::Delegate<void()>::Method((intptr_t)2514, __t193, [__t193]() -> void { __t193->RET_NZ(); }); }()), ([&]() { auto __t194 = this; return ::System::Delegate<void()>::Method((intptr_t)2515, __t194, [__t194]() -> void { __t194->POP_BC(); }); }()), ([&]() { auto __t195 = this; return ::System::Delegate<void()>::Method((intptr_t)2516, __t195, [__t195]() -> void { __t195->JP_NZ_a16(); }); }()), ([&]() { auto __t196 = this; return ::System::Delegate<void()>::Method((intptr_t)2517, __t196, [__t196]() -> void { __t196->JP_a16(); }); }()), ([&]() { auto __t197 = this; return ::System::Delegate<void()>::Method((intptr_t)2518, __t197, [__t197]() -> void { __t197->CALL_NZ_a16(); }); }()), ([&]() { auto __t198 = this; return ::System::Delegate<void()>::Method((intptr_t)2519, __t198, [__t198]() -> void { __t198->PUSH_BC(); }); }()), ([&]() { auto __t199 = this; return ::System::Delegate<void()>::Method((intptr_t)2520, __t199, [__t199]() -> void { __t199->ADD_A_d8(); }); }()), ([&]() { auto __t200 = this; return ::System::Delegate<void()>::Method((intptr_t)2521, __t200, [__t200]() -> void { __t200->RST_00H(); }); }()), ([&]() { auto __t201 = this; return ::System::Delegate<void()>::Method((intptr_t)2522, __t201, [__t201]() -> void { __t201->RET_Z(); }); }()), ([&]() { auto __t202 = this; return ::System::Delegate<void()>::Method((intptr_t)2523, __t202, [__t202]() -> void { __t202->RET(); }); }()), ([&]() { auto __t203 = this; return ::System::Delegate<void()>::Method((intptr_t)2524, __t203, [__t203]() -> void { __t203->JP_Z_a16(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), ([&]() { auto __t204 = this; return ::System::Delegate<void()>::Method((intptr_t)2525, __t204, [__t204]() -> void { __t204->CALL_Z_a16(); }); }()), ([&]() { auto __t205 = this; return ::System::Delegate<void()>::Method((intptr_t)2526, __t205, [__t205]() -> void { __t205->CALL_a16(); }); }()), ([&]() { auto __t206 = this; return ::System::Delegate<void()>::Method((intptr_t)2527, __t206, [__t206]() -> void { __t206->ADC_A_d8(); }); }()), ([&]() { auto __t207 = this; return ::System::Delegate<void()>::Method((intptr_t)2528, __t207, [__t207]() -> void { __t207->RST_08H(); }); }()), ([&]() { auto __t208 = this; return ::System::Delegate<void()>::Method((intptr_t)2529, __t208, [__t208]() -> void { __t208->RET_NC(); }); }()), ([&]() { auto __t209 = this; return ::System::Delegate<void()>::Method((intptr_t)2530, __t209, [__t209]() -> void { __t209->POP_DE(); }); }()), ([&]() { auto __t210 = this; return ::System::Delegate<void()>::Method((intptr_t)2531, __t210, [__t210]() -> void { __t210->JP_NC_a16(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), ([&]() { auto __t211 = this; return ::System::Delegate<void()>::Method((intptr_t)2532, __t211, [__t211]() -> void { __t211->CALL_NC_a16(); }); }()), ([&]() { auto __t212 = this; return ::System::Delegate<void()>::Method((intptr_t)2533, __t212, [__t212]() -> void { __t212->PUSH_DE(); }); }()), ([&]() { auto __t213 = this; return ::System::Delegate<void()>::Method((intptr_t)2534, __t213, [__t213]() -> void { __t213->SUB_d8(); }); }()), ([&]() { auto __t214 = this; return ::System::Delegate<void()>::Method((intptr_t)2535, __t214, [__t214]() -> void { __t214->RST_10H(); }); }()), ([&]() { auto __t215 = this; return ::System::Delegate<void()>::Method((intptr_t)2536, __t215, [__t215]() -> void { __t215->RET_C(); }); }()), ([&]() { auto __t216 = this; return ::System::Delegate<void()>::Method((intptr_t)2537, __t216, [__t216]() -> void { __t216->RETI(); }); }()), ([&]() { auto __t217 = this; return ::System::Delegate<void()>::Method((intptr_t)2538, __t217, [__t217]() -> void { __t217->JP_C_a16(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), ([&]() { auto __t218 = this; return ::System::Delegate<void()>::Method((intptr_t)2539, __t218, [__t218]() -> void { __t218->CALL_C_a16(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), ([&]() { auto __t219 = this; return ::System::Delegate<void()>::Method((intptr_t)2540, __t219, [__t219]() -> void { __t219->SBC_A_d8(); }); }()), ([&]() { auto __t220 = this; return ::System::Delegate<void()>::Method((intptr_t)2541, __t220, [__t220]() -> void { __t220->RST_18H(); }); }()), ([&]() { auto __t221 = this; return ::System::Delegate<void()>::Method((intptr_t)2542, __t221, [__t221]() -> void { __t221->LDH_a8_A(); }); }()), ([&]() { auto __t222 = this; return ::System::Delegate<void()>::Method((intptr_t)2543, __t222, [__t222]() -> void { __t222->POP_HL(); }); }()), ([&]() { auto __t223 = this; return ::System::Delegate<void()>::Method((intptr_t)2544, __t223, [__t223]() -> void { __t223->LD_aC_A(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), ([&]() { auto __t224 = this; return ::System::Delegate<void()>::Method((intptr_t)2545, __t224, [__t224]() -> void { __t224->PUSH_HL(); }); }()), ([&]() { auto __t225 = this; return ::System::Delegate<void()>::Method((intptr_t)2546, __t225, [__t225]() -> void { __t225->AND_d8(); }); }()), ([&]() { auto __t226 = this; return ::System::Delegate<void()>::Method((intptr_t)2547, __t226, [__t226]() -> void { __t226->RST_20H(); }); }()), ([&]() { auto __t227 = this; return ::System::Delegate<void()>::Method((intptr_t)2548, __t227, [__t227]() -> void { __t227->ADD_SP_r8(); }); }()), ([&]() { auto __t228 = this; return ::System::Delegate<void()>::Method((intptr_t)2549, __t228, [__t228]() -> void { __t228->JP_aHL(); }); }()), ([&]() { auto __t229 = this; return ::System::Delegate<void()>::Method((intptr_t)2550, __t229, [__t229]() -> void { __t229->LD_a16_A(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), ([&]() { auto __t230 = this; return ::System::Delegate<void()>::Method((intptr_t)2551, __t230, [__t230]() -> void { __t230->XOR_d8(); }); }()), ([&]() { auto __t231 = this; return ::System::Delegate<void()>::Method((intptr_t)2552, __t231, [__t231]() -> void { __t231->RST_28H(); }); }()), ([&]() { auto __t232 = this; return ::System::Delegate<void()>::Method((intptr_t)2553, __t232, [__t232]() -> void { __t232->LDH_A_a8(); }); }()), ([&]() { auto __t233 = this; return ::System::Delegate<void()>::Method((intptr_t)2554, __t233, [__t233]() -> void { __t233->POP_AF(); }); }()), ([&]() { auto __t234 = this; return ::System::Delegate<void()>::Method((intptr_t)2555, __t234, [__t234]() -> void { __t234->LD_A_aC(); }); }()), ([&]() { auto __t235 = this; return ::System::Delegate<void()>::Method((intptr_t)2556, __t235, [__t235]() -> void { __t235->DI(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), ([&]() { auto __t236 = this; return ::System::Delegate<void()>::Method((intptr_t)2557, __t236, [__t236]() -> void { __t236->PUSH_AF(); }); }()), ([&]() { auto __t237 = this; return ::System::Delegate<void()>::Method((intptr_t)2558, __t237, [__t237]() -> void { __t237->OR_d8(); }); }()), ([&]() { auto __t238 = this; return ::System::Delegate<void()>::Method((intptr_t)2559, __t238, [__t238]() -> void { __t238->RST_30H(); }); }()), ([&]() { auto __t239 = this; return ::System::Delegate<void()>::Method((intptr_t)2560, __t239, [__t239]() -> void { __t239->LD_HL_SPr8(); }); }()), ([&]() { auto __t240 = this; return ::System::Delegate<void()>::Method((intptr_t)2561, __t240, [__t240]() -> void { __t240->LD_SP_HL(); }); }()), ([&]() { auto __t241 = this; return ::System::Delegate<void()>::Method((intptr_t)2562, __t241, [__t241]() -> void { __t241->LD_A_a16(); }); }()), ([&]() { auto __t242 = this; return ::System::Delegate<void()>::Method((intptr_t)2563, __t242, [__t242]() -> void { __t242->EI(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), ([&]() { auto __t243 = this; return ::System::Delegate<void()>::Method((intptr_t)2564, __t243, [__t243]() -> void { __t243->CP_d8(); }); }()), ([&]() { auto __t244 = this; return ::System::Delegate<void()>::Method((intptr_t)2565, __t244, [__t244]() -> void { __t244->RST_38H(); }); }())}));
    (this->op_cb = ::System::Array<::System::Delegate<void()>*>::Of({([&]() { auto __t245 = this; return ::System::Delegate<void()>::Method((intptr_t)2566, __t245, [__t245]() -> void { __t245->RLC_B(); }); }()), ([&]() { auto __t246 = this; return ::System::Delegate<void()>::Method((intptr_t)2567, __t246, [__t246]() -> void { __t246->RLC_C(); }); }()), ([&]() { auto __t247 = this; return ::System::Delegate<void()>::Method((intptr_t)2568, __t247, [__t247]() -> void { __t247->RLC_D(); }); }()), ([&]() { auto __t248 = this; return ::System::Delegate<void()>::Method((intptr_t)2569, __t248, [__t248]() -> void { __t248->RLC_E(); }); }()), ([&]() { auto __t249 = this; return ::System::Delegate<void()>::Method((intptr_t)2570, __t249, [__t249]() -> void { __t249->RLC_H(); }); }()), ([&]() { auto __t250 = this; return ::System::Delegate<void()>::Method((intptr_t)2571, __t250, [__t250]() -> void { __t250->RLC_L(); }); }()), ([&]() { auto __t251 = this; return ::System::Delegate<void()>::Method((intptr_t)2572, __t251, [__t251]() -> void { __t251->RLC_aHL(); }); }()), ([&]() { auto __t252 = this; return ::System::Delegate<void()>::Method((intptr_t)2573, __t252, [__t252]() -> void { __t252->RLC_A(); }); }()), ([&]() { auto __t253 = this; return ::System::Delegate<void()>::Method((intptr_t)2574, __t253, [__t253]() -> void { __t253->RRC_B(); }); }()), ([&]() { auto __t254 = this; return ::System::Delegate<void()>::Method((intptr_t)2575, __t254, [__t254]() -> void { __t254->RRC_C(); }); }()), ([&]() { auto __t255 = this; return ::System::Delegate<void()>::Method((intptr_t)2576, __t255, [__t255]() -> void { __t255->RRC_D(); }); }()), ([&]() { auto __t256 = this; return ::System::Delegate<void()>::Method((intptr_t)2577, __t256, [__t256]() -> void { __t256->RRC_E(); }); }()), ([&]() { auto __t257 = this; return ::System::Delegate<void()>::Method((intptr_t)2578, __t257, [__t257]() -> void { __t257->RRC_H(); }); }()), ([&]() { auto __t258 = this; return ::System::Delegate<void()>::Method((intptr_t)2579, __t258, [__t258]() -> void { __t258->RRC_L(); }); }()), ([&]() { auto __t259 = this; return ::System::Delegate<void()>::Method((intptr_t)2580, __t259, [__t259]() -> void { __t259->RRC_aHL(); }); }()), ([&]() { auto __t260 = this; return ::System::Delegate<void()>::Method((intptr_t)2581, __t260, [__t260]() -> void { __t260->RRC_A(); }); }()), ([&]() { auto __t261 = this; return ::System::Delegate<void()>::Method((intptr_t)2582, __t261, [__t261]() -> void { __t261->RL_B(); }); }()), ([&]() { auto __t262 = this; return ::System::Delegate<void()>::Method((intptr_t)2583, __t262, [__t262]() -> void { __t262->RL_C(); }); }()), ([&]() { auto __t263 = this; return ::System::Delegate<void()>::Method((intptr_t)2584, __t263, [__t263]() -> void { __t263->RL_D(); }); }()), ([&]() { auto __t264 = this; return ::System::Delegate<void()>::Method((intptr_t)2585, __t264, [__t264]() -> void { __t264->RL_E(); }); }()), ([&]() { auto __t265 = this; return ::System::Delegate<void()>::Method((intptr_t)2586, __t265, [__t265]() -> void { __t265->RL_H(); }); }()), ([&]() { auto __t266 = this; return ::System::Delegate<void()>::Method((intptr_t)2587, __t266, [__t266]() -> void { __t266->RL_L(); }); }()), ([&]() { auto __t267 = this; return ::System::Delegate<void()>::Method((intptr_t)2588, __t267, [__t267]() -> void { __t267->RL_aHL(); }); }()), ([&]() { auto __t268 = this; return ::System::Delegate<void()>::Method((intptr_t)2589, __t268, [__t268]() -> void { __t268->RL_A(); }); }()), ([&]() { auto __t269 = this; return ::System::Delegate<void()>::Method((intptr_t)2590, __t269, [__t269]() -> void { __t269->RR_B(); }); }()), ([&]() { auto __t270 = this; return ::System::Delegate<void()>::Method((intptr_t)2591, __t270, [__t270]() -> void { __t270->RR_C(); }); }()), ([&]() { auto __t271 = this; return ::System::Delegate<void()>::Method((intptr_t)2592, __t271, [__t271]() -> void { __t271->RR_D(); }); }()), ([&]() { auto __t272 = this; return ::System::Delegate<void()>::Method((intptr_t)2593, __t272, [__t272]() -> void { __t272->RR_E(); }); }()), ([&]() { auto __t273 = this; return ::System::Delegate<void()>::Method((intptr_t)2594, __t273, [__t273]() -> void { __t273->RR_H(); }); }()), ([&]() { auto __t274 = this; return ::System::Delegate<void()>::Method((intptr_t)2595, __t274, [__t274]() -> void { __t274->RR_L(); }); }()), ([&]() { auto __t275 = this; return ::System::Delegate<void()>::Method((intptr_t)2596, __t275, [__t275]() -> void { __t275->RR_aHL(); }); }()), ([&]() { auto __t276 = this; return ::System::Delegate<void()>::Method((intptr_t)2597, __t276, [__t276]() -> void { __t276->RR_A(); }); }()), ([&]() { auto __t277 = this; return ::System::Delegate<void()>::Method((intptr_t)2598, __t277, [__t277]() -> void { __t277->SLA_B(); }); }()), ([&]() { auto __t278 = this; return ::System::Delegate<void()>::Method((intptr_t)2599, __t278, [__t278]() -> void { __t278->SLA_C(); }); }()), ([&]() { auto __t279 = this; return ::System::Delegate<void()>::Method((intptr_t)2600, __t279, [__t279]() -> void { __t279->SLA_D(); }); }()), ([&]() { auto __t280 = this; return ::System::Delegate<void()>::Method((intptr_t)2601, __t280, [__t280]() -> void { __t280->SLA_E(); }); }()), ([&]() { auto __t281 = this; return ::System::Delegate<void()>::Method((intptr_t)2602, __t281, [__t281]() -> void { __t281->SLA_H(); }); }()), ([&]() { auto __t282 = this; return ::System::Delegate<void()>::Method((intptr_t)2603, __t282, [__t282]() -> void { __t282->SLA_L(); }); }()), ([&]() { auto __t283 = this; return ::System::Delegate<void()>::Method((intptr_t)2604, __t283, [__t283]() -> void { __t283->SLA_aHL(); }); }()), ([&]() { auto __t284 = this; return ::System::Delegate<void()>::Method((intptr_t)2605, __t284, [__t284]() -> void { __t284->SLA_A(); }); }()), ([&]() { auto __t285 = this; return ::System::Delegate<void()>::Method((intptr_t)2606, __t285, [__t285]() -> void { __t285->SRA_B(); }); }()), ([&]() { auto __t286 = this; return ::System::Delegate<void()>::Method((intptr_t)2607, __t286, [__t286]() -> void { __t286->SRA_C(); }); }()), ([&]() { auto __t287 = this; return ::System::Delegate<void()>::Method((intptr_t)2608, __t287, [__t287]() -> void { __t287->SRA_D(); }); }()), ([&]() { auto __t288 = this; return ::System::Delegate<void()>::Method((intptr_t)2609, __t288, [__t288]() -> void { __t288->SRA_E(); }); }()), ([&]() { auto __t289 = this; return ::System::Delegate<void()>::Method((intptr_t)2610, __t289, [__t289]() -> void { __t289->SRA_H(); }); }()), ([&]() { auto __t290 = this; return ::System::Delegate<void()>::Method((intptr_t)2611, __t290, [__t290]() -> void { __t290->SRA_L(); }); }()), ([&]() { auto __t291 = this; return ::System::Delegate<void()>::Method((intptr_t)2612, __t291, [__t291]() -> void { __t291->SRA_aHL(); }); }()), ([&]() { auto __t292 = this; return ::System::Delegate<void()>::Method((intptr_t)2613, __t292, [__t292]() -> void { __t292->SRA_A(); }); }()), ([&]() { auto __t293 = this; return ::System::Delegate<void()>::Method((intptr_t)2614, __t293, [__t293]() -> void { __t293->SWAP_B(); }); }()), ([&]() { auto __t294 = this; return ::System::Delegate<void()>::Method((intptr_t)2615, __t294, [__t294]() -> void { __t294->SWAP_C(); }); }()), ([&]() { auto __t295 = this; return ::System::Delegate<void()>::Method((intptr_t)2616, __t295, [__t295]() -> void { __t295->SWAP_D(); }); }()), ([&]() { auto __t296 = this; return ::System::Delegate<void()>::Method((intptr_t)2617, __t296, [__t296]() -> void { __t296->SWAP_E(); }); }()), ([&]() { auto __t297 = this; return ::System::Delegate<void()>::Method((intptr_t)2618, __t297, [__t297]() -> void { __t297->SWAP_H(); }); }()), ([&]() { auto __t298 = this; return ::System::Delegate<void()>::Method((intptr_t)2619, __t298, [__t298]() -> void { __t298->SWAP_L(); }); }()), ([&]() { auto __t299 = this; return ::System::Delegate<void()>::Method((intptr_t)2620, __t299, [__t299]() -> void { __t299->SWAP_aHL(); }); }()), ([&]() { auto __t300 = this; return ::System::Delegate<void()>::Method((intptr_t)2621, __t300, [__t300]() -> void { __t300->SWAP_A(); }); }()), ([&]() { auto __t301 = this; return ::System::Delegate<void()>::Method((intptr_t)2622, __t301, [__t301]() -> void { __t301->SRL_B(); }); }()), ([&]() { auto __t302 = this; return ::System::Delegate<void()>::Method((intptr_t)2623, __t302, [__t302]() -> void { __t302->SRL_C(); }); }()), ([&]() { auto __t303 = this; return ::System::Delegate<void()>::Method((intptr_t)2624, __t303, [__t303]() -> void { __t303->SRL_D(); }); }()), ([&]() { auto __t304 = this; return ::System::Delegate<void()>::Method((intptr_t)2625, __t304, [__t304]() -> void { __t304->SRL_E(); }); }()), ([&]() { auto __t305 = this; return ::System::Delegate<void()>::Method((intptr_t)2626, __t305, [__t305]() -> void { __t305->SRL_H(); }); }()), ([&]() { auto __t306 = this; return ::System::Delegate<void()>::Method((intptr_t)2627, __t306, [__t306]() -> void { __t306->SRL_L(); }); }()), ([&]() { auto __t307 = this; return ::System::Delegate<void()>::Method((intptr_t)2628, __t307, [__t307]() -> void { __t307->SRL_aHL(); }); }()), ([&]() { auto __t308 = this; return ::System::Delegate<void()>::Method((intptr_t)2629, __t308, [__t308]() -> void { __t308->SRL_A(); }); }()), ([&]() { auto __t309 = this; return ::System::Delegate<void()>::Method((intptr_t)2630, __t309, [__t309]() -> void { __t309->BIT_0_B(); }); }()), ([&]() { auto __t310 = this; return ::System::Delegate<void()>::Method((intptr_t)2631, __t310, [__t310]() -> void { __t310->BIT_0_C(); }); }()), ([&]() { auto __t311 = this; return ::System::Delegate<void()>::Method((intptr_t)2632, __t311, [__t311]() -> void { __t311->BIT_0_D(); }); }()), ([&]() { auto __t312 = this; return ::System::Delegate<void()>::Method((intptr_t)2633, __t312, [__t312]() -> void { __t312->BIT_0_E(); }); }()), ([&]() { auto __t313 = this; return ::System::Delegate<void()>::Method((intptr_t)2634, __t313, [__t313]() -> void { __t313->BIT_0_H(); }); }()), ([&]() { auto __t314 = this; return ::System::Delegate<void()>::Method((intptr_t)2635, __t314, [__t314]() -> void { __t314->BIT_0_L(); }); }()), ([&]() { auto __t315 = this; return ::System::Delegate<void()>::Method((intptr_t)2636, __t315, [__t315]() -> void { __t315->BIT_0_aHL(); }); }()), ([&]() { auto __t316 = this; return ::System::Delegate<void()>::Method((intptr_t)2637, __t316, [__t316]() -> void { __t316->BIT_0_A(); }); }()), ([&]() { auto __t317 = this; return ::System::Delegate<void()>::Method((intptr_t)2638, __t317, [__t317]() -> void { __t317->BIT_1_B(); }); }()), ([&]() { auto __t318 = this; return ::System::Delegate<void()>::Method((intptr_t)2639, __t318, [__t318]() -> void { __t318->BIT_1_C(); }); }()), ([&]() { auto __t319 = this; return ::System::Delegate<void()>::Method((intptr_t)2640, __t319, [__t319]() -> void { __t319->BIT_1_D(); }); }()), ([&]() { auto __t320 = this; return ::System::Delegate<void()>::Method((intptr_t)2641, __t320, [__t320]() -> void { __t320->BIT_1_E(); }); }()), ([&]() { auto __t321 = this; return ::System::Delegate<void()>::Method((intptr_t)2642, __t321, [__t321]() -> void { __t321->BIT_1_H(); }); }()), ([&]() { auto __t322 = this; return ::System::Delegate<void()>::Method((intptr_t)2643, __t322, [__t322]() -> void { __t322->BIT_1_L(); }); }()), ([&]() { auto __t323 = this; return ::System::Delegate<void()>::Method((intptr_t)2644, __t323, [__t323]() -> void { __t323->BIT_1_aHL(); }); }()), ([&]() { auto __t324 = this; return ::System::Delegate<void()>::Method((intptr_t)2645, __t324, [__t324]() -> void { __t324->BIT_1_A(); }); }()), ([&]() { auto __t325 = this; return ::System::Delegate<void()>::Method((intptr_t)2646, __t325, [__t325]() -> void { __t325->BIT_2_B(); }); }()), ([&]() { auto __t326 = this; return ::System::Delegate<void()>::Method((intptr_t)2647, __t326, [__t326]() -> void { __t326->BIT_2_C(); }); }()), ([&]() { auto __t327 = this; return ::System::Delegate<void()>::Method((intptr_t)2648, __t327, [__t327]() -> void { __t327->BIT_2_D(); }); }()), ([&]() { auto __t328 = this; return ::System::Delegate<void()>::Method((intptr_t)2649, __t328, [__t328]() -> void { __t328->BIT_2_E(); }); }()), ([&]() { auto __t329 = this; return ::System::Delegate<void()>::Method((intptr_t)2650, __t329, [__t329]() -> void { __t329->BIT_2_H(); }); }()), ([&]() { auto __t330 = this; return ::System::Delegate<void()>::Method((intptr_t)2651, __t330, [__t330]() -> void { __t330->BIT_2_L(); }); }()), ([&]() { auto __t331 = this; return ::System::Delegate<void()>::Method((intptr_t)2652, __t331, [__t331]() -> void { __t331->BIT_2_aHL(); }); }()), ([&]() { auto __t332 = this; return ::System::Delegate<void()>::Method((intptr_t)2653, __t332, [__t332]() -> void { __t332->BIT_2_A(); }); }()), ([&]() { auto __t333 = this; return ::System::Delegate<void()>::Method((intptr_t)2654, __t333, [__t333]() -> void { __t333->BIT_3_B(); }); }()), ([&]() { auto __t334 = this; return ::System::Delegate<void()>::Method((intptr_t)2655, __t334, [__t334]() -> void { __t334->BIT_3_C(); }); }()), ([&]() { auto __t335 = this; return ::System::Delegate<void()>::Method((intptr_t)2656, __t335, [__t335]() -> void { __t335->BIT_3_D(); }); }()), ([&]() { auto __t336 = this; return ::System::Delegate<void()>::Method((intptr_t)2657, __t336, [__t336]() -> void { __t336->BIT_3_E(); }); }()), ([&]() { auto __t337 = this; return ::System::Delegate<void()>::Method((intptr_t)2658, __t337, [__t337]() -> void { __t337->BIT_3_H(); }); }()), ([&]() { auto __t338 = this; return ::System::Delegate<void()>::Method((intptr_t)2659, __t338, [__t338]() -> void { __t338->BIT_3_L(); }); }()), ([&]() { auto __t339 = this; return ::System::Delegate<void()>::Method((intptr_t)2660, __t339, [__t339]() -> void { __t339->BIT_3_aHL(); }); }()), ([&]() { auto __t340 = this; return ::System::Delegate<void()>::Method((intptr_t)2661, __t340, [__t340]() -> void { __t340->BIT_3_A(); }); }()), ([&]() { auto __t341 = this; return ::System::Delegate<void()>::Method((intptr_t)2662, __t341, [__t341]() -> void { __t341->BIT_4_B(); }); }()), ([&]() { auto __t342 = this; return ::System::Delegate<void()>::Method((intptr_t)2663, __t342, [__t342]() -> void { __t342->BIT_4_C(); }); }()), ([&]() { auto __t343 = this; return ::System::Delegate<void()>::Method((intptr_t)2664, __t343, [__t343]() -> void { __t343->BIT_4_D(); }); }()), ([&]() { auto __t344 = this; return ::System::Delegate<void()>::Method((intptr_t)2665, __t344, [__t344]() -> void { __t344->BIT_4_E(); }); }()), ([&]() { auto __t345 = this; return ::System::Delegate<void()>::Method((intptr_t)2666, __t345, [__t345]() -> void { __t345->BIT_4_H(); }); }()), ([&]() { auto __t346 = this; return ::System::Delegate<void()>::Method((intptr_t)2667, __t346, [__t346]() -> void { __t346->BIT_4_L(); }); }()), ([&]() { auto __t347 = this; return ::System::Delegate<void()>::Method((intptr_t)2668, __t347, [__t347]() -> void { __t347->BIT_4_aHL(); }); }()), ([&]() { auto __t348 = this; return ::System::Delegate<void()>::Method((intptr_t)2669, __t348, [__t348]() -> void { __t348->BIT_4_A(); }); }()), ([&]() { auto __t349 = this; return ::System::Delegate<void()>::Method((intptr_t)2670, __t349, [__t349]() -> void { __t349->BIT_5_B(); }); }()), ([&]() { auto __t350 = this; return ::System::Delegate<void()>::Method((intptr_t)2671, __t350, [__t350]() -> void { __t350->BIT_5_C(); }); }()), ([&]() { auto __t351 = this; return ::System::Delegate<void()>::Method((intptr_t)2672, __t351, [__t351]() -> void { __t351->BIT_5_D(); }); }()), ([&]() { auto __t352 = this; return ::System::Delegate<void()>::Method((intptr_t)2673, __t352, [__t352]() -> void { __t352->BIT_5_E(); }); }()), ([&]() { auto __t353 = this; return ::System::Delegate<void()>::Method((intptr_t)2674, __t353, [__t353]() -> void { __t353->BIT_5_H(); }); }()), ([&]() { auto __t354 = this; return ::System::Delegate<void()>::Method((intptr_t)2675, __t354, [__t354]() -> void { __t354->BIT_5_L(); }); }()), ([&]() { auto __t355 = this; return ::System::Delegate<void()>::Method((intptr_t)2676, __t355, [__t355]() -> void { __t355->BIT_5_aHL(); }); }()), ([&]() { auto __t356 = this; return ::System::Delegate<void()>::Method((intptr_t)2677, __t356, [__t356]() -> void { __t356->BIT_5_A(); }); }()), ([&]() { auto __t357 = this; return ::System::Delegate<void()>::Method((intptr_t)2678, __t357, [__t357]() -> void { __t357->BIT_6_B(); }); }()), ([&]() { auto __t358 = this; return ::System::Delegate<void()>::Method((intptr_t)2679, __t358, [__t358]() -> void { __t358->BIT_6_C(); }); }()), ([&]() { auto __t359 = this; return ::System::Delegate<void()>::Method((intptr_t)2680, __t359, [__t359]() -> void { __t359->BIT_6_D(); }); }()), ([&]() { auto __t360 = this; return ::System::Delegate<void()>::Method((intptr_t)2681, __t360, [__t360]() -> void { __t360->BIT_6_E(); }); }()), ([&]() { auto __t361 = this; return ::System::Delegate<void()>::Method((intptr_t)2682, __t361, [__t361]() -> void { __t361->BIT_6_H(); }); }()), ([&]() { auto __t362 = this; return ::System::Delegate<void()>::Method((intptr_t)2683, __t362, [__t362]() -> void { __t362->BIT_6_L(); }); }()), ([&]() { auto __t363 = this; return ::System::Delegate<void()>::Method((intptr_t)2684, __t363, [__t363]() -> void { __t363->BIT_6_aHL(); }); }()), ([&]() { auto __t364 = this; return ::System::Delegate<void()>::Method((intptr_t)2685, __t364, [__t364]() -> void { __t364->BIT_6_A(); }); }()), ([&]() { auto __t365 = this; return ::System::Delegate<void()>::Method((intptr_t)2686, __t365, [__t365]() -> void { __t365->BIT_7_B(); }); }()), ([&]() { auto __t366 = this; return ::System::Delegate<void()>::Method((intptr_t)2687, __t366, [__t366]() -> void { __t366->BIT_7_C(); }); }()), ([&]() { auto __t367 = this; return ::System::Delegate<void()>::Method((intptr_t)2688, __t367, [__t367]() -> void { __t367->BIT_7_D(); }); }()), ([&]() { auto __t368 = this; return ::System::Delegate<void()>::Method((intptr_t)2689, __t368, [__t368]() -> void { __t368->BIT_7_E(); }); }()), ([&]() { auto __t369 = this; return ::System::Delegate<void()>::Method((intptr_t)2690, __t369, [__t369]() -> void { __t369->BIT_7_H(); }); }()), ([&]() { auto __t370 = this; return ::System::Delegate<void()>::Method((intptr_t)2691, __t370, [__t370]() -> void { __t370->BIT_7_L(); }); }()), ([&]() { auto __t371 = this; return ::System::Delegate<void()>::Method((intptr_t)2692, __t371, [__t371]() -> void { __t371->BIT_7_aHL(); }); }()), ([&]() { auto __t372 = this; return ::System::Delegate<void()>::Method((intptr_t)2693, __t372, [__t372]() -> void { __t372->BIT_7_A(); }); }()), ([&]() { auto __t373 = this; return ::System::Delegate<void()>::Method((intptr_t)2694, __t373, [__t373]() -> void { __t373->RES_0_B(); }); }()), ([&]() { auto __t374 = this; return ::System::Delegate<void()>::Method((intptr_t)2695, __t374, [__t374]() -> void { __t374->RES_0_C(); }); }()), ([&]() { auto __t375 = this; return ::System::Delegate<void()>::Method((intptr_t)2696, __t375, [__t375]() -> void { __t375->RES_0_D(); }); }()), ([&]() { auto __t376 = this; return ::System::Delegate<void()>::Method((intptr_t)2697, __t376, [__t376]() -> void { __t376->RES_0_E(); }); }()), ([&]() { auto __t377 = this; return ::System::Delegate<void()>::Method((intptr_t)2698, __t377, [__t377]() -> void { __t377->RES_0_H(); }); }()), ([&]() { auto __t378 = this; return ::System::Delegate<void()>::Method((intptr_t)2699, __t378, [__t378]() -> void { __t378->RES_0_L(); }); }()), ([&]() { auto __t379 = this; return ::System::Delegate<void()>::Method((intptr_t)2700, __t379, [__t379]() -> void { __t379->RES_0_aHL(); }); }()), ([&]() { auto __t380 = this; return ::System::Delegate<void()>::Method((intptr_t)2701, __t380, [__t380]() -> void { __t380->RES_0_A(); }); }()), ([&]() { auto __t381 = this; return ::System::Delegate<void()>::Method((intptr_t)2702, __t381, [__t381]() -> void { __t381->RES_1_B(); }); }()), ([&]() { auto __t382 = this; return ::System::Delegate<void()>::Method((intptr_t)2703, __t382, [__t382]() -> void { __t382->RES_1_C(); }); }()), ([&]() { auto __t383 = this; return ::System::Delegate<void()>::Method((intptr_t)2704, __t383, [__t383]() -> void { __t383->RES_1_D(); }); }()), ([&]() { auto __t384 = this; return ::System::Delegate<void()>::Method((intptr_t)2705, __t384, [__t384]() -> void { __t384->RES_1_E(); }); }()), ([&]() { auto __t385 = this; return ::System::Delegate<void()>::Method((intptr_t)2706, __t385, [__t385]() -> void { __t385->RES_1_H(); }); }()), ([&]() { auto __t386 = this; return ::System::Delegate<void()>::Method((intptr_t)2707, __t386, [__t386]() -> void { __t386->RES_1_L(); }); }()), ([&]() { auto __t387 = this; return ::System::Delegate<void()>::Method((intptr_t)2708, __t387, [__t387]() -> void { __t387->RES_1_aHL(); }); }()), ([&]() { auto __t388 = this; return ::System::Delegate<void()>::Method((intptr_t)2709, __t388, [__t388]() -> void { __t388->RES_1_A(); }); }()), ([&]() { auto __t389 = this; return ::System::Delegate<void()>::Method((intptr_t)2710, __t389, [__t389]() -> void { __t389->RES_2_B(); }); }()), ([&]() { auto __t390 = this; return ::System::Delegate<void()>::Method((intptr_t)2711, __t390, [__t390]() -> void { __t390->RES_2_C(); }); }()), ([&]() { auto __t391 = this; return ::System::Delegate<void()>::Method((intptr_t)2712, __t391, [__t391]() -> void { __t391->RES_2_D(); }); }()), ([&]() { auto __t392 = this; return ::System::Delegate<void()>::Method((intptr_t)2713, __t392, [__t392]() -> void { __t392->RES_2_E(); }); }()), ([&]() { auto __t393 = this; return ::System::Delegate<void()>::Method((intptr_t)2714, __t393, [__t393]() -> void { __t393->RES_2_H(); }); }()), ([&]() { auto __t394 = this; return ::System::Delegate<void()>::Method((intptr_t)2715, __t394, [__t394]() -> void { __t394->RES_2_L(); }); }()), ([&]() { auto __t395 = this; return ::System::Delegate<void()>::Method((intptr_t)2716, __t395, [__t395]() -> void { __t395->RES_2_aHL(); }); }()), ([&]() { auto __t396 = this; return ::System::Delegate<void()>::Method((intptr_t)2717, __t396, [__t396]() -> void { __t396->RES_2_A(); }); }()), ([&]() { auto __t397 = this; return ::System::Delegate<void()>::Method((intptr_t)2718, __t397, [__t397]() -> void { __t397->RES_3_B(); }); }()), ([&]() { auto __t398 = this; return ::System::Delegate<void()>::Method((intptr_t)2719, __t398, [__t398]() -> void { __t398->RES_3_C(); }); }()), ([&]() { auto __t399 = this; return ::System::Delegate<void()>::Method((intptr_t)2720, __t399, [__t399]() -> void { __t399->RES_3_D(); }); }()), ([&]() { auto __t400 = this; return ::System::Delegate<void()>::Method((intptr_t)2721, __t400, [__t400]() -> void { __t400->RES_3_E(); }); }()), ([&]() { auto __t401 = this; return ::System::Delegate<void()>::Method((intptr_t)2722, __t401, [__t401]() -> void { __t401->RES_3_H(); }); }()), ([&]() { auto __t402 = this; return ::System::Delegate<void()>::Method((intptr_t)2723, __t402, [__t402]() -> void { __t402->RES_3_L(); }); }()), ([&]() { auto __t403 = this; return ::System::Delegate<void()>::Method((intptr_t)2724, __t403, [__t403]() -> void { __t403->RES_3_aHL(); }); }()), ([&]() { auto __t404 = this; return ::System::Delegate<void()>::Method((intptr_t)2725, __t404, [__t404]() -> void { __t404->RES_3_A(); }); }()), ([&]() { auto __t405 = this; return ::System::Delegate<void()>::Method((intptr_t)2726, __t405, [__t405]() -> void { __t405->RES_4_B(); }); }()), ([&]() { auto __t406 = this; return ::System::Delegate<void()>::Method((intptr_t)2727, __t406, [__t406]() -> void { __t406->RES_4_C(); }); }()), ([&]() { auto __t407 = this; return ::System::Delegate<void()>::Method((intptr_t)2728, __t407, [__t407]() -> void { __t407->RES_4_D(); }); }()), ([&]() { auto __t408 = this; return ::System::Delegate<void()>::Method((intptr_t)2729, __t408, [__t408]() -> void { __t408->RES_4_E(); }); }()), ([&]() { auto __t409 = this; return ::System::Delegate<void()>::Method((intptr_t)2730, __t409, [__t409]() -> void { __t409->RES_4_H(); }); }()), ([&]() { auto __t410 = this; return ::System::Delegate<void()>::Method((intptr_t)2731, __t410, [__t410]() -> void { __t410->RES_4_L(); }); }()), ([&]() { auto __t411 = this; return ::System::Delegate<void()>::Method((intptr_t)2732, __t411, [__t411]() -> void { __t411->RES_4_aHL(); }); }()), ([&]() { auto __t412 = this; return ::System::Delegate<void()>::Method((intptr_t)2733, __t412, [__t412]() -> void { __t412->RES_4_A(); }); }()), ([&]() { auto __t413 = this; return ::System::Delegate<void()>::Method((intptr_t)2734, __t413, [__t413]() -> void { __t413->RES_5_B(); }); }()), ([&]() { auto __t414 = this; return ::System::Delegate<void()>::Method((intptr_t)2735, __t414, [__t414]() -> void { __t414->RES_5_C(); }); }()), ([&]() { auto __t415 = this; return ::System::Delegate<void()>::Method((intptr_t)2736, __t415, [__t415]() -> void { __t415->RES_5_D(); }); }()), ([&]() { auto __t416 = this; return ::System::Delegate<void()>::Method((intptr_t)2737, __t416, [__t416]() -> void { __t416->RES_5_E(); }); }()), ([&]() { auto __t417 = this; return ::System::Delegate<void()>::Method((intptr_t)2738, __t417, [__t417]() -> void { __t417->RES_5_H(); }); }()), ([&]() { auto __t418 = this; return ::System::Delegate<void()>::Method((intptr_t)2739, __t418, [__t418]() -> void { __t418->RES_5_L(); }); }()), ([&]() { auto __t419 = this; return ::System::Delegate<void()>::Method((intptr_t)2740, __t419, [__t419]() -> void { __t419->RES_5_aHL(); }); }()), ([&]() { auto __t420 = this; return ::System::Delegate<void()>::Method((intptr_t)2741, __t420, [__t420]() -> void { __t420->RES_5_A(); }); }()), ([&]() { auto __t421 = this; return ::System::Delegate<void()>::Method((intptr_t)2742, __t421, [__t421]() -> void { __t421->RES_6_B(); }); }()), ([&]() { auto __t422 = this; return ::System::Delegate<void()>::Method((intptr_t)2743, __t422, [__t422]() -> void { __t422->RES_6_C(); }); }()), ([&]() { auto __t423 = this; return ::System::Delegate<void()>::Method((intptr_t)2744, __t423, [__t423]() -> void { __t423->RES_6_D(); }); }()), ([&]() { auto __t424 = this; return ::System::Delegate<void()>::Method((intptr_t)2745, __t424, [__t424]() -> void { __t424->RES_6_E(); }); }()), ([&]() { auto __t425 = this; return ::System::Delegate<void()>::Method((intptr_t)2746, __t425, [__t425]() -> void { __t425->RES_6_H(); }); }()), ([&]() { auto __t426 = this; return ::System::Delegate<void()>::Method((intptr_t)2747, __t426, [__t426]() -> void { __t426->RES_6_L(); }); }()), ([&]() { auto __t427 = this; return ::System::Delegate<void()>::Method((intptr_t)2748, __t427, [__t427]() -> void { __t427->RES_6_aHL(); }); }()), ([&]() { auto __t428 = this; return ::System::Delegate<void()>::Method((intptr_t)2749, __t428, [__t428]() -> void { __t428->RES_6_A(); }); }()), ([&]() { auto __t429 = this; return ::System::Delegate<void()>::Method((intptr_t)2750, __t429, [__t429]() -> void { __t429->RES_7_B(); }); }()), ([&]() { auto __t430 = this; return ::System::Delegate<void()>::Method((intptr_t)2751, __t430, [__t430]() -> void { __t430->RES_7_C(); }); }()), ([&]() { auto __t431 = this; return ::System::Delegate<void()>::Method((intptr_t)2752, __t431, [__t431]() -> void { __t431->RES_7_D(); }); }()), ([&]() { auto __t432 = this; return ::System::Delegate<void()>::Method((intptr_t)2753, __t432, [__t432]() -> void { __t432->RES_7_E(); }); }()), ([&]() { auto __t433 = this; return ::System::Delegate<void()>::Method((intptr_t)2754, __t433, [__t433]() -> void { __t433->RES_7_H(); }); }()), ([&]() { auto __t434 = this; return ::System::Delegate<void()>::Method((intptr_t)2755, __t434, [__t434]() -> void { __t434->RES_7_L(); }); }()), ([&]() { auto __t435 = this; return ::System::Delegate<void()>::Method((intptr_t)2756, __t435, [__t435]() -> void { __t435->RES_7_aHL(); }); }()), ([&]() { auto __t436 = this; return ::System::Delegate<void()>::Method((intptr_t)2757, __t436, [__t436]() -> void { __t436->RES_7_A(); }); }()), ([&]() { auto __t437 = this; return ::System::Delegate<void()>::Method((intptr_t)2758, __t437, [__t437]() -> void { __t437->SET_0_B(); }); }()), ([&]() { auto __t438 = this; return ::System::Delegate<void()>::Method((intptr_t)2759, __t438, [__t438]() -> void { __t438->SET_0_C(); }); }()), ([&]() { auto __t439 = this; return ::System::Delegate<void()>::Method((intptr_t)2760, __t439, [__t439]() -> void { __t439->SET_0_D(); }); }()), ([&]() { auto __t440 = this; return ::System::Delegate<void()>::Method((intptr_t)2761, __t440, [__t440]() -> void { __t440->SET_0_E(); }); }()), ([&]() { auto __t441 = this; return ::System::Delegate<void()>::Method((intptr_t)2762, __t441, [__t441]() -> void { __t441->SET_0_H(); }); }()), ([&]() { auto __t442 = this; return ::System::Delegate<void()>::Method((intptr_t)2763, __t442, [__t442]() -> void { __t442->SET_0_L(); }); }()), ([&]() { auto __t443 = this; return ::System::Delegate<void()>::Method((intptr_t)2764, __t443, [__t443]() -> void { __t443->SET_0_aHL(); }); }()), ([&]() { auto __t444 = this; return ::System::Delegate<void()>::Method((intptr_t)2765, __t444, [__t444]() -> void { __t444->SET_0_A(); }); }()), ([&]() { auto __t445 = this; return ::System::Delegate<void()>::Method((intptr_t)2766, __t445, [__t445]() -> void { __t445->SET_1_B(); }); }()), ([&]() { auto __t446 = this; return ::System::Delegate<void()>::Method((intptr_t)2767, __t446, [__t446]() -> void { __t446->SET_1_C(); }); }()), ([&]() { auto __t447 = this; return ::System::Delegate<void()>::Method((intptr_t)2768, __t447, [__t447]() -> void { __t447->SET_1_D(); }); }()), ([&]() { auto __t448 = this; return ::System::Delegate<void()>::Method((intptr_t)2769, __t448, [__t448]() -> void { __t448->SET_1_E(); }); }()), ([&]() { auto __t449 = this; return ::System::Delegate<void()>::Method((intptr_t)2770, __t449, [__t449]() -> void { __t449->SET_1_H(); }); }()), ([&]() { auto __t450 = this; return ::System::Delegate<void()>::Method((intptr_t)2771, __t450, [__t450]() -> void { __t450->SET_1_L(); }); }()), ([&]() { auto __t451 = this; return ::System::Delegate<void()>::Method((intptr_t)2772, __t451, [__t451]() -> void { __t451->SET_1_aHL(); }); }()), ([&]() { auto __t452 = this; return ::System::Delegate<void()>::Method((intptr_t)2773, __t452, [__t452]() -> void { __t452->SET_1_A(); }); }()), ([&]() { auto __t453 = this; return ::System::Delegate<void()>::Method((intptr_t)2774, __t453, [__t453]() -> void { __t453->SET_2_B(); }); }()), ([&]() { auto __t454 = this; return ::System::Delegate<void()>::Method((intptr_t)2775, __t454, [__t454]() -> void { __t454->SET_2_C(); }); }()), ([&]() { auto __t455 = this; return ::System::Delegate<void()>::Method((intptr_t)2776, __t455, [__t455]() -> void { __t455->SET_2_D(); }); }()), ([&]() { auto __t456 = this; return ::System::Delegate<void()>::Method((intptr_t)2777, __t456, [__t456]() -> void { __t456->SET_2_E(); }); }()), ([&]() { auto __t457 = this; return ::System::Delegate<void()>::Method((intptr_t)2778, __t457, [__t457]() -> void { __t457->SET_2_H(); }); }()), ([&]() { auto __t458 = this; return ::System::Delegate<void()>::Method((intptr_t)2779, __t458, [__t458]() -> void { __t458->SET_2_L(); }); }()), ([&]() { auto __t459 = this; return ::System::Delegate<void()>::Method((intptr_t)2780, __t459, [__t459]() -> void { __t459->SET_2_aHL(); }); }()), ([&]() { auto __t460 = this; return ::System::Delegate<void()>::Method((intptr_t)2781, __t460, [__t460]() -> void { __t460->SET_2_A(); }); }()), ([&]() { auto __t461 = this; return ::System::Delegate<void()>::Method((intptr_t)2782, __t461, [__t461]() -> void { __t461->SET_3_B(); }); }()), ([&]() { auto __t462 = this; return ::System::Delegate<void()>::Method((intptr_t)2783, __t462, [__t462]() -> void { __t462->SET_3_C(); }); }()), ([&]() { auto __t463 = this; return ::System::Delegate<void()>::Method((intptr_t)2784, __t463, [__t463]() -> void { __t463->SET_3_D(); }); }()), ([&]() { auto __t464 = this; return ::System::Delegate<void()>::Method((intptr_t)2785, __t464, [__t464]() -> void { __t464->SET_3_E(); }); }()), ([&]() { auto __t465 = this; return ::System::Delegate<void()>::Method((intptr_t)2786, __t465, [__t465]() -> void { __t465->SET_3_H(); }); }()), ([&]() { auto __t466 = this; return ::System::Delegate<void()>::Method((intptr_t)2787, __t466, [__t466]() -> void { __t466->SET_3_L(); }); }()), ([&]() { auto __t467 = this; return ::System::Delegate<void()>::Method((intptr_t)2788, __t467, [__t467]() -> void { __t467->SET_3_aHL(); }); }()), ([&]() { auto __t468 = this; return ::System::Delegate<void()>::Method((intptr_t)2789, __t468, [__t468]() -> void { __t468->SET_3_A(); }); }()), ([&]() { auto __t469 = this; return ::System::Delegate<void()>::Method((intptr_t)2790, __t469, [__t469]() -> void { __t469->SET_4_B(); }); }()), ([&]() { auto __t470 = this; return ::System::Delegate<void()>::Method((intptr_t)2791, __t470, [__t470]() -> void { __t470->SET_4_C(); }); }()), ([&]() { auto __t471 = this; return ::System::Delegate<void()>::Method((intptr_t)2792, __t471, [__t471]() -> void { __t471->SET_4_D(); }); }()), ([&]() { auto __t472 = this; return ::System::Delegate<void()>::Method((intptr_t)2793, __t472, [__t472]() -> void { __t472->SET_4_E(); }); }()), ([&]() { auto __t473 = this; return ::System::Delegate<void()>::Method((intptr_t)2794, __t473, [__t473]() -> void { __t473->SET_4_H(); }); }()), ([&]() { auto __t474 = this; return ::System::Delegate<void()>::Method((intptr_t)2795, __t474, [__t474]() -> void { __t474->SET_4_L(); }); }()), ([&]() { auto __t475 = this; return ::System::Delegate<void()>::Method((intptr_t)2796, __t475, [__t475]() -> void { __t475->SET_4_aHL(); }); }()), ([&]() { auto __t476 = this; return ::System::Delegate<void()>::Method((intptr_t)2797, __t476, [__t476]() -> void { __t476->SET_4_A(); }); }()), ([&]() { auto __t477 = this; return ::System::Delegate<void()>::Method((intptr_t)2798, __t477, [__t477]() -> void { __t477->SET_5_B(); }); }()), ([&]() { auto __t478 = this; return ::System::Delegate<void()>::Method((intptr_t)2799, __t478, [__t478]() -> void { __t478->SET_5_C(); }); }()), ([&]() { auto __t479 = this; return ::System::Delegate<void()>::Method((intptr_t)2800, __t479, [__t479]() -> void { __t479->SET_5_D(); }); }()), ([&]() { auto __t480 = this; return ::System::Delegate<void()>::Method((intptr_t)2801, __t480, [__t480]() -> void { __t480->SET_5_E(); }); }()), ([&]() { auto __t481 = this; return ::System::Delegate<void()>::Method((intptr_t)2802, __t481, [__t481]() -> void { __t481->SET_5_H(); }); }()), ([&]() { auto __t482 = this; return ::System::Delegate<void()>::Method((intptr_t)2803, __t482, [__t482]() -> void { __t482->SET_5_L(); }); }()), ([&]() { auto __t483 = this; return ::System::Delegate<void()>::Method((intptr_t)2804, __t483, [__t483]() -> void { __t483->SET_5_aHL(); }); }()), ([&]() { auto __t484 = this; return ::System::Delegate<void()>::Method((intptr_t)2805, __t484, [__t484]() -> void { __t484->SET_5_A(); }); }()), ([&]() { auto __t485 = this; return ::System::Delegate<void()>::Method((intptr_t)2806, __t485, [__t485]() -> void { __t485->SET_6_B(); }); }()), ([&]() { auto __t486 = this; return ::System::Delegate<void()>::Method((intptr_t)2807, __t486, [__t486]() -> void { __t486->SET_6_C(); }); }()), ([&]() { auto __t487 = this; return ::System::Delegate<void()>::Method((intptr_t)2808, __t487, [__t487]() -> void { __t487->SET_6_D(); }); }()), ([&]() { auto __t488 = this; return ::System::Delegate<void()>::Method((intptr_t)2809, __t488, [__t488]() -> void { __t488->SET_6_E(); }); }()), ([&]() { auto __t489 = this; return ::System::Delegate<void()>::Method((intptr_t)2810, __t489, [__t489]() -> void { __t489->SET_6_H(); }); }()), ([&]() { auto __t490 = this; return ::System::Delegate<void()>::Method((intptr_t)2811, __t490, [__t490]() -> void { __t490->SET_6_L(); }); }()), ([&]() { auto __t491 = this; return ::System::Delegate<void()>::Method((intptr_t)2812, __t491, [__t491]() -> void { __t491->SET_6_aHL(); }); }()), ([&]() { auto __t492 = this; return ::System::Delegate<void()>::Method((intptr_t)2813, __t492, [__t492]() -> void { __t492->SET_6_A(); }); }()), ([&]() { auto __t493 = this; return ::System::Delegate<void()>::Method((intptr_t)2814, __t493, [__t493]() -> void { __t493->SET_7_B(); }); }()), ([&]() { auto __t494 = this; return ::System::Delegate<void()>::Method((intptr_t)2815, __t494, [__t494]() -> void { __t494->SET_7_C(); }); }()), ([&]() { auto __t495 = this; return ::System::Delegate<void()>::Method((intptr_t)2816, __t495, [__t495]() -> void { __t495->SET_7_D(); }); }()), ([&]() { auto __t496 = this; return ::System::Delegate<void()>::Method((intptr_t)2817, __t496, [__t496]() -> void { __t496->SET_7_E(); }); }()), ([&]() { auto __t497 = this; return ::System::Delegate<void()>::Method((intptr_t)2818, __t497, [__t497]() -> void { __t497->SET_7_H(); }); }()), ([&]() { auto __t498 = this; return ::System::Delegate<void()>::Method((intptr_t)2819, __t498, [__t498]() -> void { __t498->SET_7_L(); }); }()), ([&]() { auto __t499 = this; return ::System::Delegate<void()>::Method((intptr_t)2820, __t499, [__t499]() -> void { __t499->SET_7_aHL(); }); }()), ([&]() { auto __t500 = this; return ::System::Delegate<void()>::Method((intptr_t)2821, __t500, [__t500]() -> void { __t500->SET_7_A(); }); }())}));
    return this;
}

auto ::GBSPlayer::GameBoyCPU::Init() -> void {
    this->_memory->Init();
    this->_gbSound->Init();
    (this->cycleCount = 0);
    (this->lastCycleCount = 0);
    (this->soundCount = 0.0);
    (this->updateCycleCounter = 0.0f);
    (this->maxPlayCycles = 70221.06f);
    (this->CPUHalt = false);
    (this->_finishedInit = false);
    (this->_calledPlay = false);
    (this->IsRunning = false);
}

auto ::GBSPlayer::GameBoyCPU::Update() -> void {
    if ((!this->IsRunning))
    {
        return;
    }
    int32_t maxChunksPerUpdate = 3;
    int32_t chunks = 0;
    while ((((!this->_gbSound->WasStopped) && (this->_gbSound->get_BufferedCount() < 10)) && (chunks < 3)))
    {
        while ((this->cycleCount < 41943))
        {
            this->CPUCycle();
        }
        (this->cycleCount -= 41943);
        (chunks++);
    }
    if ((this->_calledPlay && (!this->_gbSound->IsPlaying())))
    {
        this->_gbSound->Play();
    }
}

auto ::GBSPlayer::GameBoyCPU::CPUCycle() -> void {
    (this->lastCycleCount = this->cycleCount);
    if ((!this->CPUHalt))
    {
        this->ExecuteInstruction();
    }
    else
    {
        (this->cycleCount += 4);
    }
    if (this->_finishedInit)
    {
        (this->updateCycleCounter += static_cast<float>((this->cycleCount - this->lastCycleCount)));
    }
    if ((this->_calledPlay && (!this->_gbSound->WasStopped)))
    {
        (this->soundCount += static_cast<double>((this->cycleCount - this->lastCycleCount)));
        while ((this->soundCount >= this->maxSoundCycles))
        {
            (this->soundCount -= this->maxSoundCycles);
            this->_gbSound->UpdateBuffer();
        }
    }
}

auto ::GBSPlayer::GameBoyCPU::ExecuteInstruction() -> void {
    if ((static_cast<int32_t>(this->reg_PC) == static_cast<int32_t>(this->IdleAddress)))
    {
        (this->_calledPlay = this->_finishedInit);
        (this->_finishedInit = true);
        if ((this->updateCycleCounter >= this->maxPlayCycles))
        {
            (this->updateCycleCounter -= this->maxPlayCycles);
            (this->reg_PC = this->_cartridge->PlayAddress);
            if ((static_cast<int32_t>(this->reg_SP) != static_cast<int32_t>(this->_cartridge->StackPointer)))
            {
            }
            this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->IdleAddress) >> 8)));
            this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->IdleAddress) & 255)));
        }
        else
        {
            int32_t instructionDiff = (41943 - this->cycleCount);
            float updateDiff = (this->maxPlayCycles - this->updateCycleCounter);
            float minDiff = ::System::Math::Min(static_cast<float>(instructionDiff), updateDiff);
            (this->cycleCount += (static_cast<int32_t>(minDiff) + 1));
        }
        return;
    }
    (this->currentInstruction = static_cast<int32_t>(this->reg_PC));
    (this->cycleCount += static_cast<int32_t>(::GBSPlayer::OpCycle::CycleArray->at(static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->reg_PC))))));
    (this->reg_PC += static_cast<int32_t>(::GBSPlayer::OpLength::LengthTable->at(static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->reg_PC))))));
    if ((this->ops->at(static_cast<int32_t>(this->_memory->get_Item(this->currentInstruction))) != static_cast<::System::Delegate<void()>*>(nullptr)))
    {
        this->ops->at(static_cast<int32_t>(this->_memory->get_Item(this->currentInstruction)))->Invoke();
    }
    else
    {
        if ((static_cast<int32_t>(this->_memory->get_Item(this->currentInstruction)) == 203))
        {
            (this->cycleCount += static_cast<int32_t>(::GBSPlayer::OpCycle::CycleCbArray->at(static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->reg_PC))))));
            this->op_cb->at(static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->reg_PC))))->Invoke();
            (this->reg_PC++);
        }
        else
        {
            (this->reg_PC++);
        }
    }
}

auto ::GBSPlayer::GameBoyCPU::SkipBootROM() -> void {
    this->set_reg_AF(((uint16_t)432));
    this->set_reg_BC(((uint16_t)19));
    this->set_reg_DE(((uint16_t)216));
    this->set_reg_HL(((uint16_t)333));
    (this->reg_PC = ((uint16_t)256));
    (this->reg_SP = ((uint16_t)65534));
    this->_memory->set_Item(65286, ((uint8_t)0));
    this->_memory->set_Item(65287, ((uint8_t)0));
    this->_memory->set_Item(65296, ((uint8_t)128));
    this->_memory->set_Item(65297, ((uint8_t)191));
    this->_memory->set_Item(65298, ((uint8_t)243));
    this->_memory->set_Item(65300, ((uint8_t)191));
    this->_memory->set_Item(65302, ((uint8_t)63));
    this->_memory->set_Item(65303, ((uint8_t)0));
    this->_memory->set_Item(65305, ((uint8_t)191));
    this->_memory->set_Item(65306, ((uint8_t)127));
    this->_memory->set_Item(65307, ((uint8_t)255));
    this->_memory->set_Item(65308, ((uint8_t)159));
    this->_memory->set_Item(65310, ((uint8_t)191));
    this->_memory->set_Item(65312, ((uint8_t)255));
    this->_memory->set_Item(65313, ((uint8_t)0));
    this->_memory->set_Item(65314, ((uint8_t)0));
    this->_memory->set_Item(65315, ((uint8_t)191));
    this->_memory->set_Item(65316, ((uint8_t)119));
    this->_memory->set_Item(65317, ((uint8_t)243));
    this->_memory->set_Item(65318, ((uint8_t)240));
    this->_memory->set_Item(65535, ((uint8_t)0));
}

auto ::GBSPlayer::GameBoyCPU::SetPlaybackSpeed(float multiplier) -> void {
    (this->maxPlayCycles = (70221.06f / multiplier));
}

auto ::GBSPlayer::GameBoyCPU::get_reg_AF() -> uint16_t {
    return static_cast<uint16_t>(((static_cast<int32_t>(this->reg_A) << 8) | static_cast<int32_t>(this->reg_F)));
}

void ::GBSPlayer::GameBoyCPU::set_reg_AF(uint16_t value) {
    (this->reg_A = static_cast<uint8_t>((static_cast<int32_t>(value) >> 8)));
    (this->reg_F = static_cast<uint8_t>((static_cast<int32_t>(value) & 240)));
}

auto ::GBSPlayer::GameBoyCPU::get_reg_BC() -> uint16_t {
    return static_cast<uint16_t>(((static_cast<int32_t>(this->reg_B) << 8) | static_cast<int32_t>(this->reg_C)));
}

void ::GBSPlayer::GameBoyCPU::set_reg_BC(uint16_t value) {
    (this->reg_B = static_cast<uint8_t>((static_cast<int32_t>(value) >> 8)));
    (this->reg_C = static_cast<uint8_t>((static_cast<int32_t>(value) & 255)));
}

auto ::GBSPlayer::GameBoyCPU::get_reg_DE() -> uint16_t {
    return static_cast<uint16_t>(((static_cast<int32_t>(this->reg_D) << 8) | static_cast<int32_t>(this->reg_E)));
}

void ::GBSPlayer::GameBoyCPU::set_reg_DE(uint16_t value) {
    (this->reg_D = static_cast<uint8_t>((static_cast<int32_t>(value) >> 8)));
    (this->reg_E = static_cast<uint8_t>((static_cast<int32_t>(value) & 255)));
}

auto ::GBSPlayer::GameBoyCPU::get_reg_HL() -> uint16_t {
    return static_cast<uint16_t>(((static_cast<int32_t>(this->reg_H) << 8) | static_cast<int32_t>(this->reg_L)));
}

void ::GBSPlayer::GameBoyCPU::set_reg_HL(uint16_t value) {
    (this->reg_H = static_cast<uint8_t>((static_cast<int32_t>(value) >> 8)));
    (this->reg_L = static_cast<uint8_t>((static_cast<int32_t>(value) & 255)));
}

auto ::GBSPlayer::GameBoyCPU::get_flag_Z() -> bool {
    return ((static_cast<int32_t>(this->reg_F) & 128) == 128);
}

void ::GBSPlayer::GameBoyCPU::set_flag_Z(bool value) {
    (this->reg_F = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_F) & 112) | (value ? 128 : 0))));
}

auto ::GBSPlayer::GameBoyCPU::get_flag_N() -> bool {
    return ((static_cast<int32_t>(this->reg_F) & 64) == 64);
}

void ::GBSPlayer::GameBoyCPU::set_flag_N(bool value) {
    (this->reg_F = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_F) & 176) | (value ? 64 : 0))));
}

auto ::GBSPlayer::GameBoyCPU::get_flag_H() -> bool {
    return ((static_cast<int32_t>(this->reg_F) & 32) == 32);
}

void ::GBSPlayer::GameBoyCPU::set_flag_H(bool value) {
    (this->reg_F = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_F) & 208) | (value ? 32 : 0))));
}

auto ::GBSPlayer::GameBoyCPU::get_flag_C() -> bool {
    return ((static_cast<int32_t>(this->reg_F) & 16) == 16);
}

void ::GBSPlayer::GameBoyCPU::set_flag_C(bool value) {
    (this->reg_F = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_F) & 224) | (value ? 16 : 0))));
}

auto ::GBSPlayer::GameBoyCPU::get_flag_CBit() -> uint8_t {
    return static_cast<uint8_t>((this->get_flag_C() ? 1 : 0));
}

auto ::GBSPlayer::GameBoyCPU::get_data8() -> uint8_t {
    return this->_memory->get_Item((static_cast<int32_t>(this->reg_PC) - 1));
}

auto ::GBSPlayer::GameBoyCPU::get_data16() -> uint16_t {
    return static_cast<uint16_t>(((static_cast<int32_t>(this->_memory->get_Item((static_cast<int32_t>(this->reg_PC) - 1))) << 8) | static_cast<int32_t>(this->_memory->get_Item((static_cast<int32_t>(this->reg_PC) - 2)))));
}

// ---- EnemyFlameFountainFireballRepelled.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireballRepelled::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 velocity, ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain_LightSettings light) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireballRepelled* {
    this->_liveTime = 650.0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, 0, 16, 16));
    (this->CanReset = false);
    (this->_light = light);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1147), false);
    animator->Play_s((((velocity).X < 0.0f) ? __S(1001) : __S(1002)));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 8.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, 3, 10, 10, 8); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->VelocityTarget = velocity); return __t1; }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)690, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)691, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->DrawLight(__a0); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireballRepelled::Update() -> void {
    if ((this->_light).Shader)
    {
        (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    }
    (this->_liveTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_liveTime <= 75.0))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(this->_liveTime) / 75.0f)));
    }
    if ((this->_liveTime < 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireballRepelled::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_light).Enabled)
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - ((this->_light).Size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - ((this->_light).Size / 2)), (this->_light).Size, (this->_light).Size), ((::Microsoft::Xna::Framework::Color((this->_light).Red, (this->_light).Green, (this->_light).Blue) * (this->_light).Brightness) * (static_cast<float>((this->_sprite->Color).get_A()) / 255.0f)));
    }
}

// ---- EnemyGreenZol.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol* {
    this->_pushable = false;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GreenZol;
    this->_dropIndex = 2;
    this->_owner = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1180));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::__ctor_Map_i_i_i_b_GameObject(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t posZ, bool fallMode, ::ProjectZ::InGame::GameObjects::Base::GameObject* owner) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol* {
    this->_pushable = false;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GreenZol;
    this->_dropIndex = 2;
    this->_owner = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 13)), static_cast<float>(posZ)));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 13)), static_cast<float>(posZ)));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -24, 16, 24));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)776, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_fallMode = fallMode);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1181), false));
    this->_animator->Play_s(__S(1131));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-6.0f, -16.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->AbsorbPercentage = 1.0f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(2176)); (__t2->Gravity = -0.15f); (__t2->Bounciness = 0.0f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(450, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1182), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1182), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateNotSpawned = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)777, __t3, [__t3]() -> void { __t3->UpdateNotSpawned(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)778, __t4, [__t4]() -> void { __t4->UpdateSpawning(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFalling = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)779, __t5, [__t5]() -> void { __t5->UpdateFalling(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)780, __t6, [__t6]() -> void { __t6->UpdateJumping(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)781, __t7, [__t7]() -> void { __t7->UpdateWaiting(); }); }()));
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)782, __t8, [__t8]() -> void { __t8->WaitingTrigger(); }); }()), 750, 1250)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShaking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateShaking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, ([&]() { auto __t9 = this; return ::System::Delegate<void(double)>::Method((intptr_t)783, __t9, [__t9](double __a0) -> void { __t9->ShakingTick(__a0); }); }()), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)784, __t10, [__t10]() -> void { __t10->ShakingEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)785, __t11, [__t11]() -> void { __t11->UpdateDespawning(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawnDelay = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSpawnDelay->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(450, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)786, __t12, [__t12]() -> void { __t12->EndSpawnDelay(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(1182), stateNotSpawned);
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(1183), stateFalling);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(711), stateShaking);
    this->_aiComponent->States->Add(__S(1027), stateDespawning);
    this->_aiComponent->States->Add(__S(726), stateSpawnDelay);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t13->OnBurn = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)787, __t14, [__t14]() -> void { __t14->OnBurn(); }); }())); return __t13; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 250);
    ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body); (__t15->FallTime = 50); return __t15; }());
    this->_aiComponent->ChangeState(__S(755), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -6.0f, 0.0f, 6.0f, 4.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -11.0f, 0.0f, 12.0f, 11.0f, 8.0f, true);
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t18->OnDamagedPlayer = ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)788, __t19, [__t19]() -> void { __t19->OnDamagedPlayer(); }); }())); return __t18; }()))); this->AddComponent(__t16, __t17); }());
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t22 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)789, __t22, [__t22](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t22->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t23->BoomerangMultiplier = true); return __t23; }()))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t26 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)790, __t26, [__t26](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t26->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t24, __t25); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t27 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t28 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite))); this->AddComponent(__t27, __t28); }());
    if (this->_fallMode)
    {
        this->InitFalling();
    }
    else
    {
        (this->_body->IsActive = false);
        (this->_damageState->IsActive = false);
        (this->_damageField->IsActive = false);
        (this->_sprite->IsVisible = ([&]() { auto __v = false; this->set_IsVisible(__v); return __v; }()));
    }
    (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
    (this->_spriteShadow->ForceDrawCheck = ::System::Delegate<bool()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> bool
        {
            return (this->_isSpawning && (this->_animator->get_CurrentFrameIndex() > 1));
        }));
    (this->_drawShadow->HeightOverride = ::System::Delegate<float()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> float
        {
            return ((this->_isSpawning && (this->_animator->get_CurrentFrameIndex() > 1)) ? 5.0f : 0.0f);
        }));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::OnDamagedPlayer() -> void {
    { auto __t1 = this->OnHitPlayer; if (__t1 != nullptr) { __t1->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::Reset() -> void {
    this->_animator->Continue();
    (this->_pushable = false);
    (this->_body->IsActive = false);
    ((this->_body->Velocity).Z = 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageState->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = true);
    (this->_sprite->IsVisible = false);
    this->_aiComponent->ChangeState(__S(755), false);
    this->_aiComponent->ChangeState(__S(755), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::SpawnDelay() -> void {
    (this->_body->IgnoresZ = true);
    this->_animator->Play_s(__S(96));
    (this->_sprite->IsVisible = ([&]() { auto __v = true; this->set_IsVisible(__v); return __v; }()));
    this->_aiComponent->ChangeState(__S(726), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::EndSpawnDelay() -> void {
    (this->_damageState->IsActive = true);
    (this->_damageField->IsActive = true);
    (this->_body->IsActive = true);
    (this->_body->IgnoresZ = false);
    (this->_body->IsGrounded = false);
    (this->_jumpsLeft = ::ProjectZ::Game1::RandomNumber->Next(3, 5));
    this->ToJump();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::InitFalling() -> void {
    (this->_body->IsGrounded = false);
    this->_animator->Play_s(__S(1087));
    this->_aiComponent->ChangeState(__S(940), false);
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::UpdateNotSpawned() -> void {
    ::Microsoft::Xna::Framework::Vector2 distVec = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((distVec).Length() < 32.0f))
    {
        this->ToSpawning();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::ToSpawning() -> void {
    (this->_jumpsLeft = ::ProjectZ::Game1::RandomNumber->Next(3, 5));
    this->_animator->Play_s(__S(752));
    (this->_sprite->IsVisible = ([&]() { auto __v = true; this->set_IsVisible(__v); return __v; }()));
    (this->_isSpawning = true);
    this->_aiComponent->ChangeState(__S(723), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::UpdateSpawning() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->ToFalling();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::ToFalling() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
    (this->_pushable = true);
    (this->_body->IsActive = true);
    (this->_damageState->IsActive = true);
    (this->_isSpawning = false);
    (this->EntityPosition->Z = 5.0f);
    this->_animator->Play_s(__S(96));
    this->_aiComponent->ChangeState(__S(1183), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::UpdateFalling() -> void {
    if (this->_body->IsGrounded)
    {
        this->_aiComponent->ChangeState(__S(711), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::UpdateWaiting() -> void {
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::WaitingTrigger() -> void {
    if (((this->_jumpsLeft <= 0) && (!this->_fallMode)))
    {
        this->ToDespawn();
    }
    else
    {
        this->ToJump();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::ToJump() -> void {
    (this->_jumpsLeft--);
    this->_aiComponent->ChangeState(__S(940), false);
    this->_animator->Play_s(__S(1087));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
    ::Microsoft::Xna::Framework::Vector2 vecDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((vecDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (vecDirection).Normalize();
    }
    (vecDirection *= 0.75f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2((vecDirection).X, (vecDirection).Y));
    ((this->_body->Velocity).Z = 1.5f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::UpdateJumping() -> void {
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::System::MathF::Min(((100.0f - this->EntityPosition->Z) / 10.0f), 1.0f)));
    if (this->_body->IsGrounded)
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiComponent->ChangeState(__S(708), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::ShakingTick(double time_) -> void {
    float shakeState = static_cast<float>(::System::Math::Sin((time_ / 25.0)));
    ((this->_animationComponent->SpriteOffset).X = (-6.0f + shakeState));
    this->_animationComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::ShakingEnd() -> void {
    (this->_damageState->MoveBody = false);
    this->_damageState->set_CooldownTime(0);
    (this->_damageField->IsActive = true);
    ((this->_animationComponent->SpriteOffset).X = -6.0f);
    this->_animationComponent->UpdateSprite();
    this->_aiComponent->ChangeState(__S(708), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::ToDespawn() -> void {
    this->_aiComponent->ChangeState(__S(1027), false);
    this->_animator->Play_s(__S(758));
    (this->_pushable = false);
    (this->_body->IsActive = false);
    (this->_damageState->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_damageState->MoveBody = true);
    this->_damageState->set_CooldownTime(396);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::UpdateDespawning() -> void {
    if (this->_animator->IsPlaying)
    {
        return;
    }
    (this->_sprite->IsVisible = ([&]() { auto __v = false; this->set_IsVisible(__v); return __v; }()));
    this->_aiComponent->ChangeState(__S(759), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (((!this->_pushable) || (type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact)))
    {
        return false;
    }
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((static_cast<::System::Object*>(this->_owner) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_damageState->SpawnPowerups = false);
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) == static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        this->_damageState->set_CooldownTime(396);
        (this->_damageState->MoveBody = true);
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyPodobooSplash.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooSplash::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 velocity) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooSplash* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-5, -5, 10, 10));
    (this->CanReset = false);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1259), false);
    animator->Play_s(__S(953));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -5, 10, 10, 8); (__t1->Gravity2D = 0.065f); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->Velocity = ::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f)); (__t1->SplashEffect = false); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateFlying->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, ([&]() { auto __t2 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1064, __t2, [__t2](double __a0) -> void { __t2->DespawnTick(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            return;
        }), true)));
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->ChangeState(__S(885), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooSplash::DespawnTick(double time_) -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 133.3333282470703) >= 66.66666412353516) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    if ((time_ < 75.0))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>((time_ / 75.0))));
    }
}

// ---- EnemyRope.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Rope;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1276));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Rope;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1129, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1277), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1130, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->AbsorbPercentage = 0.85f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(2178)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1131, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(232), false);
            return;
        }), 250, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1132, __t6, [__t6]() -> void { __t6->UpdateWalk(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1133, __t8, [__t8]() -> void { __t8->InitWalk(); }); }())); return __t7; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 750, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRun = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1134, __t10, [__t10]() -> void { __t10->InitRun(); }); }())); return __t9; }());
    stateRun->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 650, 750)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(196), stateRun);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1135, __t11, [__t11]() -> void { __t11->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t12->OnBurn = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1136, __t13, [__t13]() -> void { __t13->OnBurn(); }); }())); return __t12; }()));
    this->_aiComponent->ChangeState(__S(232), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -15.0f, 0.0f, 16.0f, 15.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 8.0f, false);
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t18 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1137, __t18, [__t18](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t18->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t19->BoomerangMultiplier = true); return __t19; }()))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t22 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1138, __t22, [__t22](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t22->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite); (__t25->Height = ::System::Nullable<float>((float)(1.0f))); (__t25->Rotation = ::System::Nullable<float>((float)(0.1f))); return __t25; }())); this->AddComponent(__t23, __t24); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(232), false);
    this->_aiComponent->ChangeState(__S(232), false);
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::InitIdle() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    this->_animator->Pause();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::InitWalk() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 0.5f));
    this->SetAnimation(this->_direction);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::SetAnimation(int32_t moveDirection) -> void {
    (this->_animator->SpeedMultiplier = 1.0f);
    if ((moveDirection == 0))
    {
        (this->_animationDirection = -1);
    }
    else
    {
        if ((moveDirection == 2))
        {
            (this->_animationDirection = 1);
        }
    }
    this->_animator->Play_s(::System::String::Concat(__S(1026), ::System::ToStr(this->_animationDirection)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::UpdateWalk() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((((playerDirection).Length() < 64.0f) && ((::System::Math::Abs((playerDirection).X) < 4.0f) || (::System::Math::Abs((playerDirection).Y) < 4.0f))))
    {
        if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (playerDirection).Normalize();
        }
        (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDirection, 3.926991f));
        (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 1.0f));
        this->_aiComponent->ChangeState(__S(196), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::InitRun() -> void {
    this->SetAnimation(this->_direction);
    (this->_animator->SpeedMultiplier = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(232)))
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Continue();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRope::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyWizzrobeProjectile.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, int32_t direction, float speed) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-6, -6, 12, 12));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1311, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_direction = direction);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1328), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->Center = ::Microsoft::Xna::Framework::Vector2(6.0f, 6.0f));
    (this->_sprite->Rotation = (1.5707964f * static_cast<float>(this->_direction)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -2, -2, 4, 4, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t2->IgnoresZ = true); (__t2->IgnoreHoles = true); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1312, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); return __t2; }()));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * speed));
    (this->_damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 4.0f, false));
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t6->OnDamage = ([&]() { auto __t7 = this; return ::System::Delegate<bool()>::Method((intptr_t)1313, __t7, [__t7]() -> bool { return __t7->OnDamage(); }); }())); (__t6->Direction = direction); return __t6; }()))); this->AddComponent(__t4, __t5); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t8 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1314, __t8, [__t8](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t8->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1315, __t9, [__t9]() -> void { __t9->Update(); }); }()))));
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop))); this->AddComponent(__t10, __t11); }());
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile::Reset() -> void {
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile::Update() -> void {
    float blinkTime = 66.667f;
    (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, static_cast<double>((blinkTime * 2.0f))) < static_cast<double>(blinkTime)) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    if (this->_reflected)
    {
        ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink), this->EntityPosition->get_Position(), this->_damageCollider->Box, ::ProjectZ::InGame::Things::HitType::Bomb, 4, false, false);
        if (((collision & ::ProjectZ::InGame::Things::Values_HitCollision::Enemy) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile::OnDamage() -> bool {
    bool damaged = this->_damageField->DamagePlayer();
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->Reflected(this->_direction, ::System::Array<bool>::Of({(!damaged), (!this->_reflected)})))
    {
        this->Reflect();
    }
    else
    {
        this->Despawn();
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((-(this->_body->VelocityTarget).X) * 0.25f), ((-(this->_body->VelocityTarget).Y) * 0.25f), 1.5f));
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    return damaged;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile::Reflect() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1023), true, 1.0f, 0.0f, false, 0.0f);
    int32_t newDirection = (this->_direction + 2);
    (this->_drawComponent->Sprite->Rotation = (1.5707964f * static_cast<float>(newDirection)));
    (this->_reflected = true);
    (this->_damageField->IsActive = false);
    ::Microsoft::Xna::Framework::Vector2 newVelocity = ((-this->_body->VelocityTarget) * 1.75f);
    (this->_body->VelocityTarget = newVelocity);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->Reflected(this->_direction, static_cast<::System::Array<bool>*>(nullptr)))
    {
        return false;
    }
    this->Despawn();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    this->Despawn();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile::Despawn() -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 0, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- MBossDodongoSnake.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_movementSpeed = 0.375f;
    this->_drawBody = true;
    this->_wallCollision = true;
    this->_stopDraggin = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::DodongoSnake;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2399));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::__ctor_Map_i_i_s_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey, int32_t color, bool resetKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_movementSpeed = 0.375f;
    this->_drawBody = true;
    this->_wallCollision = true;
    this->_stopDraggin = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::DodongoSnake;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-22, -30, 44, 44));
    (this->CanReset = false);
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    }
    (this->_bodyPosition = this->EntityPosition->get_Position());
    (this->_lastHeadPosition = this->EntityPosition->get_Position());
    (this->_saveKey = saveKey);
    (this->_color = color);
    ::System::String* strColor = ((this->_color == 0) ? __S(1102) : __S(939));
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        if (resetKey)
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(7));
        }
        else
        {
            (this->IsDead = true);
            return this;
        }
    }
    (this->_spriteHead = ::ProjectZ::InGame::Graphics::Resources::GetSprite(::System::String::Concat(__S(2400), strColor)));
    (this->_spriteBody0 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(::System::String::Concat(__S(2401), strColor)));
    (this->_spriteBody1 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2402)));
    (this->_spriteBody2 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(::System::String::Concat(__S(2403), strColor)));
    (this->_eatBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -1.0f, -8.0f, 2.0f, 4.0f, 8.0f));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(::System::String::Concat(__S(2400), strColor), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -13, 14, 12, 8); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1773, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->Drag = 0.65f); (__t1->DragAir = 0.95f); (__t1->Gravity = -0.15f); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1774, __t3, [__t3]() -> void { __t3->UpdateMoving(); }); }()));
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_directionTrigger = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1775, __t4, [__t4]() -> void { __t4->ChangeDirection(); }); }()), 1000, 1500))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateExplosion = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1776, __t5, [__t5]() -> void { __t5->UpdateExplosion(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(2404), stateExplosion);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, 8, 0, false, true, 396); (__t6->OnDeath = ([&]() { auto __t7 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)1777, __t7, [__t7](bool __a0) -> void { __t7->OnDeath_b(__a0); }); }())); return __t6; }()));
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 8.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t8 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1778, __t8, [__t8](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t8->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t9 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1779, __t9, [__t9](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t9->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t10 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1780, __t10, [__t10](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t10->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t13->ShadowWidth = 16); (__t13->ShadowHeight = 6); return __t13; }())); this->AddComponent(__t11, __t12); }());
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->ChangeDirection();
    this->_aiComponent->ChangeState(__S(709), false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::GetDodongoSnakeCount() -> int32_t {
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* dodongoSnakes = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->Map->Objects->GetComponentList(dodongoSnakes, (static_cast<int32_t>((this->EntityPosition->get_Position()).X) - 80), (static_cast<int32_t>((this->EntityPosition->get_Position()).Y) - 64), 160, 128, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    {
        int32_t i = (dodongoSnakes->get_Count() - 1);
        for (; (i >= 0); (i--))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* __t1{};
            if ((!((dynamic_cast<::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake*>((__t1 = dodongoSnakes->get_Item(i))) != nullptr))))
            {
                dodongoSnakes->RemoveAt(i);
            }
        }
    }
    return dodongoSnakes->get_Count();
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::ResetSnake() -> void {
    (this->_bodyPosition = this->ResetPosition->get_Position());
    (this->_lastHeadPosition = this->ResetPosition->get_Position());
    (this->_bodyDistance = 0.0f);
    (this->_turningPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_stopDraggin = true);
    this->EntityPosition->Set_CPosition(this->ResetPosition);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::UpdateMoving() -> void {
    if (this->_isDying)
    {
        return;
    }
    this->UpdateEatBox();
    (this->_bossCount = this->GetDodongoSnakeCount());
    if (((!this->_initialized) && this->get__playerInField()))
    {
        if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
        {
            this->ResetSnake();
        }
        if ((::ProjectZ::Game1::AudioManager->GetCurrentMusic() != 79))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
        }
        (this->_initialized = true);
    }
    else
    {
        if ((this->_initialized && (!this->get__playerInField())))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
            (this->_initialized = false);
            (this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::DodongoSnake);
            this->ChangeDirection();
            if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
            {
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* anim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), ::ProjectZ::InGame::Things::Values::LayerTop, __S(195), __S(196), true);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(anim));
                (anim->Animator->SpeedMultiplier = 1.75f);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
                (this->_resetTimer = 200.0f);
                (this->_sprite->IsVisible = false);
                (this->_drawBody = false);
            }
            return;
        }
    }
    if ((this->_resetTimer > 0.0f))
    {
        (this->_resetTimer -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_resetTimer <= 0.0f))
        {
            (this->_resetTimer = 0.0f);
            (this->_sprite->IsVisible = true);
            this->ResetSnake();
            (this->_drawBody = true);
        }
    }
    this->EatBombs();
    float offset = 0.5f;
    int32_t speed = 55;
    ((this->_sprite->DrawOffset).X = (-8.0f + (((this->_direction == 0) || (this->_direction == 2)) ? (::System::MathF::Sin(static_cast<float>((::ProjectZ::Game1::TotalGameTime / static_cast<double>(speed)))) * offset) : 0.0f)));
    ((this->_sprite->DrawOffset).Y = (-16.0f + (((this->_direction == 1) || (this->_direction == 3)) ? (::System::MathF::Sin(static_cast<float>((::ProjectZ::Game1::TotalGameTime / static_cast<double>(speed)))) * offset) : 0.0f)));
    ((this->_bodyOffset).X = (((this->_direction == 0) || (this->_direction == 2)) ? (::System::MathF::Sin((static_cast<float>((::ProjectZ::Game1::TotalGameTime / static_cast<double>(speed))) + 2.8274333f)) * offset) : 0.0f));
    ((this->_bodyOffset).Y = (((this->_direction == 1) || (this->_direction == 3)) ? (::System::MathF::Sin((static_cast<float>((::ProjectZ::Game1::TotalGameTime / static_cast<double>(speed))) + 2.8274333f)) * offset) : 0.0f));
    float distance = ((this->_lastHeadPosition - this->EntityPosition->get_Position())).Length();
    (this->_bodyDistance += distance);
    if ((distance < 0.001f))
    {
        ((this->_sprite->DrawOffset).X = -8.0f);
        ((this->_sprite->DrawOffset).Y = -16.0f);
    }
    if ((this->_bodyDistance > 12.0f))
    {
        (this->_bodyDistance = 12.0f);
        (this->_stopDraggin = false);
    }
    if (((!this->_stopDraggin) || this->_wallCollision))
    {
        (this->_bodyDistance -= (this->_movementSpeed * ::ProjectZ::Game1::TimeMultiplier));
        if ((this->_bodyDistance < 0.0f))
        {
            (this->_bodyDistance = 0.0f);
        }
    }
    if ((this->_turningPosition != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        ::Microsoft::Xna::Framework::Vector2 directionTurningPoint = (this->_turningPosition - this->EntityPosition->get_Position());
        float turningPointDistance = (directionTurningPoint).Length();
        if ((turningPointDistance > this->_bodyDistance))
        {
            (directionTurningPoint).Normalize();
            (this->_bodyPosition = (this->EntityPosition->get_Position() + (directionTurningPoint * this->_bodyDistance)));
            (this->_turningPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
        else
        {
            ::Microsoft::Xna::Framework::Vector2 direction = (this->_bodyPosition - this->_turningPosition);
            if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (direction).Normalize();
                (this->_bodyPosition = (this->_turningPosition + (direction * (this->_bodyDistance - turningPointDistance))));
            }
        }
    }
    else
    {
        ::Microsoft::Xna::Framework::Vector2 direction = (this->_bodyPosition - this->EntityPosition->get_Position());
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
            (this->_bodyPosition = (this->EntityPosition->get_Position() + (direction * this->_bodyDistance)));
        }
    }
    (this->_lastHeadPosition = this->EntityPosition->get_Position());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    (this->_wallCollision = true);
    (this->_directionTrigger->CurrentTime = ::System::Math::Min(this->_directionTrigger->CurrentTime, 250.0));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_movementSpeed));
    (this->_turningPosition = this->EntityPosition->get_Position());
    if (this->_wallCollision)
    {
        (this->_stopDraggin = true);
        (this->_wallCollision = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::ToExploding() -> void {
    this->_aiComponent->ChangeState(__S(2404), false);
    (this->_bodyExplosionPosition = this->_bodyPosition);
    this->_damageState->SetDamageState(true);
    (this->_playedExplosion = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::UpdateExplosion() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_explosionCounter += ::ProjectZ::Game1::DeltaTime);
    if (((static_cast<double>(this->_explosionCounter) > 1566.6666666666667) && (static_cast<double>((this->_explosionCounter - ::ProjectZ::Game1::DeltaTime)) < 1566.6666666666667)))
    {
        ::Microsoft::Xna::Framework::Vector2 particlePosition = (this->EntityPosition->get_Position() + (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 13.0f));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, static_cast<int32_t>((particlePosition).X), static_cast<int32_t>((particlePosition).Y), -8, -16, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(688), __S(196), true)));
    }
    if (((static_cast<double>(this->_explosionCounter) > 1266.6666666666667) && (static_cast<double>((this->_explosionCounter - ::ProjectZ::Game1::DeltaTime)) < 1266.6666666666667)))
    {
        (this->_lives--);
        if ((this->_lives <= 0))
        {
            (this->_isDying = true);
            this->OnDeath_0();
            return;
        }
    }
    if ((static_cast<double>(this->_explosionCounter) > 1866.6666666666667))
    {
        (this->_explosionCounter = 0.0f);
        this->ChangeDirection();
        this->_aiComponent->ChangeState(__S(709), false);
        (this->_bodyPosition = this->_bodyExplosionPosition);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::UpdateEatBox() -> void {
    (this->_eatBox = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* {  auto __t1 = this->_direction; {  if ((__t1 == 0)) return (this->_eatBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, -12.0f, 3.0f, 10.0f, 8.0f)); } {  if ((__t1 == 1)) return (this->_eatBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -3.0f, -12.0f, 6.0f, 3.0f, 8.0f)); } {  if ((__t1 == 2)) return (this->_eatBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 1.0f, -12.0f, 3.0f, 10.0f, 8.0f)); } {  if ((__t1 == 3)) return (this->_eatBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -3.0f, -7.0f, 6.0f, 3.0f, 8.0f)); } {  if (true) return (this->_eatBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, -12.0f, 3.0f, 10.0f, 8.0f)); } return ::System::switch_fail<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox*>(); }()));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::EatBombs() -> void {
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, (static_cast<int32_t>((this->EntityPosition->get_Position()).X) - 8), (static_cast<int32_t>((this->EntityPosition->get_Position()).Y) - 16), 16, 16, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* collidingObject : ::System::iter(*(this->_collidingObjects)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(collidingObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if (((collidingObject->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBomb>()) && (this->_eatBox->Box).Intersects(body->BodyBox->Box)))
        {
            ::ProjectZ::InGame::GameObjects::Things::ObjBomb* bomb = ::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjBomb>(collidingObject);
            if (bomb->Body->IsActive)
            {
                ::ProjectZ::InGame::Map::MapManager::ObjLink->BombList->Remove(bomb);
                bomb->set_IsActive(false);
                bomb->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(bomb));
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2405), true, 1.0f, 0.0f, false, 0.0f);
                this->ToExploding();
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::OnDeath_0() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    if ((this->_bossCount <= 1))
    {
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(197), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>((this->_bodyExplosionPosition).X), (static_cast<int32_t>((this->_bodyExplosionPosition).Y) + 8), 0, static_cast<::System::String*>(nullptr))));
    if (::ProjectZ::InGame::Things::GameSettings::ExScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(200, 2.0f, 1.0f, 50.0f, 25.5f, 1, 1);
    }
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>((this->_bodyExplosionPosition).X), (static_cast<int32_t>((this->_bodyExplosionPosition).Y) - 8), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2351), __S(2406), true)));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ((this->_sprite->SourceRectangle).X = (this->_spriteHead->ScaledRectangle).X);
    ((this->_sprite->SourceRectangle).Y = (this->_spriteHead->ScaledRectangle).Y);
    if ((this->_direction == 1))
    {
        ((this->_sprite->SourceRectangle).X += 18);
    }
    else
    {
        if ((this->_direction == 3))
        {
            ((this->_sprite->SourceRectangle).X += 36);
        }
    }
    (this->_sprite->SpriteEffect = ((this->_direction == 2) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)));
    ::Microsoft::Xna::Framework::Vector2 bodyDrawPosition = ((this->_bodyPosition + ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f)) + this->_bodyOffset);
    ::Microsoft::Xna::Framework::Rectangle bodyRectangle = this->_spriteBody0->ScaledRectangle;
    if ((this->_explosionCounter > 0.0f))
    {
        (this->_sprite->DrawOffset = ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
        if ((static_cast<double>(this->_explosionCounter) < 1700.0))
        {
            int32_t dir = ((this->_color == 0) ? 1 : -1);
            ((this->_sprite->SourceRectangle).Y += (18 * dir));
            ((bodyRectangle).Y += (18 * dir));
        }
        ::Microsoft::Xna::Framework::Vector2 targetPosition = (this->EntityPosition->get_Position() - ::Microsoft::Xna::Framework::Vector2(((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction)).X * 13.0f), ((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction)).Y * 12.0f)));
        float distance = ((this->_bodyExplosionPosition - targetPosition)).Length();
        if ((distance > 0.0f))
        {
            float amount = ::System::Math::Min(1.0f, ((1.0f * ::ProjectZ::Game1::TimeMultiplier) / distance));
            (this->_bodyExplosionPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_bodyExplosionPosition, targetPosition, amount));
        }
        if ((static_cast<double>(this->_explosionCounter) < 1000.0))
        {
        }
        else
        {
            if ((static_cast<double>(this->_explosionCounter) < 1100.0))
            {
                (bodyRectangle = this->_spriteBody1->ScaledRectangle);
                (this->_sprite->DrawOffset += (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 2.0f));
            }
            else
            {
                if ((static_cast<double>(this->_explosionCounter) < 1433.3333333333335))
                {
                    (bodyRectangle = this->_spriteBody2->ScaledRectangle);
                    (this->_sprite->DrawOffset += (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 4.0f));
                    if ((!this->_playedExplosion))
                    {
                        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
                        (this->_playedExplosion = true);
                    }
                }
                else
                {
                    if ((static_cast<double>(this->_explosionCounter) < 1533.3333333333335))
                    {
                        (bodyRectangle = this->_spriteBody1->ScaledRectangle);
                        (this->_sprite->DrawOffset += (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 2.0f));
                    }
                    else
                    {
                        if ((static_cast<double>(this->_explosionCounter) < 1633.3333333333335))
                        {
                        }
                    }
                }
            }
        }
        (bodyDrawPosition = (this->_bodyExplosionPosition + ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((-(bodyRectangle).Width) / 2)), static_cast<float>((-8 - ((bodyRectangle).Height / 2))))));
    }
    bool drawBodyFirst = ((((bodyDrawPosition).Y + static_cast<float>((bodyRectangle).Height)) <= this->EntityPosition->get_Y()) || ((this->_explosionCounter > 0.0f) && (this->_direction != 1)));
    if ((drawBodyFirst && this->_drawBody))
    {
        spriteBatch->Draw(this->_spriteHead->Texture, bodyDrawPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(bodyRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    }
    this->_bodyDrawComponent->Draw->Invoke(spriteBatch);
    if (((!drawBodyFirst) && this->_drawBody))
    {
        spriteBatch->Draw(this->_spriteHead->Texture, bodyDrawPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(bodyRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::OnDeath_b(bool pieceOfPower) -> void {
    this->_aiComponent->ChangeState(__S(714), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjHoneycomb.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb* {
    this->_objBee = ::System::Array<::ProjectZ::InGame::GameObjects::NPCs::ObjBees*>::New(6);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(501));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb* {
    this->_objBee = ::System::Array<::ProjectZ::InGame::GameObjects::NPCs::ObjBees*>::New(6);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 24)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -32, 16, 32));
    if (((!::System::String::IsNullOrEmpty(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        this->SpawnItem();
        (this->IsDead = true);
        return this;
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, 0, 0, 14, 14, 8);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(501), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(0.0f, -24.0f)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2128, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2129, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb::Init() -> void {
    ::ProjectZ::InGame::GameObjects::Base::GameObject* objTarin = this->Map->Objects->GetObjectOfType(static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 32, 32, ::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>());
    if ((static_cast<::System::Object*>(objTarin) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* objStick = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, static_cast<int32_t>(objTarin->EntityPosition->get_X()), static_cast<int32_t>(objTarin->EntityPosition->get_Y()), static_cast<::System::String*>(nullptr), __S(2637), __S(2638), __S(2639), ::Microsoft::Xna::Framework::Rectangle(0, 0, 8, 8), false, 32);
        (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>(objStick->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index))->IsActive = false);
        objStick->EntityPosition->SetParent(objTarin->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero(), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objStick));
    }
    (this->_objFollowerTarget = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 24), static_cast<::System::String*>(nullptr), __S(2640), __S(2641), static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Rectangle(0, 0, 8, 8), false, 32));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objFollowerTarget));
    this->SpawnBee(0);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb::OnKeyChange() -> void {
    ::System::String* honeycombFall = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2642));
    if ((!::System::String::op_Equality(honeycombFall, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(honeycombFall, __S(73))))
    {
        (this->_fallDown = true);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2642));
    }
    ::System::String* honeycombHit = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2643));
    if ((!::System::String::op_Equality(honeycombHit, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(honeycombHit, __S(73))))
    {
        ((this->_sprite->DrawOffset).X -= 1.0f);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2643));
    }
    ::System::String* honeycombReset = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2644));
    if ((!::System::String::op_Equality(honeycombReset, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(honeycombReset, __S(73))))
    {
        if ((!this->_spawnBees))
        {
            this->_objFollowerTarget->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 12.0f), (this->EntityPosition->get_Y() - 0.0f)));
            (this->_spawnBees = true);
            (this->_spawnCounter = 175.0);
            (this->_spawnIndex = 1);
            this->_objBee->at(0)->SetAngryMode();
        }
        ((this->_sprite->DrawOffset).X += 1.0f);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2644));
    }
    ::System::String* honeycombAttack = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2645));
    if ((!::System::String::op_Equality(honeycombAttack, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(honeycombAttack, __S(73))))
    {
        {
            int32_t i = 0;
            for (; (i < this->_objBee->get_Length()); (i++))
            {
                this->StartFollowing(i);
            }
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2645));
    }
    ::System::String* honeycombFade = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2646));
    if ((!::System::String::IsNullOrEmpty(honeycombFade)))
    {
        int32_t fadeTime = ::System::Prim<int32_t>::Parse(honeycombFade);
        {
            int32_t i = 0;
            for (; (i < this->_objBee->get_Length()); (i++))
            {
                this->_objBee->at(i)->FadeAway(static_cast<float>(fadeTime));
            }
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2646));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb::Update() -> void {
    if (this->_fallDown)
    {
        (this->_fallCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
        ((this->_sprite->DrawOffset).X = (-::System::MathF::Sin(((static_cast<float>((this->_fallCounter / 250.0)) * 3.1415927f) * 2.0f))));
        if ((this->_fallCounter > 250.0))
        {
            this->SpawnItem();
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
    if ((this->_spawnBees && (this->_spawnCounter > 2350.0)))
    {
        ::Microsoft::Xna::Framework::Vector2 playerDirection = (::Microsoft::Xna::Framework::Vector2(this->_objFollowerTarget->EntityPosition->get_X(), (this->_objFollowerTarget->EntityPosition->get_Y() + 16.0f)) - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
        if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (playerDirection).Normalize();
        }
        int32_t playerDir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDirection, 3.6913712f);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetWalkingDirection(playerDir);
    }
    if (this->_spawnBees)
    {
        (this->_spawnCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    if (((this->_spawnCounter < 175.0) || (this->_spawnIndex >= 6)))
    {
        return;
    }
    this->SpawnBee(this->_spawnIndex);
    this->_objBee->at(this->_spawnIndex)->SetAngryMode();
    (this->_spawnCounter -= 175.0);
    (this->_spawnIndex++);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb::SpawnBee(int32_t index_) -> void {
    (this->_objBee->at(index_) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjBees>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_X()) + 8)), static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_Y()) - 12))), static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objFollowerTarget), (index_ == 0)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBee->at(index_)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb::StartFollowing(int32_t index_) -> void {
    float radiants = (((static_cast<float>(index_) / 6.0f) * 3.1415927f) * 2.0f);
    ::Microsoft::Xna::Framework::Vector2 offset = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(radiants), ::System::MathF::Cos(radiants)) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(4, 7)));
    this->_objBee->at(index_)->SetFollowMode(offset);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb::SpawnItem() -> void {
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), static_cast<::System::String*>(nullptr), __S(2647), __S(500), static_cast<::System::String*>(nullptr), false);
    if ((!objItem->IsDead))
    {
        objItem->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() + 8.0f), 16.0f));
        (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(objItem->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index))->Bounciness = 0.0f);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
    }
}

// ---- ObjRaccoon.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon* {
    this->_rotationTimer = 0.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2181));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon* {
    this->_rotationTimer = 0.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2764));
    if ((!::System::String::op_Equality(value, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(value, __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_laughRectangle = ::ProjectZ::Base::RectangleF(static_cast<float>((posX - 64)), static_cast<float>((posY - 48)), 64.0f, 32.0f));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2765), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -10, 14, 10, 8); (__t1->IgnoresZ = true); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2233, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129)); return __t1; }()));
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2234, __t3, [__t3]() -> void { __t3->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t4 = this; return ::System::Delegate<bool()>::Method((intptr_t)2235, __t4, [__t4]() -> bool { return __t4->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t5 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2236, __t5, [__t5](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t5->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2237, __t6, [__t6]() -> void { __t6->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_bodyDrawComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon::Update() -> void {
    if (((!this->_messageShown) && (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() > this->EntityPosition->get_Y())))
    {
        (this->_messageShown = true);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1624), static_cast<::System::String*>(nullptr));
    }
    if (this->_isRotating)
    {
        this->UpdateRotation();
    }
    else
    {
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(this->_laughRectangle))
        {
            this->_animator->Play_s(__S(2766));
        }
        else
        {
            this->_animator->Play_s(__S(96));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon::UpdateRotation() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    int32_t playerDir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDirection, 3.926991f);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SetWalkingDirection(playerDir);
    ::Microsoft::Xna::Framework::Vector2 direction = this->_body->VelocityTarget;
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
        float speed = 3.5f;
        if ((this->_rotationTimer < 2000.0f))
        {
            (speed = (0.5f + ((this->_rotationTimer / 2000.0f) * 3.0f)));
        }
        (this->_body->VelocityTarget = (direction * speed));
        (this->_animator->SpeedMultiplier = (speed * 2.0f));
    }
    (this->_rotationTimer += ::ProjectZ::Game1::DeltaTime);
    if ((this->_rotationTimer > 4500.0f))
    {
        float height = ((this->_rotationTimer - 4500.0f) / 500.0f);
        this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), (height * 13.0f)));
    }
    if (((this->_rotationTimer > 5000.0f) && (!this->_exploded)))
    {
        (this->_exploded = true);
        (this->_sprite->IsVisible = false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), ((static_cast<int32_t>(this->EntityPosition->get_Y()) - 8) - 13), ::ProjectZ::InGame::Things::Values::LayerTop, __S(2767), __S(196), true)));
    }
    if (((this->_rotationTimer > 5250.0f) && (!this->_spawnedTarin)))
    {
        (this->_spawnedTarin = true);
        ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* npcTarin = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), static_cast<::System::String*>(nullptr), __S(2750), __S(2753), static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Rectangle(0, 0, 10, 10), false, 32);
        npcTarin->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), (this->EntityPosition->Z - 4.0f)));
        (npcTarin->get_Body()->Gravity = -0.175f);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(npcTarin));
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(npcTarin));
        (::ProjectZ::Game1::AudioManager->MusicLocked = false);
        ::ProjectZ::Game1::AudioManager->ResumeMusic();
    }
    if ((this->_rotationTimer > 6000.0f))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2764));
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
    }
    else
    {
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_isRotating)
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
    {
        this->StartMoving();
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon::StartMoving() -> void {
    ::ProjectZ::Game1::AudioManager->PauseMusic();
    (::ProjectZ::Game1::AudioManager->MusicLocked = true);
    (this->_isRotating = true);
    this->_animator->Play_s(__S(908));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2(0.5f, 0.5f));
    this->_body->set_OffsetX(-5.0f);
    this->_body->set_Width(10.0f);
    ::System::String* checkAchievement = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2768), __S(7));
    if (::System::String::op_Equality(checkAchievement, __S(7)))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(3, true);
    }
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2768));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon::KeyChanged() -> void {
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1624));
    if (!::System::String::op_Equality(value, static_cast<::System::String*>(nullptr)))
    {
        (this->_messageShown = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2181));
    return true;
}

// ---- ObjBush.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnItem, ::System::String* spriteId, bool hasCollider, bool drawShadow, bool setGrassField, int32_t drawLayer, ::System::String* pickupKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjBush* {
    this->NoRespawn = false;
    this->OnSpinyBeetle = false;
    this->IsGrass = false;
    this->fall_to_ground = false;
    this->bush_leaf_alpha = 0.9f;
    this->grass_leaf_alpha = 0.5f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, spriteId);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1444));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_respawnPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->_spawnItem = spawnItem);
    (this->_spriteId = spriteId);
    (this->_hasCollider = hasCollider);
    (this->_drawShadow = drawShadow);
    (this->_setGrassField = (this->IsGrass = setGrassField));
    (this->_drawLayer = drawLayer);
    (this->_pickupKey = pickupKey);
    (this->_field = this->Map->GetField_i_i(posX, posY));
    (this->_fieldPosX = (posX / 16));
    (this->_fieldPosY = (posY / 16));
    if ((!::System::String::IsNullOrEmpty(spawnItem)))
    {
        ::System::Array<::System::String*>* split = ([&]() -> ::System::Array<::System::String*>* { auto __t1 = spawnItem; return __t1 != nullptr ? (::System::Array<::System::String*>*)__t1->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0)) : static_cast<::System::Array<::System::String*>*>(nullptr); }());
        if ((([&]() -> ::System::Nullable<int32_t> { auto __t2 = split; return __t2 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t2->get_Length()) : ::System::Nullable<int32_t>{}; }()) >= ::System::Nullable<int32_t>((int32_t)(1))))
        {
            (this->_spawnObjectId = split->at(0));
            ::System::Array<::System::String*>* parameter = static_cast<::System::Array<::System::String*>*>(nullptr);
            if ((split->get_Length() >= 2))
            {
                (parameter = split->at(1)->Split((char16_t)46, static_cast<::System::StringSplitOptions>(0)));
            }
            (this->_spawnObjectParameter = ::ProjectZ::InGame::SaveLoad::MapData::GetParameter(this->_spawnObjectId, parameter));
            if ((static_cast<::System::Object*>(this->_spawnObjectParameter) == static_cast<::System::Object*>(nullptr)))
            {
                return this;
            }
            (this->_spawnObjectParameter->at(1) = ::System::box<int32_t>(posX));
            (this->_spawnObjectParameter->at(2) = ::System::box<int32_t>(posY));
        }
    }
    (this->_upperBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -5.0f, 0.0f, 8.0f, 8.0f, 4.0f, true));
    (this->_lowerBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -5.0f, 0.0f, 8.0f, 8.0f, 4.0f, false));
    (this->_hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -7.0f, 0.0f, 16.0f, 14.0f, 8.0f, true));
    if (hasCollider)
    {
        (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -4, 8, 8, 8); (__t3->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1459, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->Collision(__a0); }); }())); (__t3->DragAir = 1.0f); (__t3->Gravity = -0.125f); return __t3; }()));
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -7.0f, 0.0f, 16.0f, 14.0f, 16.0f, true);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
        ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(8388609)))); this->AddComponent(__t5, __t6); }());
        ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-8, -6, 16, 14), false), ([&]() { auto __t9 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1460, __t9, [__t9]() -> ::Microsoft::Xna::Framework::Vector3 { return __t9->CarryInit(); }); }()), ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1461, __t10, [__t10](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t10->CarryUpdate(__a0); }); }()), ([&]() { auto __t11 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1462, __t11, [__t11](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t11->CarryThrow(__a0); }); }())); (__t12->StartGrabbing = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1463, __t13, [__t13]() -> void { __t13->StartGrabbing(); }); }())); return __t12; }()))); this->AddComponent(__t7, __t8); }());
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1464, __t14, [__t14]() -> void { __t14->Update(); }); }()))));
    }
    if (setGrassField)
    {
        this->Map->SetFieldState(this->_fieldPosX, this->_fieldPosY, ::ProjectZ::InGame::Map::MapStates_FieldStates::Grass);
    }
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(spriteId, this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_hittableBox, ([&]() { auto __t17 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1465, __t17, [__t17](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t17->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t18->RespondClassicSword = true); return __t18; }()))); this->AddComponent(__t15, __t16); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, drawLayer)));
    if (drawShadow)
    {
        if ((static_cast<::System::Object*>(this->_body) == static_cast<::System::Object*>(nullptr)))
        {
            this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_Nullablef_Nullablef(this->_sprite, ::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, sprite->ScaledRectangle, ::Microsoft::Xna::Framework::Vector2(((sprite->Origin).X + 1.0f), ((sprite->Origin).Y - 1.0f)), ::System::Nullable<float>((float)(1.0f)), ::System::Nullable<float>((float)(0.0f)))));
        }
        else
        {
            this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
            (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
        }
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::Update() -> void {
    if ((!this->_isThrown))
    {
        return;
    }
    ::ProjectZ::InGame::Things::Values_CollisionTypes collisionType = (::ProjectZ::InGame::Map::Camera::get_ClassicMode() ? static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577) : ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
    ::ProjectZ::Base::Box outBox = ::ProjectZ::Base::Box::Empty;
    if ((((!this->Map->Is2dMap) && this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_upperBox->Box, ::ProjectZ::Base::Box::Empty, collisionType, 0, this->_body->Level, outBox)) && this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_lowerBox->Box, ::ProjectZ::Base::Box::Empty, collisionType, 0, this->_body->Level, outBox)))
    {
        this->DestroyBush(::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    int32_t damage = 2;
    ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (this->_hittableBox->Box).get_Center(), this->_hittableBox->Box, ::ProjectZ::InGame::Things::HitType::ThrownObject, damage, false, true);
    if (((hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::None) && (hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::NoneBlocking)))
    {
        this->DestroyBush(::Microsoft::Xna::Framework::Vector2((this->_body->Velocity).X, (this->_body->Velocity).Y));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_collisionComponent->IsActive = false);
    (this->_body->IsActive = false);
    this->SpawnItem(::Microsoft::Xna::Framework::Vector2::get_Zero());
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 6.0f), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - 6.0f));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 1.0f));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::Collision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    this->DestroyBush(::Microsoft::Xna::Framework::Vector2((this->_body->Velocity).X, (this->_body->Velocity).Y));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->OnSpinyBeetle)
    {
        if (((((hitType & ::ProjectZ::InGame::Things::HitType::SwordShot) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::Hookshot) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::Bow) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
            this->DestroyBush(direction);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
        }
        if (((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::None;
        }
        if ((((hitType & ::ProjectZ::InGame::Things::HitType::MagicPowder) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::MagicRod) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::None;
        }
    }
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!(this->_field).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((::ProjectZ::InGame::Map::MapManager::ObjLink->get_ClassicSword() && ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsPoking)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject) && (gameObject->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>())))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((((!this->OnSpinyBeetle) && ((hitType & ::ProjectZ::InGame::Things::HitType::Boomerang) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::MagicRod) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        if ((!this->_setGrassField))
        {
            ::ProjectZ::InGame::GameObjects::Effects::ObjBushExplosion* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjBushExplosion>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->EntityPosition->Z)), 0, 0);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
            this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
            if ((!this->NoRespawn))
            {
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBushRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->_respawnPosition->get_X()) - 8), (static_cast<int32_t>(this->_respawnPosition->get_Y()) - 8), this->_spawnItem, this->_spriteId, this->_hasCollider, this->_drawShadow, this->_setGrassField, this->_drawLayer, this->_pickupKey)));
            }
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            return ::ProjectZ::InGame::Things::Values_HitCollision::None;
        }
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::MagicPowder) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        if ((!this->_setGrassField))
        {
            if ((!this->NoRespawn))
            {
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBushRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->_respawnPosition->get_X()) - 8), (static_cast<int32_t>(this->_respawnPosition->get_Y()) - 8), this->_spawnItem, this->_spriteId, this->_hasCollider, this->_drawShadow, this->_setGrassField, this->_drawLayer, this->_pickupKey)));
            }
            (this->IsDead = true);
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            this->SpawnItem(direction);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
        }
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((((((((((this->IsDead || ((hitType & ::ProjectZ::InGame::Things::HitType::SwordHold) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || (((hitType & ::ProjectZ::InGame::Things::HitType::SwordPoke) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && (!this->_hasCollider))) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (((!::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs) || (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(407))) == static_cast<::System::Object*>(nullptr))) && (hitType == ::ProjectZ::InGame::Things::HitType::SwordShot))) || (hitType == ::ProjectZ::InGame::Things::HitType::PegasusBootsPush)) || ((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) && (!this->_hasCollider))) || ((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang) && (!this->_hasCollider))) || ((hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject) && (!this->_hasCollider))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    ::ProjectZ::InGame::GameObjects::ObjLink* player{};
    if (((((player = dynamic_cast<::ProjectZ::InGame::GameObjects::ObjLink*>(gameObject)) != nullptr)) && ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        ::ProjectZ::Base::RectangleF collidingRec = ((player->SwordDamageBox).Rectangle()).GetIntersection((this->_hittableBox->Box).Rectangle());
        float collidingArea = ((collidingRec).Width * (collidingRec).Height);
        if ((collidingArea < 16.0f))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::None;
        }
    }
    this->SpawnItem(direction);
    this->DestroyBush(direction);
    return ::ProjectZ::InGame::Things::Values_HitCollision::NoneBlocking;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::SpawnItem(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    if ((!::System::String::IsNullOrEmpty(this->_pickupKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_pickupKey, __S(73));
    }
    bool spawnedObject = false;
    if ((!::System::String::IsNullOrEmpty(this->_spawnObjectId)))
    {
        ::ProjectZ::InGame::GameObjects::Base::GameObject* objSpawnedObject = ::ProjectZ::InGame::Map::ObjectManager::GetGameObject(this->Map, this->_spawnObjectId, this->_spawnObjectParameter);
        (spawnedObject = this->Map->Objects->SpawnObject_GameObject(objSpawnedObject));
        ::ProjectZ::InGame::GameObjects::Things::ObjItem* spawnedItem{};
        if ((spawnedObject && (((spawnedItem = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjItem*>(objSpawnedObject)) != nullptr))))
        {
            spawnedItem->SetVelocity(::Microsoft::Xna::Framework::Vector3(((direction).X * 0.5f), ((direction).Y * 0.5f), 0.75f));
        }
        ::ProjectZ::InGame::GameObjects::Things::ObjHole* spawnedHole{};
        if ((((spawnedHole = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjHole*>(objSpawnedObject)) != nullptr)))
        {
            spawnedHole->BushSpawn();
        }
    }
    if ((!spawnedObject))
    {
        if ((::ProjectZ::Game1::RandomNumber->Next(0, 8) != 0))
        {
            return;
        }
        ::System::String* itemSpawn = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(82) : __S(77));
        if ((::ProjectZ::InGame::Things::GameSettings::NoHeartDrops && ::System::String::op_Equality(itemSpawn, __S(82))))
        {
            (itemSpawn = __S(0));
        }
        if ((!::System::String::IsNullOrEmpty(itemSpawn)))
        {
            ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), __S(691), static_cast<::System::String*>(nullptr), itemSpawn, static_cast<::System::String*>(nullptr), true);
            objItem->SetVelocity(::Microsoft::Xna::Framework::Vector3(((direction).X * 0.5f), ((direction).Y * 0.5f), 0.75f));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::DestroyBush(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    if (this->IsDead)
    {
        return;
    }
    (this->IsDead = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1445), true, 1.0f, 0.0f, false, 0.0f);
    if ((!this->NoRespawn))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBushRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->_respawnPosition->get_X()) - 8), (static_cast<int32_t>(this->_respawnPosition->get_Y()) - 8), this->_spawnItem, this->_spriteId, this->_hasCollider, this->_drawShadow, this->_setGrassField, this->_drawLayer, this->_pickupKey)));
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->RemoveFieldState(this->_fieldPosX, this->_fieldPosY, ::ProjectZ::InGame::Map::MapStates_FieldStates::Grass);
    bool classic = (!this->fall_to_ground);
    float bushAlpha = this->bush_leaf_alpha;
    float grassAlpha = this->grass_leaf_alpha;
    if (this->OnSpinyBeetle)
    {
        this->SpinyBeetle->set_ObjectDestroyed(true);
    }
    if (classic)
    {
        bool isSwamp = this->DetermineSwampVariant();
        {
            int32_t i = 0;
            for (; (i < 4); (i++))
            {
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), this->_setGrassField, isSwamp, i, bushAlpha, grassAlpha)));
            }
        }
    }
    else
    {
        ::System::Array<::Microsoft::Xna::Framework::Point>* offsets = ::System::Array<::Microsoft::Xna::Framework::Point>::Of({::Microsoft::Xna::Framework::Point(-7, -1), ::Microsoft::Xna::Framework::Point(1, -1), ::Microsoft::Xna::Framework::Point(-7, 7), ::Microsoft::Xna::Framework::Point(1, 7)});
        {
            int32_t i = 0;
            for (; (i < offsets->get_Length()); (i++))
            {
                float posZ = ((this->EntityPosition->Z + 5.0f) - (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 40)) / 10.0f));
                ::ProjectZ::InGame::GameObjects::Things::ObjLeaf* newLeaf = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjLeaf>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + (offsets->at(i)).X), (static_cast<int32_t>(this->EntityPosition->get_Y()) + (offsets->at(i)).Y), posZ, this->_setGrassField, direction, bushAlpha, grassAlpha);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(newLeaf));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::DetermineSwampVariant() -> bool {
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::get_CollideComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent* {
    return this->_collisionComponent;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::get_HitComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* {
    return this->_hitComponent;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::get_CarryComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* {
    return this->_carriableComponent;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBush::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- ObjNoFollower.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjNoFollower::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjNoFollower* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1400));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjNoFollower::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjNoFollower* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::ProjectZ::Game1::GameManager->SetNoFollowersMap();
    return this;
}

// ---- ObjObjectRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectRespawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjObjectRespawner* {
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1510));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Red() * 0.65f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectRespawner::__ctor_Map_i_i_s_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strDisableKey, ::System::String* strSpawnObjectId, ::System::String* strSpawnParameter) -> ::ProjectZ::InGame::GameObjects::Things::ObjObjectRespawner* {
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_spawnBox = ::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 8.0f));
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    (this->_strDisableKey = strDisableKey);
    (this->_strSpawnObjectId = strSpawnObjectId);
    ::System::Array<::System::String*>* parameter = static_cast<::System::Array<::System::String*>*>(nullptr);
    if (!::System::String::op_Equality(strSpawnParameter, static_cast<::System::String*>(nullptr)))
    {
        (parameter = strSpawnParameter->Split((char16_t)46, static_cast<::System::StringSplitOptions>(0)));
        {
            int32_t i = 0;
            for (; (i < parameter->get_Length()); (i++))
            {
                (parameter->at(i) = parameter->at(i)->Replace(__S(90), __S(8)));
            }
        }
    }
    (this->_objParameter = ::ProjectZ::InGame::SaveLoad::MapData::GetParameter(strSpawnObjectId, parameter));
    if ((static_cast<::System::Object*>(this->_objParameter) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_objParameter->at(1) = ::System::box<int32_t>(posX));
        (this->_objParameter->at(2) = ::System::box<int32_t>(posY));
    }
    if (::System::String::op_Equality(this->_strSpawnObjectId, static_cast<::System::String*>(nullptr)))
    {
        (this->IsDead = true);
        return this;
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1605, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    if ((!::System::String::IsNullOrEmpty(this->_strDisableKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1606, __t2, [__t2]() -> void { __t2->OnKeyChange(); }); }()))));
    }
    this->OnKeyChange();
    this->SpawnObject();
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectRespawner::OnKeyChange() -> void {
    if (::System::String::IsNullOrEmpty(this->_strDisableKey))
    {
        return;
    }
    ::System::String* state = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_strDisableKey, __S(7));
    (this->_isActive = !::System::String::op_Equality(state, __S(73)));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectRespawner::Update() -> void {
    if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        if (((!this->_isActive) || ((static_cast<::System::Object*>(this->_spawnedObject) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(this->_spawnedObject->Map) != static_cast<::System::Object*>(nullptr)))))
        {
            (this->_spawnCounter = 350.0f);
            return;
        }
        (this->_spawnCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_spawnCounter > 0.0f))
        {
            return;
        }
        ::ProjectZ::Base::Box outBox = ::ProjectZ::Base::Box::Empty;
        if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_spawnBox, ::ProjectZ::Base::Box::Empty, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(9), 0, 0, outBox))
        {
            (this->_spawnCounter = 87.5f);
            return;
        }
        this->SpawnObject();
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1604), true, 1.0f, 0.0f, false, 0.0f);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true)));
    }
    else
    {
        ::ProjectZ::Base::Box outBox = ::ProjectZ::Base::Box::Empty;
        if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_spawnBox, ::ProjectZ::Base::Box::Empty, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(9), 0, 0, outBox))
        {
            return;
        }
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            (this->_respawnStart = true);
        }
        if (this->_respawnStart)
        {
            (this->_respawnTimer += ::ProjectZ::Game1::DeltaTime);
            if ((this->_respawnTimer >= 250.0f))
            {
                this->SpawnObject();
                (this->_respawnStart = false);
                (this->_respawnTimer = 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectRespawner::SpawnObject() -> void {
    (this->_spawnedObject = ::ProjectZ::InGame::Map::ObjectManager::GetGameObject(this->Map, this->_strSpawnObjectId, this->_objParameter));
    ::ProjectZ::InGame::GameObjects::Things::ObjStone* spawnStone{};
    if ((((spawnStone = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjStone*>(this->_spawnedObject)) != nullptr)))
    {
        (spawnStone->FromObjSpawner = true);
    }
    this->Map->Objects->SpawnObject_GameObject(this->_spawnedObject);
}

// ---- ObjShadowSetter.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjShadowSetter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjShadowSetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1630));
    (this->EditorColor = ::Microsoft::Xna::Framework::Color::get_Red());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjShadowSetter::__ctor_Map_i_i_f_f(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, float height, float rotation) -> ::ProjectZ::InGame::GameObjects::Things::ObjShadowSetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Map->ShadowHeight = height);
    (this->Map->ShadowRotation = rotation);
    (this->IsDead = true);
    return this;
}

// ---- ObjSpikes.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjSpikes::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjSpikes* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1636));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpikes::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjSpikes* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Lamp);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1637), false));
    this->_animator->Play_s(__S(96));
    (this->_animationLength = this->_animator->GetAnimationTime_i_i(0, this->_animator->get_CurrentAnimation()->Frames->get_Length()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 2)), static_cast<float>((posY + 2)), 0.0f, 12.0f, 12.0f, 2.0f), ::ProjectZ::InGame::Things::HitType::ClassicSword, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero())));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1655, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpikes::Update() -> void {
    this->_animator->SetFrame(0);
    this->_animator->SetTime(::System::fmod_(::ProjectZ::Game1::TotalGameTime, static_cast<double>(this->_animationLength)));
    this->_animator->Update();
}

// ---- ObjTransition.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjTransition::__ctor(::ProjectZ::InGame::Map::Map* map) -> ::ProjectZ::InGame::GameObjects::Things::ObjTransition* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::get_SprObjects());
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(240, 16, 16, 16));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1681, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerTop, (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjTransition::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    int32_t gameWidth = ::ProjectZ::Game1::RenderWidth;
    int32_t gameHeight = ::ProjectZ::Game1::RenderHeight;
    if ((!this->WobbleTransition))
    {
        (this->_circleSize = (((1.0f - this->Percentage) * static_cast<float>(::System::Math::Sqrt(static_cast<double>(((gameWidth * gameWidth) + (gameHeight * gameHeight)))))) / 2.0f));
        ::Microsoft::Xna::Framework::Vector2 playerPosition = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() * ::ProjectZ::InGame::Map::MapManager::Camera->Scale), (((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - 8.0f) - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosZ()) * ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
        float centerX = ((static_cast<float>(gameWidth) / 2.0f) - ((::ProjectZ::InGame::Map::MapManager::Camera->Location).X - (playerPosition).X));
        float centerY = ((static_cast<float>(gameHeight) / 2.0f) - ((::ProjectZ::InGame::Map::MapManager::Camera->Location).Y - (playerPosition).Y));
        ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(1655))->SetValue(15.0f);
        ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(1656))->SetValue(this->_circleSize);
        ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(1657))->SetValue(centerX);
        ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(1658))->SetValue(centerY);
        ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(11))->SetValue(gameWidth);
        ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(12))->SetValue(gameHeight);
        { auto __t1 = ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(13)); if (__t1 != nullptr) { __t1->SetValue(::ProjectZ::InGame::Map::MapManager::Camera->Scale); } };
        { auto __t2 = ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(1659)); if (__t2 != nullptr) { __t2->SetValue((::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? 1.0f : 0.0f)); } };
        { auto __t3 = ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(1660)); if (__t3 != nullptr) { __t3->SetValue((::ProjectZ::InGame::Map::MapManager::Camera->get_PixelGridOffset()).X); } };
        { auto __t4 = ::ProjectZ::InGame::Graphics::Resources::CircleShader->get_Parameters()->get_Item(__S(1661)); if (__t4 != nullptr) { __t4->SetValue((::ProjectZ::InGame::Map::MapManager::Camera->get_PixelGridOffset()).Y); } };
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::CircleShader, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, 0, gameWidth, gameHeight), this->TransitionColor);
        spriteBatch->End();
    }
    else
    {
        ::ProjectZ::Game1::GameManager->ChangeRenderTarget();
        ::ProjectZ::InGame::Graphics::Resources::WobbleEffect->get_Parameters()->get_Item(__S(11))->SetValue(gameWidth);
        ::ProjectZ::InGame::Graphics::Resources::WobbleEffect->get_Parameters()->get_Item(__S(12))->SetValue(gameHeight);
        ::ProjectZ::InGame::Graphics::Resources::WobbleEffect->get_Parameters()->get_Item(__S(13))->SetValue(::ProjectZ::InGame::Map::MapManager::Camera->Scale);
        ::ProjectZ::InGame::Graphics::Resources::WobbleEffect->get_Parameters()->get_Item(__S(1662))->SetValue(this->Brightness);
        ::ProjectZ::InGame::Graphics::Resources::WobbleEffect->get_Parameters()->get_Item(__S(1515))->SetValue((this->WobblePercentage * 30.0f));
        ::ProjectZ::InGame::Graphics::Resources::WobbleEffect->get_Parameters()->get_Item(__S(1663))->SetValue(((0.5f - (::System::MathF::Cos((this->WobblePercentage * 4.0f)) / 2.0f)) * 3.0f));
        ::ProjectZ::InGame::Graphics::Resources::WobbleEffect->get_Parameters()->get_Item(__S(1664))->SetValue(16);
        { auto __t5 = ::ProjectZ::InGame::Graphics::Resources::WobbleEffect->get_Parameters()->get_Item(__S(1659)); if (__t5 != nullptr) { __t5->SetValue((::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? 1.0f : 0.0f)); } };
        { auto __t6 = ::ProjectZ::InGame::Graphics::Resources::WobbleEffect->get_Parameters()->get_Item(__S(1661)); if (__t6 != nullptr) { __t6->SetValue((::ProjectZ::InGame::Map::MapManager::Camera->get_PixelGridOffset()).Y); } };
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::WobbleEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
        spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(::ProjectZ::Game1::GameManager->GetLastRenderTarget()), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Color::get_White());
        spriteBatch->End();
    }
}

// ---- Resources.cs
auto ::ProjectZ::InGame::Graphics::Resources::ParseAtlasTags(::System::String* filePath) -> ::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant> {
    ::System::Array<::System::String*>* parts = ::System::IO::Path::GetFileNameWithoutExtension(filePath)->ToLowerInvariant()->Split((char16_t)95, static_cast<::System::StringSplitOptions>(0));
    ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::English;
    ::ProjectZ::InGame::Graphics::Resources_AtlasVariant variant = ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default;
    {
        int32_t i = 0;
        for (; (i < parts->get_Length()); (i++))
        {
            {
                auto __t2 = parts->at(i);
                if (::System::String::op_Equality(__t2, __S(56)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Chinese);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2939)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::German);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2940)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Spanish);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2941)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::French);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2942)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Indonesian);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2943)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Italian);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2944)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Portuguese);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2945)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Portuguese);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2946)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Russian);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2947)))
                {
                    (lang = ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Swedish);
                    goto __sw_end1;
                }
                else if (::System::String::op_Equality(__t2, __S(2948)))
                {
                    (variant = ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux);
                    goto __sw_end1;
                }
            }
            __sw_end1:;
        }
    }
    return ::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(lang, variant));
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadIntro(::Microsoft::Xna::Framework::Graphics::GraphicsDevice* graphics, ::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    (::ProjectZ::InGame::Graphics::Resources::SprWhite = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::Texture2D>(graphics, 1, 1));
    ::ProjectZ::InGame::Graphics::Resources::SprWhite->SetData<::Microsoft::Xna::Framework::Color>(::System::Array<::Microsoft::Xna::Framework::Color>::Of({::Microsoft::Xna::Framework::Color::get_White()}));
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        ::System::String* modButtons = ::System::Linq::Enumerable::FirstOrDefault<::System::String*>(::ProjectZ::InGame::Things::GameFS::EnumerateFiles(::ProjectZ::InGame::Things::GameFS::NormalizePath(::ProjectZ::InGame::Things::Values::get_ResolvedMods()), true, ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* name) -> bool
            {
                return name->Equals(__S(2949), static_cast<::System::StringComparison>(5));
            }), static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)));
        if (!::System::String::op_Equality(modButtons, static_cast<::System::String*>(nullptr)))
        {
            ::ProjectZ::InGame::Graphics::Resources::LoadTexture(::ProjectZ::InGame::Graphics::Resources::SprButtons, modButtons);
        }
        else
        {
            ::ProjectZ::InGame::Graphics::Resources::LoadTexture(::ProjectZ::InGame::Graphics::Resources::SprButtons, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2950), __S(2949)));
        }
    }
    ::System::String* introPath = ::ProjectZ::InGame::Things::GameFS::NormalizePath(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2951)));
    ::ProjectZ::InGame::Graphics::Resources::LoadTexturesFromFolder(introPath, false);
    ::System::String* graphicsModsPath = ::ProjectZ::InGame::Things::GameFS::NormalizePath(::ProjectZ::InGame::Things::Values::get_PathGraphicsMods());
    if (::ProjectZ::InGame::Things::GameFS::IsDirectory(graphicsModsPath))
    {
        ::System::Collections::Generic::IEnumerable<::System::String*>* introDirs = ::ProjectZ::InGame::Things::GameFS::EnumerateDirectories(graphicsModsPath, true, ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* dir) -> bool
            {
                return ::System::String::Equals(dir, __S(2951), static_cast<::System::StringComparison>(5));
            }), static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr));
        for (::System::String* introDir : ::System::iter(*(introDirs)))
        {
            ::ProjectZ::InGame::Graphics::Resources::LoadTexturesFromFolder(introDir, false);
        }
    }
    ::ProjectZ::InGame::Graphics::Resources::AddSoundEffect(content, __S(285));
    ::ProjectZ::InGame::Graphics::Resources::AddSoundEffect(content, __S(333));
    ::ProjectZ::InGame::Graphics::Resources::AddSoundEffect(content, __S(866));
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadShaders(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    (::ProjectZ::InGame::Graphics::Resources::PixelGrid = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(2952)));
    (::ProjectZ::InGame::Graphics::Resources::ColorCorrect = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(2953)));
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadBlurEffect(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    (::ProjectZ::InGame::Graphics::Resources::BlurEffect = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(2954)));
    (::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(2955)));
}

auto ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::Microsoft::Xna::Framework::Graphics::Texture2D*& target, ::System::String* inputPath) -> void {
    (inputPath = ::ProjectZ::InGame::Things::GameFS::NormalizePath(inputPath));
    {
        try
        {
            ::ProjectZ::InGame::Graphics::Resources::LoadTexture(target, inputPath);
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadTextures(::Microsoft::Xna::Framework::Graphics::GraphicsDevice* graphics, ::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    ::ProjectZ::InGame::Graphics::Resources::LoadTilesetSizes();
    ::Microsoft::Xna::Framework::Graphics::Texture2D* __t1{};
    ::ProjectZ::InGame::Graphics::Resources::LoadTexture(__t1, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2956), __S(2957)));
    ::ProjectZ::InGame::Graphics::Resources::LoadTexture(::ProjectZ::InGame::Graphics::Resources::SprGameSequences, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2958), __S(2959)));
    ::ProjectZ::InGame::Graphics::Resources::LoadTexture(::ProjectZ::InGame::Graphics::Resources::SprGameSequencesFinal, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2958), __S(2960)));
    ::ProjectZ::InGame::Graphics::Resources::LoadTexture(::ProjectZ::InGame::Graphics::Resources::SprPhotosEng, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2962)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosChn, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2963)));
#ifndef __3DS__
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosDeu, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2964)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosEsp, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2965)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosFre, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2966)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosInd, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2967)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosIta, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2968)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosPor, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2969)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosRus, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2970)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosSwe, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2971)));
#endif
    ::ProjectZ::InGame::Graphics::Resources::LoadTexture(::ProjectZ::InGame::Graphics::Resources::SprPhotosEngRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2972)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosChnRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2973)));
#ifndef __3DS__
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosDeuRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2974)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosEspRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2975)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosFreRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2976)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosIndRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2977)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosItaRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2978)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosPorRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2979)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosRusRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2980)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(::ProjectZ::InGame::Graphics::Resources::SprPhotosSweRedux, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2961), __S(2981)));
#endif
    ::Microsoft::Xna::Framework::Graphics::Texture2D* _nullTex = static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::Texture2D* __t2{};
    ::ProjectZ::InGame::Graphics::Resources::LoadTexture(__t2, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2982)));
#ifdef __3DS__
    ::ProjectZ::InGame::Graphics::Resources::TextureList->set_Item(__S(2982), __t2);
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(_nullTex, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2983)));
#else
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(_nullTex, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2984)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(_nullTex, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2985)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(_nullTex, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2986)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(_nullTex, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2987)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(_nullTex, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2988)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(_nullTex, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2989)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(_nullTex, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2990)));
    ::ProjectZ::InGame::Graphics::Resources::TryLoadTextures(_nullTex, ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2991)));
#endif
    ::ProjectZ::InGame::Graphics::Resources::LoadTexturesFromFolder(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2992)), false);
    ::ProjectZ::InGame::Graphics::Resources::LoadTexturesFromFolder(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2958)), false);
    ::ProjectZ::InGame::Graphics::Resources::LoadTexturesFromFolder(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2993)), false);
    ::ProjectZ::InGame::Graphics::Resources::LoadTexturesFromFolder(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(374), __S(2994)), false);
    ::ProjectZ::InGame::Graphics::Resources::LoadTexturesFromFolder(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2995)), false);
    ::System::String* graphicsModsPath = ::ProjectZ::InGame::Things::GameFS::NormalizePath(::ProjectZ::InGame::Things::Values::get_PathGraphicsMods());
    if (::ProjectZ::InGame::Things::GameFS::IsDirectory(graphicsModsPath))
    {
        ::ProjectZ::InGame::Graphics::Resources::LoadTexturesFromFolder(graphicsModsPath, true);
    }
    (::ProjectZ::InGame::Graphics::Resources::SprLink = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(2996)));
    (::ProjectZ::InGame::Graphics::Resources::SprLinkCloak = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(2997)));
    (::ProjectZ::InGame::Graphics::Resources::SprEnemies = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(2998)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsAnimated = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(2999)));
    (::ProjectZ::InGame::Graphics::Resources::SprMidBoss = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3000)));
    (::ProjectZ::InGame::Graphics::Resources::SprNightmares = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3001)));
    (::ProjectZ::InGame::Graphics::Resources::SprBlurTileset = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3002)));
    (::ProjectZ::InGame::Graphics::Resources::SprNpCs = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3003)));
    (::ProjectZ::InGame::Graphics::Resources::SprNpCsRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3004)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsEng = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3005)));
#ifndef __3DS__
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsChn = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3006)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsDeu = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3007)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsEsp = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3008)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsFre = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3009)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsInd = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3010)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsIta = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3011)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsPor = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3012)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsRus = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3013)));
    (::ProjectZ::InGame::Graphics::Resources::SprObjectsSwe = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3014)));
#endif
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapEng = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3015)));
#ifndef __3DS__
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapChn = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3016)));
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapDeu = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3017)));
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapEsp = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3018)));
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapFre = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3019)));
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapInd = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3020)));
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapIta = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3021)));
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapPor = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3022)));
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapRus = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3023)));
    (::ProjectZ::InGame::Graphics::Resources::SprMiniMapSwe = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3024)));
#endif
    (::ProjectZ::InGame::Graphics::Resources::SprItemEng = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3025)));
#ifndef __3DS__
    (::ProjectZ::InGame::Graphics::Resources::SprItemChn = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3026)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemDeu = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3027)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemEsp = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3028)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemFre = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3029)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemInd = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3030)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemIta = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3031)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemPor = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3032)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemRus = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3033)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemSwe = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3034)));
#endif
    (::ProjectZ::InGame::Graphics::Resources::SprItemEngRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3035)));
#ifndef __3DS__
    (::ProjectZ::InGame::Graphics::Resources::SprItemChnRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3036)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemDeuRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3037)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemEspRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3038)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemFreRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3039)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemIndRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3040)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemItaRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3041)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemPorRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3042)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemRusRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3043)));
    (::ProjectZ::InGame::Graphics::Resources::SprItemSweRedux = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3044)));
#endif
    (::ProjectZ::InGame::Graphics::Resources::EditorFont = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3045)));
    (::ProjectZ::InGame::Graphics::Resources::EditorFontHeight = static_cast<int32_t>((::ProjectZ::InGame::Graphics::Resources::EditorFont->MeasureString(__S(1122))).Y));
    (::ProjectZ::InGame::Graphics::Resources::EditorFontMonoSpace = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3046)));
    (::ProjectZ::InGame::Graphics::Resources::EditorFontSmallMonoSpace = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3047)));
    (::ProjectZ::InGame::Graphics::Resources::GameHeaderFont = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3048)));
    (::ProjectZ::InGame::Graphics::Resources::FontCredits = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3049)));
    (::ProjectZ::InGame::Graphics::Resources::FontCreditsHeader = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3050)));
    (::ProjectZ::InGame::Graphics::Resources::smallFont = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3051)));
    (::ProjectZ::InGame::Graphics::Resources::smallFont_redux = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3052)));
    (::ProjectZ::InGame::Graphics::Resources::smallFont_vwf = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3053)));
    (::ProjectZ::InGame::Graphics::Resources::smallFont_vwf_redux = content->Load<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(__S(3054)));
    // The port supplies the Unicode glyphs; PC bitmap font XNBs are not needed.
    (::ProjectZ::InGame::Graphics::Resources::smallFont_chn = ::System::gc_new<::MonoGame::Extended::BitmapFonts::BitmapFont>());
    (::ProjectZ::InGame::Graphics::Resources::smallFont_chn_redux = ::ProjectZ::InGame::Graphics::Resources::smallFont_chn);
    (::ProjectZ::InGame::Graphics::Resources::SprTiledBlock = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::Texture2D>(graphics, 2, 2));
    ::ProjectZ::InGame::Graphics::Resources::SprTiledBlock->SetData<::Microsoft::Xna::Framework::Color>(::System::Array<::Microsoft::Xna::Framework::Color>::Of({::Microsoft::Xna::Framework::Color::get_White(), ::Microsoft::Xna::Framework::Color::get_LightGray(), ::Microsoft::Xna::Framework::Color::get_LightGray(), ::Microsoft::Xna::Framework::Color::get_White()}));
    (::ProjectZ::InGame::Graphics::Resources::EditorEyeOpen = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3057)));
    (::ProjectZ::InGame::Graphics::Resources::EditorEyeClosed = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3058)));
    (::ProjectZ::InGame::Graphics::Resources::EditorIconDelete = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3059)));
    (::ProjectZ::InGame::Graphics::Resources::EditorIconEdit = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3060)));
    (::ProjectZ::InGame::Graphics::Resources::EditorIconSelect = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3061)));
    (::ProjectZ::InGame::Graphics::Resources::SprLight = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3062)));
    (::ProjectZ::InGame::Graphics::Resources::SprLightRoomH = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3063)));
    (::ProjectZ::InGame::Graphics::Resources::SprLightRoomV = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3064)));
    (::ProjectZ::InGame::Graphics::Resources::SprMamuLight = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3065)));
    (::ProjectZ::InGame::Graphics::Resources::SprShadow = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3066)));
    ::ProjectZ::InGame::Graphics::Resources::LoadContentTextureWithAtlas(content, __S(3067));
    (::ProjectZ::InGame::Graphics::Resources::SprIconOptions = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3068)));
    (::ProjectZ::InGame::Graphics::Resources::SprIconErase = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3069)));
    (::ProjectZ::InGame::Graphics::Resources::SprIconCopy = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3070)));
    (::ProjectZ::InGame::Graphics::Resources::sgbBorder = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3071)));
    (::ProjectZ::InGame::Graphics::Resources::SprFog = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3072)));
    (::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3073)));
    (::ProjectZ::InGame::Graphics::Resources::BlurEffectH = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3074)));
    (::ProjectZ::InGame::Graphics::Resources::BlurEffectV = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3075)));
    (::ProjectZ::InGame::Graphics::Resources::BBlurEffectH = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3076)));
    (::ProjectZ::InGame::Graphics::Resources::BBlurEffectV = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3077)));
    (::ProjectZ::InGame::Graphics::Resources::FullShadowEffect = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3078)));
    (::ProjectZ::InGame::Graphics::Resources::SaturationEffect = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3079)));
    (::ProjectZ::InGame::Graphics::Resources::WobbleEffect = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3080)));
    (::ProjectZ::InGame::Graphics::Resources::CircleShader = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3081)));
    (::ProjectZ::InGame::Graphics::Resources::LightShader = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3082)));
    (::ProjectZ::InGame::Graphics::Resources::LightFadeShader = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3083)));
    ::Microsoft::Xna::Framework::Graphics::Effect* cloudShader = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3084));
    (::ProjectZ::InGame::Graphics::Resources::CloudShader = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteShader>())->__ctor(cloudShader));
    ::ProjectZ::InGame::Graphics::Resources::CloudShader->FloatParameter->Add(__S(1516), 1.0f);
    ::ProjectZ::InGame::Graphics::Resources::CloudShader->FloatParameter->Add(__S(1517), 1.0f);
    (::ProjectZ::InGame::Graphics::Resources::NoiseTexture = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3085)));
    (::ProjectZ::InGame::Graphics::Resources::ThanosShader = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3086)));
    ::ProjectZ::InGame::Graphics::Resources::ThanosShader->get_Parameters()->get_Item(__S(3087))->SetValue(static_cast<::Microsoft::Xna::Framework::Graphics::Texture*>(::ProjectZ::InGame::Graphics::Resources::NoiseTexture));
    ::ProjectZ::InGame::Graphics::Resources::ThanosShader->get_Parameters()->get_Item(__S(3088))->SetValue(::Microsoft::Xna::Framework::Vector2((static_cast<float>(::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(::ProjectZ::InGame::Graphics::Resources::SprGameSequencesFinal)) / static_cast<float>(::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(::ProjectZ::InGame::Graphics::Resources::NoiseTexture))), (static_cast<float>(::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(::ProjectZ::InGame::Graphics::Resources::SprGameSequencesFinal)) / static_cast<float>(::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(::ProjectZ::InGame::Graphics::Resources::NoiseTexture)))));
    (::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader0 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteShader>())->__ctor(::ProjectZ::InGame::Graphics::Resources::ThanosShader));
    ::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader0->FloatParameter->Add(__S(282), 0.0f);
    (::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader1 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteShader>())->__ctor(::ProjectZ::InGame::Graphics::Resources::ThanosShader));
    ::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader1->FloatParameter->Add(__S(282), 0.0f);
    (::ProjectZ::InGame::Graphics::Resources::WindFishShader = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteShader>())->__ctor(content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3089))));
    ::ProjectZ::InGame::Graphics::Resources::WindFishShader->FloatParameter->Add(__S(47), 0.0f);
    ::ProjectZ::InGame::Graphics::Resources::WindFishShader->FloatParameter->Add(__S(1678), 0.0f);
    (::ProjectZ::InGame::Graphics::Resources::ColorShader = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteShader>())->__ctor(content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3090))));
    ::Microsoft::Xna::Framework::Graphics::Effect* damageShader = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3091));
    (::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteShader>())->__ctor(damageShader));
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->FloatParameter->Add(__S(2788), 0.1f);
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->FloatParameter->Add(__S(2789), 0.725f);
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->Vector4Parameter->Add(__S(2790), ::Microsoft::Xna::Framework::Vector4(1.0f, 0.71f, 0.192f, 1.0f));
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->Vector4Parameter->Add(__S(2791), ::Microsoft::Xna::Framework::Vector4(0.871f, 0.0f, 0.0f, 1.0f));
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->Vector4Parameter->Add(__S(2792), ::Microsoft::Xna::Framework::Vector4(0.0f, 0.0f, 0.0f, 1.0f));
    (::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteShader>())->__ctor(damageShader));
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1->FloatParameter->Add(__S(2788), 0.1f);
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1->FloatParameter->Add(__S(2789), 0.55f);
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1->Vector4Parameter->Add(__S(2790), ::Microsoft::Xna::Framework::Vector4(1.0f, 0.71f, 0.192f, 1.0f));
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1->Vector4Parameter->Add(__S(2791), ::Microsoft::Xna::Framework::Vector4(0.871f, 0.0f, 0.0f, 1.0f));
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1->Vector4Parameter->Add(__S(2792), ::Microsoft::Xna::Framework::Vector4(0.0f, 0.0f, 0.0f, 1.0f));
    ::Microsoft::Xna::Framework::Graphics::Effect* shockShader = content->Load<::Microsoft::Xna::Framework::Graphics::Effect*>(__S(3092));
    (::ProjectZ::InGame::Graphics::Resources::ShockShader0 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteShader>())->__ctor(shockShader));
    ::ProjectZ::InGame::Graphics::Resources::ShockShader0->FloatParameter->Add(__S(2788), 0.0f);
    ::ProjectZ::InGame::Graphics::Resources::ShockShader0->FloatParameter->Add(__S(2789), 0.2675f);
    ::ProjectZ::InGame::Graphics::Resources::ShockShader0->FloatParameter->Add(__S(3093), 0.725f);
    (::ProjectZ::InGame::Graphics::Resources::ShockShader1 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteShader>())->__ctor(shockShader));
    ::ProjectZ::InGame::Graphics::Resources::ShockShader1->FloatParameter->Add(__S(2788), 0.0f);
    ::ProjectZ::InGame::Graphics::Resources::ShockShader1->FloatParameter->Add(__S(2789), 0.35f);
    ::ProjectZ::InGame::Graphics::Resources::ShockShader1->FloatParameter->Add(__S(3093), 0.625f);
    ::Microsoft::Xna::Framework::Graphics::Texture2D::LogTexturePackStats("LoadTextures"); // runtime: texture pack accounting for the boot log
    {
        char l[128];
        std::snprintf(l, sizeof l, "[cn] localized atlas entries=%d redux=%d photos=%d/%d",
                      SpriteAtlasChn ? SpriteAtlasChn->get_Count() : 0,
                      SpriteAtlasChnRedux ? SpriteAtlasChnRedux->get_Count() : 0,
                      SprPhotosChn != nullptr, SprPhotosChnRedux != nullptr);
        ::System::gc::memLogLine(l);
    }
}

auto ::ProjectZ::InGame::Graphics::Resources::AddSoundEffect(::Microsoft::Xna::Framework::Content::ContentManager* content, ::System::String* fileName) -> void {
    ::System::String* wavPath = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSoundEffectMods(), ::System::String::Concat(fileName, __S(3094)));
    if (::ProjectZ::InGame::Things::GameFS::Exists(wavPath))
    {
        ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenRead(wavPath);
        ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
        ::ProjectZ::InGame::Graphics::Resources::SoundEffects->TryAdd(fileName, ::Microsoft::Xna::Framework::Audio::SoundEffect::FromStream(stream));
        return;
    }
    ::Microsoft::Xna::Framework::Audio::SoundEffect* soundEffect = content->Load<::Microsoft::Xna::Framework::Audio::SoundEffect*>(::System::String::Concat(__S(3095), fileName));
    ::ProjectZ::InGame::Graphics::Resources::SoundEffects->TryAdd(fileName, soundEffect);
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadSounds(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    ::System::String* dir = ::ProjectZ::InGame::Things::GameFS::NormalizePath(::System::IO::Path::Combine(content->get_RootDirectory(), __S(375)));
    for (::System::String* file : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumerateFiles(dir, false, ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* name) -> bool
        {
            return name->EndsWith(__S(3096), static_cast<::System::StringComparison>(5));
        }), static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)))))
    {
        ::System::String* name = ::System::IO::Path::GetFileNameWithoutExtension(file);
        ::ProjectZ::InGame::Graphics::Resources::AddSoundEffect(content, name);
    }
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadTexturesFromFolder(::System::String* path, bool recurse) -> void {
    for (::System::String* full : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumerateFiles(path, recurse, ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* name) -> bool
        {
            return (name->EndsWith(__S(58), static_cast<::System::StringComparison>(5)) && (!::ProjectZ::InGame::Graphics::MipChain::IsMipFile(name)));
        }), ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* dir) -> bool
        {
            return ::System::String::Equals(dir, __S(2951), static_cast<::System::StringComparison>(5));
        })))))
    {
#ifdef __3DS__
        // The Chinese fork preloads its own localized art; other languages stay on the base set.
        if (!recurse) {
            const auto lang = ::ProjectZ::InGame::Graphics::Resources::ParseAtlasTags(full).Item1;
            if (lang != ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::English &&
                lang != ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Chinese)
                continue;
        }
#endif
        ::System::String* textureName = ::System::IO::Path::GetFileName(full);
        {
            try
            {
                ::Microsoft::Xna::Framework::Graphics::Texture2D* texture{};
                ::ProjectZ::InGame::Graphics::Resources::LoadTextureInternal(texture, full);
                ::Microsoft::Xna::Framework::Graphics::Texture2D* oldTexture{};
                if ((::ProjectZ::InGame::Graphics::Resources::TextureList->TryGetValue(textureName, oldTexture) && (static_cast<::System::Object*>(oldTexture) != static_cast<::System::Object*>(texture))))
                {
                    ::ProjectZ::InGame::Graphics::HdTexture::InferScale(texture, oldTexture, full);
                    ::ProjectZ::InGame::Graphics::Resources::RepointAtlasEntries(oldTexture, texture);
                    oldTexture->Dispose();
                }
                ::ProjectZ::InGame::Graphics::Resources::TextureList->set_Item(textureName, texture);
            }
            catch (::System::Exception* __ex)
            {
                {
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Graphics::Resources::RepointAtlasEntries(::Microsoft::Xna::Framework::Graphics::Texture2D* oldTexture, ::Microsoft::Xna::Framework::Graphics::Texture2D* newTexture) -> void {
    int32_t scale = ::ProjectZ::InGame::Graphics::HdTexture::GetScale(newTexture);
    ::System::Collections::Generic::List<::System::String*>* keys = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    for (::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* atlas : ::System::iter(*(::ProjectZ::InGame::Graphics::Resources::Atlases->get_Values())))
    {
        keys->Clear();
        for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*> pair : ::System::iter(*(atlas)))
        {
            if (((static_cast<::System::Object*>((pair).get_Value()->Texture) == static_cast<::System::Object*>(oldTexture)) || (static_cast<::System::Object*>((pair).get_Value()->Texture) == static_cast<::System::Object*>(newTexture))))
            {
                keys->Add((pair).get_Key());
            }
        }
        for (::System::String* key : ::System::iter(*(keys)))
        {
            ::ProjectZ::InGame::Graphics::DictAtlasEntry* entry = atlas->get_Item(key);
            if (entry->TexelScale == scale)
            {
                (entry->Texture = newTexture);
            }
            else
            {
                atlas->set_Item(key, (::System::gc_alloc<::ProjectZ::InGame::Graphics::DictAtlasEntry>())->__ctor(newTexture, entry->SourceRectangle, entry->Origin, scale));
            }
        }
    }
}

auto ::ProjectZ::InGame::Graphics::Resources::StripLanguageAndVariantTags(::System::String* fileNameWithoutExtension, bool stripRedux) -> ::System::String* {
    ::System::Array<::System::String*>* parts = fileNameWithoutExtension->Split((char16_t)95, static_cast<::System::StringSplitOptions>(0));
    ::System::Text::StringBuilder* sb = ::System::gc_new<::System::Text::StringBuilder>(fileNameWithoutExtension->get_Length());
    {
        int32_t i = 0;
        for (; (i < parts->get_Length()); (i++))
        {
            ::System::String* part = parts->at(i);
            if (::ProjectZ::InGame::Graphics::Resources::_languageSet->Contains(part))
            {
                continue;
            }
            if ((stripRedux && part->Equals(__S(2948), static_cast<::System::StringComparison>(5))))
            {
                continue;
            }
            if ((sb->get_Length() > 0))
            {
                sb->Append((char16_t)95);
            }
            sb->Append(part);
        }
    }
    return sb->ToString();
}

auto ::ProjectZ::InGame::Graphics::Resources::GetTexture(::System::String* name) -> ::Microsoft::Xna::Framework::Graphics::Texture2D* {
    ::Microsoft::Xna::Framework::Graphics::Texture2D* texture{};
    if (::ProjectZ::InGame::Graphics::Resources::TextureList->TryGetValue(name, texture))
    {
        return texture;
    }
    ::System::String* newName{};
    if ((!::ProjectZ::InGame::Graphics::Resources::_textureFallbackNameCache->TryGetValue(name, newName)))
    {
        ::System::String* stripped = ::ProjectZ::InGame::Graphics::Resources::StripLanguageAndVariantTags(::System::IO::Path::GetFileNameWithoutExtension(name), false);
        (newName = ::System::String::Concat(stripped, ::System::IO::Path::GetExtension(name)));
        ::ProjectZ::InGame::Graphics::Resources::_textureFallbackNameCache->set_Item(name, newName);
    }
    return (::ProjectZ::InGame::Graphics::Resources::TextureList->TryGetValue(newName, texture) ? texture : static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(nullptr));
}

auto ::ProjectZ::InGame::Graphics::Resources::FindAtlasFile(::System::String* textureName) -> ::System::String* {
    (textureName = ::ProjectZ::InGame::Things::GameFS::NormalizePath(textureName));
    ::System::String* cached{};
    if (::ProjectZ::InGame::Graphics::Resources::_atlasPathCache->TryGetValue(textureName, cached))
    {
        return cached;
    }
    ::System::String* basePath = textureName->Replace(__S(58), __S(0), static_cast<::System::StringComparison>(5));
    ::System::String* fullAtlas = ::System::String::Concat(basePath, __S(3097));
    if (::ProjectZ::InGame::Things::GameFS::Exists(fullAtlas))
    {
        return ([&]() { auto __v = fullAtlas; ::ProjectZ::InGame::Graphics::Resources::_atlasPathCache->set_Item(textureName, __v); return __v; }());
    }
    ::System::String* stripped = ::ProjectZ::InGame::Graphics::Resources::StripLanguageAndVariantTags(::System::IO::Path::GetFileNameWithoutExtension(textureName), true);
    ::System::String* fallbackName = ::System::String::Concat(stripped, __S(3097));
    ::System::String* fallbackPath = ::ProjectZ::InGame::Things::GameFS::NormalizePath(::System::IO::Path::Combine(([&]() -> ::System::String* { auto __t1 = ::System::IO::Path::GetDirectoryName(textureName); return __t1 != nullptr ? (::System::String*)__t1 : __S(0); }()), fallbackName));
    if (::ProjectZ::InGame::Things::GameFS::Exists(fallbackPath))
    {
        return ([&]() { auto __v = fallbackPath; ::ProjectZ::InGame::Graphics::Resources::_atlasPathCache->set_Item(textureName, __v); return __v; }());
    }
    return ([&]() { auto __v = static_cast<::System::String*>(nullptr); ::ProjectZ::InGame::Graphics::Resources::_atlasPathCache->set_Item(textureName, __v); return __v; }());
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadContentTextureWithAtlas(::Microsoft::Xna::Framework::Content::ContentManager* content, ::System::String* filePath) -> void {
    ::Microsoft::Xna::Framework::Graphics::Texture2D* texture = content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(filePath);
    ::System::String* atlasFileName = ::ProjectZ::InGame::Graphics::Resources::FindAtlasFile(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, filePath));
    if (::System::String::op_Equality(atlasFileName, static_cast<::System::String*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::LoadSourceDictionary(texture, atlasFileName, ::ProjectZ::InGame::Graphics::Resources::SpriteAtlas);
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadTexture(::Microsoft::Xna::Framework::Graphics::Texture2D*& texture, ::System::String* assetPath) -> void {
    ::ProjectZ::InGame::Graphics::Resources::LoadTextureInternal(texture, assetPath);
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadTextureInternal(::Microsoft::Xna::Framework::Graphics::Texture2D*& texture, ::System::String* assetPath) -> bool {
    (assetPath = ::ProjectZ::InGame::Things::GameFS::NormalizePath(assetPath));
    (texture = ::ProjectZ::InGame::Graphics::MipChain::TryLoad(assetPath));
    if ((static_cast<::System::Object*>(texture) == static_cast<::System::Object*>(nullptr)))
    {
        {
            ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenReadAny(assetPath);
            ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
            {
                (texture = ::Microsoft::Xna::Framework::Graphics::Texture2D::FromStreamCached(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), stream, assetPath)); // runtime: texture pack fast path, falls back to FromStream
            }
        }
    }
    ::System::String* atlasFileName = ::ProjectZ::InGame::Graphics::Resources::FindAtlasFile(assetPath);
    if (::System::String::op_Equality(atlasFileName, static_cast<::System::String*>(nullptr)))
    {
        return false;
    }
    ::ProjectZ::InGame::Graphics::Resources_AtlasLanguage lang{};
    ::ProjectZ::InGame::Graphics::Resources_AtlasVariant variant{};
    ([&]() { auto __t1 = ::ProjectZ::InGame::Graphics::Resources::ParseAtlasTags(assetPath); lang = __t1.Item1; variant = __t1.Item2; }());
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* atlasDesignation{};
    if ((!::ProjectZ::InGame::Graphics::Resources::Atlases->TryGetValue(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(lang, variant)), atlasDesignation)))
    {
        throw static_cast<::System::Exception*>(::System::gc_new<::System::InvalidOperationException>(::System::String::Concat({__S(3098), ::System::ToStr(lang), __S(379), ::System::ToStr(variant)})));
    }
    return (::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::LoadSourceDictionary(texture, atlasFileName, atlasDesignation) > 0);
}

auto ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(::System::String* id) -> ::Microsoft::Xna::Framework::Rectangle {
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* entry{};
    return (::ProjectZ::InGame::Graphics::Resources::SpriteAtlas->TryGetValue(id, entry) ? entry->SourceRectangle : ::Microsoft::Xna::Framework::Rectangle::get_Empty());
}

// [cn] Sprites that ship in a Chinese atlas (ui/photo art) win; everything else falls back to the
// base atlas, so icons that only exist in English never disappear.
auto ::ProjectZ::InGame::Graphics::Resources::GetSpriteInternal(::System::String* id, bool variation) -> ::ProjectZ::InGame::Graphics::DictAtlasEntry* {
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = nullptr;
    auto* chinese = variation ? SpriteAtlasChnRedux : SpriteAtlasChn;
    if (chinese && chinese->TryGetValue(id, sprite) && sprite && sprite->Texture && !sprite->Texture->disposed) return sprite;
    if (variation && SpriteAtlasRedux->TryGetValue(id, sprite) && sprite && sprite->Texture && !sprite->Texture->disposed) return sprite;
    if (SpriteAtlas->TryGetValue(id, sprite) && sprite && sprite->Texture && !sprite->Texture->disposed) return sprite;
    return nullptr;
}

auto ::ProjectZ::InGame::Graphics::Resources::GetSprite(::System::String* id) -> ::ProjectZ::InGame::Graphics::DictAtlasEntry* {
    return ::ProjectZ::InGame::Graphics::Resources::GetSpriteInternal(id, ::ProjectZ::InGame::Things::GameSettings::Uncensored);
}

auto ::ProjectZ::InGame::Graphics::Resources::GetPhotoSprite(::System::String* id) -> ::ProjectZ::InGame::Graphics::DictAtlasEntry* {
    return ::ProjectZ::InGame::Graphics::Resources::GetSpriteInternal(id, ::ProjectZ::InGame::Things::GameSettings::PhotosColor);
}

auto ::ProjectZ::InGame::Graphics::Resources::LoadTilesetSizes() -> void {
    ::System::String* fileName = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(374), __S(2994), __S(3099));
    if ((!::ProjectZ::InGame::Things::GameFS::Exists(fileName)))
    {
        return;
    }
    for (::System::String* line : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::ReadAllLines(fileName))))
    {
        if ((::System::String::IsNullOrWhiteSpace(line) || line->StartsWith(__S(365))))
        {
            continue;
        }
        ::System::Array<::System::String*>* split = line->Split((char16_t)58, 2, static_cast<::System::StringSplitOptions>(2));
        int32_t value{};
        if (((split->get_Length() == 2) && ::System::Prim<int32_t>::TryParse(split->at(1), value)))
        {
            ::ProjectZ::InGame::Graphics::Resources::TilesetSizes->set_Item(split->at(0), value);
        }
    }
}

auto ::ProjectZ::InGame::Graphics::Resources::RefreshDynamicResources() -> void {
    // Do not alias or dispose the base textures during a text language refresh.
    ::ProjectZ::Game1::GameManager->InGameOverlay->RefreshPhotoOverlay();
    ::ProjectZ::Game1::ScreenManager->Intro->RefreshIntroResources();
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::RefreshImagesUI();
}

auto ::ProjectZ::InGame::Graphics::Resources::get_GameFont() -> ::Microsoft::Xna::Framework::Graphics::SpriteFont* {
    return ([&]() -> ::Microsoft::Xna::Framework::Graphics::SpriteFont* {  auto __t1 = ::System::ValueTuple<bool, bool>(::ProjectZ::InGame::Things::GameSettings::VarWidthFont, ::ProjectZ::InGame::Things::GameSettings::Uncensored); {  if (((__t1).Item1 == true) && ((__t1).Item2 == true)) return ::ProjectZ::InGame::Graphics::Resources::smallFont_vwf_redux; } {  if (((__t1).Item1 == true) && ((__t1).Item2 == false)) return ::ProjectZ::InGame::Graphics::Resources::smallFont_vwf; } {  if (((__t1).Item1 == false) && ((__t1).Item2 == true)) return ::ProjectZ::InGame::Graphics::Resources::smallFont_redux; } {  if (((__t1).Item1 == false) && ((__t1).Item2 == false)) return ::ProjectZ::InGame::Graphics::Resources::smallFont; } return ::System::switch_fail<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(); }());
}

auto ::ProjectZ::InGame::Graphics::Resources::get_ChinaFont() -> ::MonoGame::Extended::BitmapFonts::BitmapFont* {
    return (::ProjectZ::InGame::Things::GameSettings::Uncensored ? ::ProjectZ::InGame::Graphics::Resources::smallFont_chn_redux : ::ProjectZ::InGame::Graphics::Resources::smallFont_chn);
}

auto ::ProjectZ::InGame::Graphics::Resources::get_SprObjects() -> ::Microsoft::Xna::Framework::Graphics::Texture2D* {
    return SprObjectsEng;
}

auto ::ProjectZ::InGame::Graphics::Resources::get_SprMiniMap() -> ::Microsoft::Xna::Framework::Graphics::Texture2D* {
    return SprMiniMapEng;
}

auto ::ProjectZ::InGame::Graphics::Resources::get_SprItem() -> ::Microsoft::Xna::Framework::Graphics::Texture2D* {
    return ::ProjectZ::InGame::Things::GameSettings::Uncensored && SprItemEngRedux ? SprItemEngRedux : SprItemEng;
}

// ---- GameManager.cs
auto ::ProjectZ::InGame::Things::GameManager::__ctor() -> ::ProjectZ::InGame::Things::GameManager* {
    this->MapManager = (::System::gc_alloc<::ProjectZ::InGame::Map::MapManager>())->__ctor();
    this->InGameOverlay = (::System::gc_alloc<::ProjectZ::InGame::Overlay::OverlayManager>())->__ctor();
    this->SaveManager = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::SaveManager>())->__ctor();
    this->ItemManager = (::System::gc_alloc<::ProjectZ::InGame::Things::ItemManager>())->__ctor();
    this->Equipment = ::System::Array<::ProjectZ::InGame::Things::GameItemCollected*>::New(12);
    this->CollectedItems = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Things::GameItemCollected*>>();
    this->DungeonMaps = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Things::GameManager_MiniMap*>>();
    this->GameSystems = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::Type*, ::ProjectZ::InGame::GameSystems::GameSystem*>>();
    this->MapDiscoveryFog = (::System::gc_alloc<::ProjectZ::InGame::Map::DiscoveryFog>())->__ctor();
    this->ThiefState = false;
    this->RealSaveName = __S(385);
    this->TotalPlaytime = 0.0f;
    this->CurrentSessionPlaytime = 0.0f;
    this->SaveFileVersion = __S(386);
    this->MaxHearts = 3;
    this->CurrentHealth = 12;
    this->OcarinaSongs = ::System::Array<int32_t>::New(3);
    this->SelectedOcarinaSong = -1;
    this->_dialogPaths = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::DialogPath*>*>>();
    this->_dialogPathQueue = ::System::gc_new<::System::Collections::Generic::Queue<::System::String*>>();
    this->_helperText = ::System::Array<::System::String*>::Of({__S(102), __S(98), __S(101), __S(99), __S(100), __S(115), __S(387), __S(388), __S(389), __S(118), __S(119), __S(390), __S(391), __S(392), __S(393), __S(394), __S(395), __S(396)});
    this->get__audioManager()->ResetMusic();
    this->GameSystems->Add(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(), static_cast<::ProjectZ::InGame::GameSystems::GameSystem*>((::System::gc_alloc<::ProjectZ::InGame::GameSystems::MapTransitionSystem>())->__ctor(this->MapManager)));
    this->GameSystems->Add(::System::TypeOf<::ProjectZ::InGame::GameSystems::GameOverSystem>(), static_cast<::ProjectZ::InGame::GameSystems::GameSystem*>((::System::gc_alloc<::ProjectZ::InGame::GameSystems::GameOverSystem>())->__ctor()));
    this->GameSystems->Add(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapShowSystem>(), static_cast<::ProjectZ::InGame::GameSystems::GameSystem*>((::System::gc_alloc<::ProjectZ::InGame::GameSystems::MapShowSystem>())->__ctor()));
    return this;
}

auto ::ProjectZ::InGame::Things::GameManager::Load(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::Load();
    this->InGameOverlay->Load(content);
    this->MapManager->Load();
    this->ItemManager->Load();
    ::ProjectZ::InGame::SaveLoad::DialogPathLoader::LoadScripts_s_DictionarysListDialogPath(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(416)), this->_dialogPaths);
    ::System::String* modScript = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(416));
    if (::ProjectZ::InGame::Things::GameFS::Exists(modScript))
    {
        ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(::ProjectZ::InGame::Things::GameFS::OpenRead(modScript));
        ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
        ::ProjectZ::InGame::SaveLoad::DialogPathLoader::LoadScripts_StreamReader_DictionarysListDialogPath_b(reader, this->_dialogPaths, true);
    }
}

auto ::ProjectZ::InGame::Things::GameManager::OnLoad() -> void {
    this->InGameOverlay->OnLoad();
    (this->_currentDialogPath = static_cast<::ProjectZ::InGame::Overlay::DialogPath*>(nullptr));
    this->_dialogPathQueue->Clear();
    this->get__audioManager()->ResetMusic();
    for (::System::Collections::Generic::KeyValuePair<::System::Type*, ::ProjectZ::InGame::GameSystems::GameSystem*> gameSystem : ::System::iter(*(this->GameSystems)))
    {
        (gameSystem).get_Value()->OnLoad();
    }
    this->MapDiscoveryFog->OnLoad();
    { auto __t1 = ::ProjectZ::Game1::GameManager; if (__t1 != nullptr) { __t1->UpdateRenderTargets(); } };
    { auto __t2 = ::ProjectZ::Game1::Instance; if (__t2 != nullptr) { __t2->ForceRecalculateScaling(); } };
    this->UpdateRenderTargets();
}

auto ::ProjectZ::InGame::Things::GameManager::UpdateGame() -> void {
    this->InGameOverlay->Update();
    this->get__audioManager()->UpdateSoundEffects();
    this->get__audioManager()->UpdateMusic();
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::Update();
    if ((::ProjectZ::Game1::UpdateGame || ::ProjectZ::Game1::ForceDialogUpdate))
    {
        this->UpdateDialog();
        (::ProjectZ::Game1::ForceDialogUpdate = false);
    }
    if ((::ProjectZ::Game1::UpdateGame && (::ProjectZ::Game1::TotalGameTime > ::ProjectZ::Game1::FreezeTime)))
    {
        (this->CurrentSessionPlaytime += ((::ProjectZ::Game1::DeltaTime / 1000.0f) / 60.0f));
        for (::System::Collections::Generic::KeyValuePair<::System::Type*, ::ProjectZ::InGame::GameSystems::GameSystem*> gameSystem : ::System::iter(*(this->GameSystems)))
        {
            (gameSystem).get_Value()->Update();
        }
        this->MapDiscoveryFog->Update();
        if (::ProjectZ::Game1::UpdateGame)
        {
            this->MapManager->Update(false);
        }
    }
    else
    {
        if (this->InGameOverlay->UpdateCameraAndAnimation())
        {
            this->MapManager->Update(true);
            this->MapManager->UpdateAnimation();
        }
        else
        {
            this->MapManager->CurrentMap->Objects->UpdateFreezePersistObjects();
            if (::ProjectZ::InGame::Map::Camera::SnapCameraOnce)
            {
                this->MapManager->UpdateCameraOnly();
            }
        }
    }
    if (::ProjectZ::Game1::UpdateGame)
    {
        this->UpdateShake();
    }
}

auto ::ProjectZ::InGame::Things::GameManager::DrawGame(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    { PROFZ(5);
#ifdef __3DS__
    // 3DS: the projected shadow pass is skipped. It needs the FullShadowEffect vertex shader
    // (not implemented by the runtime, so its quads were drawn untransformed into the shadow
    // target) and costs three target clears plus two blur copies per frame.
    if (false)
#else
    if (((::ProjectZ::InGame::Things::GameSettings::EnableShadows && this->MapManager->CurrentMap->UseShadows) && (!this->UseShockEffect)))
#endif
    {
        if ((static_cast<::System::Object*>(this->_shadowRenderTarget) == static_cast<::System::Object*>(nullptr)))
        {
            return;
        }
        this->RenderShadows(spriteBatch);
        ::ProjectZ::InGame::Graphics::Resources::BlurEffectH->get_Parameters()->get_Item(__S(417))->SetValue((1.0f / static_cast<float>(this->_shadowRenderTarget->get_Width())));
        ::ProjectZ::InGame::Graphics::Resources::BlurEffectV->get_Parameters()->get_Item(__S(418))->SetValue((1.0f / static_cast<float>(this->_shadowRenderTarget->get_Height())));
        ::ProjectZ::InGame::Graphics::Resources::BlurEffectH->get_Parameters()->get_Item(__S(419))->SetValue(0.35f);
        ::ProjectZ::InGame::Graphics::Resources::BlurEffectH->get_Parameters()->get_Item(__S(420))->SetValue(0.15f);
        ::ProjectZ::InGame::Graphics::Resources::BlurEffectV->get_Parameters()->get_Item(__S(419))->SetValue(0.35f);
        ::ProjectZ::InGame::Graphics::Resources::BlurEffectV->get_Parameters()->get_Item(__S(420))->SetValue(0.15f);
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(this->_shadowRenderTargetBlur);
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::BlurEffectV, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>{});
        spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_shadowRenderTarget), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Color::get_White());
        spriteBatch->End();
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(this->_shadowRenderTarget);
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::BlurEffectH, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>{});
        spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_shadowRenderTargetBlur), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Color::get_White());
        spriteBatch->End();
        (this->MapManager->CurrentMap->Objects->ShadowTexture = static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_shadowRenderTarget));
    }
    }
    this->ChangeRenderTarget();
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Black());
    this->MapManager->Draw(spriteBatch);
    if (this->UseShockEffect)
    {
        if ((!::ProjectZ::InGame::Things::GameSettings::EpilepsySafe))
        {
            this->ChangeRenderTarget();
            ::ProjectZ::InGame::Graphics::SpriteShader* usedShader = (this->MapManager->CurrentMap->UseLight ? ::ProjectZ::InGame::Graphics::Resources::ShockShader1 : ::ProjectZ::InGame::Graphics::Resources::ShockShader0);
            ::ProjectZ::InGame::Map::ObjectManager::SetSpriteShader(usedShader);
            spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), usedShader->Effect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
            spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_inactiveRenderTarget1), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Color::get_White());
            spriteBatch->End();
        }
    }
#ifdef __3DS__
    // 3DS: the light map is only used by LightShader, which the runtime does not implement:
    // the pass rendered the lights into a target and then copied the unlit image unchanged.
    if (false)
#else
    if ((this->MapManager->CurrentMap->UseLight && (!this->UseShockEffect)))
#endif
    {
        PROFZ(10);
        this->ChangeRenderTarget();
        this->MapManager->DrawLight(spriteBatch);
        this->ChangeRenderTarget();
        (this->_lightRenderTarget = this->_inactiveRenderTarget1);
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Black());
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(421))->SetValue(static_cast<::Microsoft::Xna::Framework::Graphics::Texture*>(this->_lightRenderTarget));
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(422))->SetValue(this->MapManager->CurrentMap->LightState);
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(423))->SetValue(0);
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(11))->SetValue(this->_lightRenderTarget->get_Width());
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(12))->SetValue(this->_lightRenderTarget->get_Height());
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::LightShader, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
        spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_inactiveRenderTarget2), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Color::get_White());
        spriteBatch->End();
    }
    { PROFZ(11);
    this->MapDiscoveryFog->Draw(spriteBatch);
    for (::System::Collections::Generic::KeyValuePair<::System::Type*, ::ProjectZ::InGame::GameSystems::GameSystem*> gameSystem : ::System::iter(*(this->GameSystems)))
    {
        (gameSystem).get_Value()->Draw(spriteBatch);
    }
    if ((((this->MapManager->CurrentMap->UseLight && (!this->UseShockEffect)) && (this->DrawPlayerOnTopPercentage > 0.0f)) && (static_cast<::System::Object*>(this->_lightRenderTarget) != static_cast<::System::Object*>(nullptr))))
    {
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(421))->SetValue(static_cast<::Microsoft::Xna::Framework::Graphics::Texture*>(this->_lightRenderTarget));
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(422))->SetValue(this->DrawPlayerOnTopPercentage);
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(423))->SetValue(1);
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(11))->SetValue(this->_lightRenderTarget->get_Width());
        ::ProjectZ::InGame::Graphics::Resources::LightShader->get_Parameters()->get_Item(__S(12))->SetValue(this->_lightRenderTarget->get_Height());
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::LightShader, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
        this->get_Link()->DrawTransition(spriteBatch);
        spriteBatch->End();
    }
    else
    {
        if ((this->DrawPlayerOnTopPercentage > 0.0f))
        {
            spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
            this->get_Link()->DrawTransition(spriteBatch);
            spriteBatch->End();
        }
    }
    }
    PROFZ(12);
    this->ChangeRenderTarget();
#ifdef __3DS__
    // 3DS: Game1::Draw presents on the back buffer directly (see there).
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
    if ((static_cast<::System::Object*>(this->_inactiveRenderTarget1) != static_cast<::System::Object*>(nullptr)))
    {
        ::Microsoft::Xna::Framework::Graphics::Viewport bbvp = ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_Viewport();
        spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_inactiveRenderTarget1), ::Microsoft::Xna::Framework::Rectangle(0, 0, (bbvp).get_Width(), (bbvp).get_Height()), ::Microsoft::Xna::Framework::Color::get_White());
    }
#else
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(::ProjectZ::Game1::MainRenderTarget);
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
    if ((static_cast<::System::Object*>(this->_inactiveRenderTarget1) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_inactiveRenderTarget1), ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::Game1::MainRenderTarget->get_Width(), ::ProjectZ::Game1::MainRenderTarget->get_Height()), ::Microsoft::Xna::Framework::Color::get_White());
    }
#endif
    ::ProjectZ::InGame::Map::MapManager::Camera->Draw(spriteBatch);
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Things::GameManager::StartDialogPath(::System::String* dialogKey) -> void {
    this->set_CurrentDialogKey(dialogKey);
    this->_dialogPathQueue->Enqueue(dialogKey);
}

auto ::ProjectZ::InGame::Things::GameManager::AddFirstDialogPath(::System::String* dialogKey) -> void {
    ::System::Array<::System::String*>* items = this->_dialogPathQueue->ToArray();
    this->_dialogPathQueue->Clear();
    this->_dialogPathQueue->Enqueue(dialogKey);
    for (::System::String* item : ::System::iter(*(items)))
    {
        this->_dialogPathQueue->Enqueue(item);
    }
}

auto ::ProjectZ::InGame::Things::GameManager::StartDialog(::System::String* dialogKey) -> void {
    if ((::ProjectZ::InGame::Things::GameSettings::NoHelperText && ::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(this->_helperText), dialogKey)))
    {
        return;
    }
    this->InGameOverlay->TextboxOverlay->StartDialog(::ProjectZ::Game1::LanguageManager->GetString(dialogKey, __S(38), false, false));
}

auto ::ProjectZ::InGame::Things::GameManager::DialogPathMatches(::ProjectZ::InGame::Overlay::DialogPath* path) -> bool {
    ::System::String* value = ([&]() -> ::System::String* { auto __t1 = this->SaveManager->GetString_s(path->VariableKey); return __t1 != nullptr ? (::System::String*)__t1 : ::System::Prim<int32_t>::ToString(this->SaveManager->GetInt_s_i(path->VariableKey, 0)); }());
    if (::System::String::op_Equality(value, path->Condition))
    {
        return true;
    }
    if (path->Condition->Contains((char16_t)45))
    {
        ::System::Array<::System::String*>* split = path->Condition->Split((char16_t)45, static_cast<::System::StringSplitOptions>(0));
        int32_t min_{};
        int32_t max_{};
        int32_t intValue{};
        if (((((split->get_Length() == 2) && ::System::Prim<int32_t>::TryParse(split->at(0), min_)) && ::System::Prim<int32_t>::TryParse(split->at(1), max_)) && ::System::Prim<int32_t>::TryParse(value, intValue)))
        {
            return ((intValue >= min_) && (intValue <= max_));
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Things::GameManager::RunDialog(::System::String* dialogKey) -> void {
    ::ProjectZ::InGame::Overlay::DialogPath* dialogPath = static_cast<::ProjectZ::InGame::Overlay::DialogPath*>(nullptr);
    if ((!::System::String::op_Equality(dialogKey, static_cast<::System::String*>(nullptr)) && this->_dialogPaths->ContainsKey(dialogKey)))
    {
        ::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::DialogPath*>* paths = this->_dialogPaths->get_Item(dialogKey);
        {
            int32_t i = 0;
            for (; (i < paths->get_Count()); (i++))
            {
                if (this->DialogPathMatches(paths->get_Item(i)))
                {
                    (dialogPath = paths->get_Item(i));
                    break;
                }
            }
        }
    }
    if (((static_cast<::System::Object*>(dialogPath) == static_cast<::System::Object*>(nullptr)) && (!this->InGameOverlay->TextboxOverlay->IsOpen)))
    {
        if ((::ProjectZ::InGame::Things::GameSettings::NoHelperText && ::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(this->_helperText), dialogKey)))
        {
            return;
        }
        ::System::String* stateString = static_cast<::System::String*>(nullptr);
        if (!::System::String::op_Equality(dialogKey, static_cast<::System::String*>(nullptr)))
        {
            (stateString = this->SaveManager->GetString_s(dialogKey));
        }
        this->InGameOverlay->TextboxOverlay->StartDialog(::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(dialogKey, (!::System::String::op_Equality(stateString, static_cast<::System::String*>(nullptr)) ? ::System::String::Concat(__S(97), stateString) : __S(0))), __S(38), false, false));
    }
    while ((static_cast<::System::Object*>(dialogPath) != static_cast<::System::Object*>(nullptr)))
    {
        bool breakLoop = true;
        int32_t dialogPathState = 0;
        if ((static_cast<::System::Object*>(dialogPath) != static_cast<::System::Object*>(nullptr)))
        {
            while (((dialogPath->Action->get_Count() > dialogPathState) && dialogPath->Action->get_Item(dialogPathState)->Execute()))
            {
                (dialogPathState++);
                if ((dialogPath->Action->get_Count() > dialogPathState))
                {
                    dialogPath->Action->get_Item(dialogPathState)->Init();
                }
            }
            if ((dialogPath->Action->get_Count() == 0))
            {
                (breakLoop = false);
            }
            if ((dialogPath->Action->get_Count() <= dialogPathState))
            {
                (breakLoop = false);
                (dialogPath = static_cast<::ProjectZ::InGame::Overlay::DialogPath*>(nullptr));
            }
        }
        if (breakLoop)
        {
            break;
        }
    }
}

auto ::ProjectZ::InGame::Things::GameManager::DialogIsRunning() -> bool {
    return ((static_cast<::System::Object*>(this->_currentDialogPath) != static_cast<::System::Object*>(nullptr)) || (this->_dialogPathQueue->get_Count() > 0));
}

auto ::ProjectZ::InGame::Things::GameManager::FinalDialogAction() -> bool {
    return false;
}

auto ::ProjectZ::InGame::Things::GameManager::UpdateDialog() -> void {
    while (((static_cast<::System::Object*>(this->_currentDialogPath) != static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->_dialogPathQueue) != static_cast<::System::Object*>(nullptr))))
    {
        bool breakLoop = true;
        if (((this->_dialogPathQueue->get_Count() > 0) && (static_cast<::System::Object*>(this->_currentDialogPath) == static_cast<::System::Object*>(nullptr))))
        {
            (this->_currentDialogPath = this->DequeueDialogPath());
            (this->_currentDialogPathState = 0);
            if (((static_cast<::System::Object*>(this->_currentDialogPath) != static_cast<::System::Object*>(nullptr)) && (this->_currentDialogPath->Action->get_Count() > this->_currentDialogPathState)))
            {
                this->_currentDialogPath->Action->get_Item(this->_currentDialogPathState)->Init();
            }
        }
        if ((static_cast<::System::Object*>(this->_currentDialogPath) != static_cast<::System::Object*>(nullptr)))
        {
            while (((this->_currentDialogPath->Action->get_Count() > this->_currentDialogPathState) && this->_currentDialogPath->Action->get_Item(this->_currentDialogPathState)->Execute()))
            {
                (this->_currentDialogPathState++);
                if ((this->_currentDialogPath->Action->get_Count() > this->_currentDialogPathState))
                {
                    this->_currentDialogPath->Action->get_Item(this->_currentDialogPathState)->Init();
                }
            }
            if ((this->_currentDialogPath->Action->get_Count() == 0))
            {
                (breakLoop = false);
            }
            if ((this->_currentDialogPath->Action->get_Count() <= this->_currentDialogPathState))
            {
                (breakLoop = false);
                (this->_currentDialogPath = static_cast<::ProjectZ::InGame::Overlay::DialogPath*>(nullptr));
            }
        }
        if (breakLoop)
        {
            break;
        }
    }
}

auto ::ProjectZ::InGame::Things::GameManager::DequeueDialogPath() -> ::ProjectZ::InGame::Overlay::DialogPath* {
    (this->InGameOverlay->TextboxOverlay->UpdateObjects = false);
    ::System::String* dialogKey = this->_dialogPathQueue->Peek();
    if ((!::System::String::op_Equality(dialogKey, static_cast<::System::String*>(nullptr)) && this->_dialogPaths->ContainsKey(dialogKey)))
    {
        ::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::DialogPath*>* paths = this->_dialogPaths->get_Item(dialogKey);
        {
            int32_t i = 0;
            for (; (i < paths->get_Count()); (i++))
            {
                if (this->DialogPathMatches(paths->get_Item(i)))
                {
                    this->_dialogPathQueue->Dequeue();
                    return paths->get_Item(i);
                }
            }
        }
    }
    if ((!this->InGameOverlay->TextboxOverlay->IsOpen))
    {
        this->_dialogPathQueue->Dequeue();
        ::System::String* stateString = static_cast<::System::String*>(nullptr);
        if (!::System::String::op_Equality(dialogKey, static_cast<::System::String*>(nullptr)))
        {
            (stateString = this->SaveManager->GetString_s(dialogKey));
        }
        if ((::ProjectZ::InGame::Things::GameSettings::NoHelperText && ::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(this->_helperText), dialogKey)))
        {
            return static_cast<::ProjectZ::InGame::Overlay::DialogPath*>(nullptr);
        }
        this->InGameOverlay->TextboxOverlay->StartDialog(::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(dialogKey, (!::System::String::op_Equality(stateString, static_cast<::System::String*>(nullptr)) ? ::System::String::Concat(__S(97), stateString) : __S(0))), __S(38), false, false));
    }
    return static_cast<::ProjectZ::InGame::Overlay::DialogPath*>(nullptr);
}

auto ::ProjectZ::InGame::Things::GameManager::RenderShadows(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (((static_cast<::System::Object*>(this->_shadowRenderTarget) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->_shadowRenderTargetBlur) == static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    {
        try
        {
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(this->_shadowRenderTarget);
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->set_DepthStencilState(::Microsoft::Xna::Framework::Graphics::DepthStencilState::Default);
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_SamplerStates()->set_Item(0, ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp);
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->set_BlendState(::Microsoft::Xna::Framework::Graphics::BlendState::NonPremultiplied);
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->set_RasterizerState(::Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone);
            this->MapManager->CurrentMap->Objects->DrawShadow(spriteBatch);
        }
        catch (::System::Exception* ex)
        {
            {
                ::System::Diagnostics::Debug::WriteLine(::System::String::Concat(__S(424), ::System::ToStr(ex)));
                {
                    try
                    {
                        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
                    }
                    catch (...)
                    {
                        {
                        }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Things::GameManager::ChangeRenderTarget() -> void {
    if ((((static_cast<::System::Object*>(this->_activeRenderTarget) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->_inactiveRenderTarget1) == static_cast<::System::Object*>(nullptr))) || (static_cast<::System::Object*>(this->_inactiveRenderTarget2) == static_cast<::System::Object*>(nullptr))))
    {
        this->UpdateRenderTargets();
        if ((((static_cast<::System::Object*>(this->_activeRenderTarget) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->_inactiveRenderTarget1) == static_cast<::System::Object*>(nullptr))) || (static_cast<::System::Object*>(this->_inactiveRenderTarget2) == static_cast<::System::Object*>(nullptr))))
        {
            {
                try
                {
                    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
                }
                catch (...)
                {
                    {
                    }
                }
            }
            return;
        }
    }
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* tempActiveRt = this->_activeRenderTarget;
    (this->_activeRenderTarget = this->_inactiveRenderTarget2);
    (this->_inactiveRenderTarget2 = this->_inactiveRenderTarget1);
    (this->_inactiveRenderTarget1 = tempActiveRt);
    this->SetActiveRenderTarget();
}

auto ::ProjectZ::InGame::Things::GameManager::SetActiveRenderTarget() -> void {
    if ((static_cast<::System::Object*>(this->_activeRenderTarget) == static_cast<::System::Object*>(nullptr)))
    {
        this->UpdateRenderTargets();
        if ((static_cast<::System::Object*>(this->_activeRenderTarget) == static_cast<::System::Object*>(nullptr)))
        {
            {
                try
                {
                    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
                }
                catch (...)
                {
                    {
                    }
                }
            }
            return;
        }
    }
    {
        try
        {
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(this->_activeRenderTarget);
        }
        catch (::System::Exception* ex)
        {
            {
                ::System::Diagnostics::Debug::WriteLine(::System::String::Concat(__S(425), ::System::ToStr(ex)));
                {
                    try
                    {
                        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
                    }
                    catch (...)
                    {
                        {
                        }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Things::GameManager::DisposeRenderTargets(bool disposeOverlay) -> void {
    {
        try
        {
            if (disposeOverlay)
            {
                { auto __t1 = this->InGameOverlay; if (__t1 != nullptr) { __t1->DisposeRenderTargets(); } };
            }
            { auto __t2 = this->_activeRenderTarget; if (__t2 != nullptr) { __t2->Dispose(); } };
            (this->_activeRenderTarget = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
            { auto __t3 = this->_inactiveRenderTarget1; if (__t3 != nullptr) { __t3->Dispose(); } };
            (this->_inactiveRenderTarget1 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
            { auto __t4 = this->_inactiveRenderTarget2; if (__t4 != nullptr) { __t4->Dispose(); } };
            (this->_inactiveRenderTarget2 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
            { auto __t5 = this->_lightRenderTarget; if (__t5 != nullptr) { __t5->Dispose(); } };
            (this->_lightRenderTarget = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
            { auto __t6 = this->_shadowRenderTarget; if (__t6 != nullptr) { __t6->Dispose(); } };
            (this->_shadowRenderTarget = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
            { auto __t7 = this->_shadowRenderTargetBlur; if (__t7 != nullptr) { __t7->Dispose(); } };
            (this->_shadowRenderTargetBlur = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
            { auto __t8 = this->TempRT0; if (__t8 != nullptr) { __t8->Dispose(); } };
            (this->TempRT0 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
            { auto __t9 = this->TempRT1; if (__t9 != nullptr) { __t9->Dispose(); } };
            (this->TempRT1 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
            { auto __t10 = this->TempRT2; if (__t10 != nullptr) { __t10->Dispose(); } };
            (this->TempRT2 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::Things::GameManager::GetLastRenderTarget() -> ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* {
    return this->_inactiveRenderTarget1;
}

auto ::ProjectZ::InGame::Things::GameManager::DrawTop(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->InGameOverlay->Draw(spriteBatch);
}

auto ::ProjectZ::InGame::Things::GameManager::DrawRenderTarget(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->InGameOverlay->DrawRenderTarget(spriteBatch);
}

auto ::ProjectZ::InGame::Things::GameManager::SetGameScale(float scale) -> void {
    (this->_scaleMultiplier = (::System::MathF::Ceiling(scale) / scale));
    this->UpdateRenderTargets();
}

auto ::ProjectZ::InGame::Things::GameManager::OnResize() -> void {
    this->InGameOverlay->ResolutionChanged();
    (::ProjectZ::Game1::RenderWidth = static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowWidth) * this->_scaleMultiplier)));
    (::ProjectZ::Game1::RenderHeight = static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowHeight) * this->_scaleMultiplier)));
    this->UpdateRenderTargets();
    if ((static_cast<::System::Object*>(this->_activeRenderTarget) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::InGame::Map::MapManager::Camera->SetBounds(this->_activeRenderTarget->get_Width(), this->_activeRenderTarget->get_Height());
    }
    else
    {
        ::Microsoft::Xna::Framework::Graphics::Viewport viewport = ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_Viewport();
        ::ProjectZ::InGame::Map::MapManager::Camera->SetBounds((viewport).get_Width(), (viewport).get_Height());
    }
    ::ProjectZ::InGame::Map::MapManager::Camera->ForceUpdate(this->MapManager->GetCameraTarget());
}

auto ::ProjectZ::InGame::Things::GameManager::OnResizeEnd() -> void {
    this->InGameOverlay->UpdateRenderTarget();
    this->UpdateRenderTargets();
}

auto ::ProjectZ::InGame::Things::GameManager::UpdateRenderTargets() -> void {
    if ((((((this->CurrentRenderWidth == ::ProjectZ::Game1::RenderWidth) && (this->CurrentRenderHeight == ::ProjectZ::Game1::RenderHeight)) && (this->CurrentRenderScale == ::ProjectZ::InGame::Map::MapManager::Camera->Scale)) || (::ProjectZ::Game1::RenderWidth <= 0)) || (::ProjectZ::Game1::RenderHeight <= 0)))
    {
        return;
    }
    (this->CurrentRenderWidth = ::System::Math::Max(1, ::ProjectZ::Game1::RenderWidth));
    (this->CurrentRenderHeight = ::System::Math::Max(1, ::ProjectZ::Game1::RenderHeight));
    (this->CurrentRenderScale = ::ProjectZ::InGame::Map::MapManager::Camera->Scale);
    float shadowScale = ::Microsoft::Xna::Framework::MathHelper::Clamp((::ProjectZ::InGame::Map::MapManager::Camera->Scale / 2.0f), 1.0f, 10.0f);
    int32_t shadowRtWidth = ::System::Math::Max(1, static_cast<int32_t>((static_cast<float>(this->CurrentRenderWidth) / shadowScale)));
    int32_t shadowRtHeight = ::System::Math::Max(1, static_cast<int32_t>((static_cast<float>(this->CurrentRenderHeight) / shadowScale)));
    int32_t blurRtWidth = ::System::Math::Max(1, this->get_BlurRenderTargetWidth());
    int32_t blurRtHeight = ::System::Math::Max(1, this->get_BlurRenderTargetHeight());
    int32_t sideBlurRtWidth = ::System::Math::Max(1, this->get_SideBlurRenderTargetWidth());
    int32_t sideBlurRtHeight = ::System::Math::Max(1, this->get_SideBlurRenderTargetHeight());
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newActive = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newInactive1 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newInactive2 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newShadow = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newShadowBlur = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newTemp0 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newTemp1 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newTemp2 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    {
        try
        {
            ::Microsoft::Xna::Framework::Graphics::RenderTargetUsage usage = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTargetUsage>(1);
            (newActive = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), this->CurrentRenderWidth, this->CurrentRenderHeight, false, static_cast<::Microsoft::Xna::Framework::Graphics::SurfaceFormat>(0), static_cast<::Microsoft::Xna::Framework::Graphics::DepthFormat>(0), 0, usage));
            (newInactive1 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), this->CurrentRenderWidth, this->CurrentRenderHeight, false, static_cast<::Microsoft::Xna::Framework::Graphics::SurfaceFormat>(0), static_cast<::Microsoft::Xna::Framework::Graphics::DepthFormat>(0), 0, usage));
            (newInactive2 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), this->CurrentRenderWidth, this->CurrentRenderHeight, false, static_cast<::Microsoft::Xna::Framework::Graphics::SurfaceFormat>(0), static_cast<::Microsoft::Xna::Framework::Graphics::DepthFormat>(0), 0, usage));
            (newShadow = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), shadowRtWidth, shadowRtHeight, false, static_cast<::Microsoft::Xna::Framework::Graphics::SurfaceFormat>(0), static_cast<::Microsoft::Xna::Framework::Graphics::DepthFormat>(0), 0, static_cast<::Microsoft::Xna::Framework::Graphics::RenderTargetUsage>(0)));
            (newShadowBlur = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), shadowRtWidth, shadowRtHeight, false, static_cast<::Microsoft::Xna::Framework::Graphics::SurfaceFormat>(0), static_cast<::Microsoft::Xna::Framework::Graphics::DepthFormat>(0), 0, static_cast<::Microsoft::Xna::Framework::Graphics::RenderTargetUsage>(0)));
            (newTemp0 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), blurRtWidth, blurRtHeight, false, static_cast<::Microsoft::Xna::Framework::Graphics::SurfaceFormat>(0), static_cast<::Microsoft::Xna::Framework::Graphics::DepthFormat>(0), 0, static_cast<::Microsoft::Xna::Framework::Graphics::RenderTargetUsage>(0)));
            (newTemp1 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), blurRtWidth, blurRtHeight, false, static_cast<::Microsoft::Xna::Framework::Graphics::SurfaceFormat>(0), static_cast<::Microsoft::Xna::Framework::Graphics::DepthFormat>(0), 0, static_cast<::Microsoft::Xna::Framework::Graphics::RenderTargetUsage>(0)));
            (newTemp2 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), sideBlurRtWidth, sideBlurRtHeight, false, static_cast<::Microsoft::Xna::Framework::Graphics::SurfaceFormat>(0), static_cast<::Microsoft::Xna::Framework::Graphics::DepthFormat>(0), 0, static_cast<::Microsoft::Xna::Framework::Graphics::RenderTargetUsage>(0)));
        }
        catch (::System::Exception* ex)
        {
            {
                ::System::Diagnostics::Debug::WriteLine(::System::String::Concat(__S(426), ::System::ToStr(ex)));
                { auto __t1 = newActive; if (__t1 != nullptr) { __t1->Dispose(); } };
                { auto __t2 = newInactive1; if (__t2 != nullptr) { __t2->Dispose(); } };
                { auto __t3 = newInactive2; if (__t3 != nullptr) { __t3->Dispose(); } };
                { auto __t4 = newShadow; if (__t4 != nullptr) { __t4->Dispose(); } };
                { auto __t5 = newShadowBlur; if (__t5 != nullptr) { __t5->Dispose(); } };
                { auto __t6 = newTemp0; if (__t6 != nullptr) { __t6->Dispose(); } };
                { auto __t7 = newTemp1; if (__t7 != nullptr) { __t7->Dispose(); } };
                { auto __t8 = newTemp2; if (__t8 != nullptr) { __t8->Dispose(); } };
                return;
            }
        }
    }
    this->DisposeRenderTargets(false);
    (this->_activeRenderTarget = newActive);
    (this->_inactiveRenderTarget1 = newInactive1);
    (this->_inactiveRenderTarget2 = newInactive2);
    (this->_shadowRenderTarget = newShadow);
    (this->_shadowRenderTargetBlur = newShadowBlur);
    (this->TempRT0 = newTemp0);
    (this->TempRT1 = newTemp1);
    (this->TempRT2 = newTemp2);
}

auto ::ProjectZ::InGame::Things::GameManager::HealPlayer(int32_t hearts) -> void {
    (this->CurrentHealth += hearts);
    if ((this->CurrentHealth > (this->MaxHearts * 4)))
    {
        (this->CurrentHealth = (this->MaxHearts * 4));
    }
}

auto ::ProjectZ::InGame::Things::GameManager::InflictDamage(int32_t damage) -> void {
    if (this->DebugMode)
    {
        return;
    }
    if ((!::ProjectZ::InGame::Things::GameSettings::ChInvincibility))
    {
        if ((this->CloakType == ::ProjectZ::InGame::Things::GameManager::CloakBlue))
        {
            (damage = static_cast<int32_t>(::System::MathF::Ceiling((static_cast<float>(damage) / 2.0f))));
        }
        if (this->GuardianAcornIsActive)
        {
            (damage = static_cast<int32_t>(::System::MathF::Ceiling((static_cast<float>(damage) / 2.0f))));
        }
        (damage = static_cast<int32_t>(::System::MathF::Ceiling((static_cast<float>(damage) * (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::DamageFactor) * 0.25f)))));
        (this->CurrentHealth -= damage);
    }
    if ((this->CurrentHealth < 0))
    {
        (this->CurrentHealth = 0);
    }
    (this->GuardianAcornCount = 0);
    if (this->GuardianAcornIsActive)
    {
        (this->GuardianAcornDamageCount++);
        if ((this->GuardianAcornDamageCount >= 3))
        {
            this->get__audioManager()->StopGuardianAcorn();
            (this->GuardianAcornCount = 0);
        }
    }
    if (this->PieceOfPowerIsActive)
    {
        (this->PieceOfPowerDamageCount++);
        if ((this->PieceOfPowerDamageCount >= 3))
        {
            this->get__audioManager()->StopPieceOfPower();
        }
    }
}

auto ::ProjectZ::InGame::Things::GameManager::ShakeScreenContinue(int32_t time_, int32_t maxX, int32_t maxY, float shakeSpeedX, float shakeSpeedY) -> void {
    float periodsX = ::System::fmod_(((this->_shakeCountX / 100.0f) * this->_shakeSpeedX), 6.2831855f);
    (this->_shakeCountX = static_cast<float>(time_));
    if ((this->_shakeSpeedX > 0.0f))
    {
        (this->_shakeCountX += ((periodsX / this->_shakeSpeedX) * 100.0f));
    }
    (this->_shakeCountY = static_cast<float>(time_));
    (this->_maxOffsetX = static_cast<float>(maxX));
    (this->_maxOffsetY = static_cast<float>(maxY));
    (this->_shakeSpeedX = shakeSpeedX);
    (this->_shakeSpeedY = shakeSpeedY);
}

auto ::ProjectZ::InGame::Things::GameManager::ShakeScreen(int32_t time_, float maxX, float maxY, float shakeSpeedX, float shakeSpeedY, int32_t startDirX, int32_t startDirY) -> void {
    (this->_shakeCountX = static_cast<float>(time_));
    (this->_shakeCountY = static_cast<float>(time_));
    (this->_maxOffsetX = maxX);
    (this->_maxOffsetY = maxY);
    (this->_shakeSpeedX = shakeSpeedX);
    (this->_shakeSpeedY = shakeSpeedY);
    if ((this->_shakeSpeedX > 0.0f))
    {
        float periodsX = ::System::MathF::Round((((static_cast<float>(time_) / 100.0f) * this->_shakeSpeedX) / 3.1415927f));
        if ((((startDirX == -1) && (::System::fmod_(periodsX, 2.0f) == 0.0f)) || ((startDirX == 1) && (::System::fmod_(periodsX, 2.0f) == 1.0f))))
        {
            (periodsX += 1.0f);
        }
        (this->_shakeCountX = (((periodsX * 3.1415927f) / this->_shakeSpeedX) * 100.0f));
    }
    if ((this->_shakeSpeedY > 0.0f))
    {
        float periodsY = ::System::MathF::Round((((static_cast<float>(time_) / 100.0f) * this->_shakeSpeedY) / 3.1415927f));
        if ((((startDirY == 1) && (::System::fmod_(periodsY, 2.0f) == 0.0f)) || ((startDirY == -1) && (::System::fmod_(periodsY, 2.0f) == 1.0f))))
        {
            (periodsY += 1.0f);
        }
        (this->_shakeCountY = (((periodsY * 3.1415927f) / this->_shakeSpeedY) * 100.0f));
    }
}

auto ::ProjectZ::InGame::Things::GameManager::UpdateShake() -> void {
    bool shakingX = (this->_shakeCountX > 0.0f);
    bool shakingY = (this->_shakeCountY > 0.0f);
    if (shakingX)
    {
        (this->_shakeCountX -= ::ProjectZ::Game1::DeltaTime);
        (::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetX = (static_cast<float>(::System::Math::Sin(static_cast<double>(((this->_shakeCountX / 100.0f) * this->_shakeSpeedX)))) * this->_maxOffsetX));
    }
    else
    {
        (::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetX = 0.0f);
        (this->_shakeCountX = 0.0f);
    }
    if (shakingY)
    {
        (this->_shakeCountY -= ::ProjectZ::Game1::DeltaTime);
        (::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetY = (static_cast<float>(::System::Math::Sin(static_cast<double>(((this->_shakeCountY / 100.0f) * this->_shakeSpeedY)))) * this->_maxOffsetY));
    }
    else
    {
        (::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetY = 0.0f);
        (this->_shakeCountY = 0.0f);
    }
    (::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetX = static_cast<float>(::System::Math::Round(static_cast<double>(::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetX))));
    (::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetY = static_cast<float>(::System::Math::Round(static_cast<double>(::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetY))));
}

auto ::ProjectZ::InGame::Things::GameManager::SetMapPosition(::Microsoft::Xna::Framework::Point position, bool updatePlayer) -> void {
    if ((((((static_cast<::System::Object*>(this->MapVisibility) == static_cast<::System::Object*>(nullptr)) || (0 > (position).X)) || ((position).X >= this->MapVisibility->GetLength(0))) || (0 > (position).Y)) || ((position).Y >= this->MapVisibility->GetLength(1))))
    {
        return;
    }
    if ((!this->MapVisibility->at((position).X, (position).Y)))
    {
        (this->MapVisibility->at((position).X, (position).Y) = true);
        this->CheckOverworldFullyDiscovered();
    }
    if (updatePlayer)
    {
        (this->PlayerMapPosition = ::System::Nullable<::Microsoft::Xna::Framework::Point>((::Microsoft::Xna::Framework::Point)(position)));
    }
}

auto ::ProjectZ::InGame::Things::GameManager::RemoveFogOfWarExample() -> void {
    ::Microsoft::Xna::Framework::Point currentPos = ::ProjectZ::InGame::Map::DiscoveryFog::WorldToField(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Position());
    ::ProjectZ::Game1::GameManager->SetMapPosition(::Microsoft::Xna::Framework::Point(((currentPos).X + 2), ((currentPos).Y + 3)), false);
}

auto ::ProjectZ::InGame::Things::GameManager::CheckOverworldFullyDiscovered() -> void {
    ::System::String* saveKey = __S(427);
    if (::System::String::op_Equality(this->SaveManager->GetString_s_s(__S(427), __S(7)), __S(73)))
    {
        return;
    }
    int32_t width = this->MapVisibility->GetLength(0);
    int32_t height = this->MapVisibility->GetLength(1);
    {
        int32_t y = 0;
        for (; (y < height); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < width); (x++))
                {
                    if ((!this->MapVisibility->at(x, y)))
                    {
                        return;
                    }
                }
            }
        }
    }
    this->SaveManager->SetString(__S(427), __S(73));
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(105, true);
}

auto ::ProjectZ::InGame::Things::GameManager::IsRoomTile(int32_t tileIndex) -> bool {
    return (tileIndex >= 5);
}

auto ::ProjectZ::InGame::Things::GameManager::LoadMiniMap(::System::String* mapName) -> bool {
    if (this->DungeonMaps->ContainsKey(mapName))
    {
        return true;
    }
    ::System::String* fileName = ::System::String::Concat(mapName, __S(428));
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathDungeonMods(), fileName);
    ::System::String* filePath = (::ProjectZ::InGame::Things::GameFS::Exists(modFile) ? modFile : ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(369), fileName));
    ::ProjectZ::InGame::Things::GameManager_MiniMap* dungeonMap = ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMiniMap(filePath);
    if ((static_cast<::System::Object*>(dungeonMap) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    this->DungeonMaps->Add(mapName, dungeonMap);
    return true;
}

auto ::ProjectZ::InGame::Things::GameManager::HasAnyRoom(::ProjectZ::InGame::Things::GameManager_MiniMap* map) -> bool {
    if ((static_cast<::System::Object*>(map) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    int32_t width = map->Tiles->GetLength(0);
    int32_t height = map->Tiles->GetLength(1);
    {
        int32_t y = 0;
        for (; (y < height); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < width); (x++))
                {
                    if (::ProjectZ::InGame::Things::GameManager::IsRoomTile((map->Tiles->at(x, y)).TileIndex))
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Things::GameManager::IsMiniMapFullyDiscovered(::ProjectZ::InGame::Things::GameManager_MiniMap* map) -> bool {
    if ((static_cast<::System::Object*>(map) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    int32_t width = map->Tiles->GetLength(0);
    int32_t height = map->Tiles->GetLength(1);
    {
        int32_t y = 0;
        for (; (y < height); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < width); (x++))
                {
                    ::ProjectZ::InGame::Things::GameManager_MiniMapTile tile = map->Tiles->at(x, y);
                    if ((::ProjectZ::InGame::Things::GameManager::IsRoomTile((tile).TileIndex) && (!(tile).DiscoveryState)))
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

auto ::ProjectZ::InGame::Things::GameManager::IsDungeonFullyDiscovered(::System::String* dungeonName) -> bool {
    ::System::String* prefix = ::System::String::Concat(dungeonName, __S(97));
    bool foundAny = false;
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Things::GameManager_MiniMap*> pair : ::System::iter(*(this->DungeonMaps)))
    {
        if (((!(pair).get_Key()->StartsWith(prefix)) || (pair).get_Key()->EndsWith(__S(65))))
        {
            continue;
        }
        ::ProjectZ::InGame::Things::GameManager_MiniMap* alt{};
        if ((this->DungeonMaps->TryGetValue(::System::String::Concat((pair).get_Key(), __S(65)), alt) && (!::ProjectZ::InGame::Things::GameManager::HasAnyRoom(alt))))
        {
            continue;
        }
        (foundAny = true);
        if ((!this->IsMiniMapFullyDiscovered((pair).get_Value())))
        {
            return false;
        }
    }
    return foundAny;
}

auto ::ProjectZ::InGame::Things::GameManager::CheckDungeonFullyDiscovered(::System::String* dungeonName) -> void {
    if (::System::String::IsNullOrEmpty(dungeonName))
    {
        return;
    }
    ::System::String* saveKey = ::System::String::Concat(__S(429), dungeonName);
    if (::System::String::op_Equality(this->SaveManager->GetString_s_s(saveKey, __S(7)), __S(73)))
    {
        return;
    }
    if ((!this->IsDungeonFullyDiscovered(dungeonName)))
    {
        return;
    }
    this->SaveManager->SetString(saveKey, __S(73));
    int32_t achievementId = ([&]() -> int32_t {  auto __t1 = dungeonName; {  if (::System::String::op_Equality(__t1, __S(397))) return 14; } {  if (::System::String::op_Equality(__t1, __S(398))) return 24; } {  if (::System::String::op_Equality(__t1, __S(399))) return 39; } {  if (::System::String::op_Equality(__t1, __S(400))) return 60; } {  if (::System::String::op_Equality(__t1, __S(401))) return 71; } {  if (::System::String::op_Equality(__t1, __S(402))) return 81; } {  if (::System::String::op_Equality(__t1, __S(403))) return 92; } {  if (::System::String::op_Equality(__t1, __S(404))) return 99; } {  if (::System::String::op_Equality(__t1, __S(405))) return 44; } {  if (true) return -1; } return ::System::switch_fail<int32_t>(); }());
    if ((achievementId >= 0))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(achievementId, true);
    }
}

auto ::ProjectZ::InGame::Things::GameManager::DungeonUpdatePlayerPosition(::Microsoft::Xna::Framework::Point position) -> void {
    ::System::String* fullName = this->MapManager->CurrentMap->LocationFullName;
    ::ProjectZ::InGame::Things::GameManager_MiniMap* map{};
    if (((((((!::System::String::op_Equality(fullName, static_cast<::System::String*>(nullptr)) && this->DungeonMaps->TryGetValue(fullName, map)) && ((position).X >= 0)) && ((position).Y >= 0)) && ((position).X < map->Tiles->GetLength(0))) && ((position).Y < map->Tiles->GetLength(1))) && (!(map->Tiles->at((position).X, (position).Y)).DiscoveryState)))
    {
        ((map->Tiles->at((position).X, (position).Y)).DiscoveryState = true);
        this->CheckDungeonFullyDiscovered(this->MapManager->CurrentMap->LocationName);
    }
    (this->PlayerDungeonPosition = position);
}

auto ::ProjectZ::InGame::Things::GameManager::SetDungeon(::System::String* dungeonName, int32_t dungeonLevel) -> void {
    int32_t level = 0;
    while (true)
    {
        if ((!this->LoadMiniMap(::System::String::Concat(::System::String::Concat(dungeonName, __S(97)), ::System::ToStr(level)))))
        {
            break;
        }
        this->LoadMiniMap(::System::String::Concat(::System::String::Concat(::System::String::Concat(dungeonName, __S(97)), ::System::ToStr(level)), __S(65)));
        (level++);
    }
    (this->MapManager->NextMap->IsDungeon = true);
    (this->MapManager->NextMap->IsCastle = false);
    (this->MapManager->NextMap->IsEgg = false);
    (this->MapManager->NextMap->LocationName = dungeonName);
    (this->MapManager->NextMap->LocationFullName = ::System::String::Concat(::System::String::Concat(dungeonName, __S(97)), ::System::ToStr(dungeonLevel)));
}

auto ::ProjectZ::InGame::Things::GameManager::SetDungeonEgg(::System::String* dungeonName) -> void {
    (this->MapManager->NextMap->IsDungeon = false);
    (this->MapManager->NextMap->IsCastle = false);
    (this->MapManager->NextMap->IsEgg = true);
    (this->MapManager->NextMap->LocationName = dungeonName);
    (this->MapManager->NextMap->LocationFullName = dungeonName);
}

auto ::ProjectZ::InGame::Things::GameManager::SetCastle(::System::String* dungeonName) -> void {
    (this->MapManager->NextMap->IsDungeon = false);
    (this->MapManager->NextMap->IsCastle = true);
    (this->MapManager->NextMap->IsEgg = false);
    (this->MapManager->NextMap->LocationName = dungeonName);
    (this->MapManager->NextMap->LocationFullName = dungeonName);
}

auto ::ProjectZ::InGame::Things::GameManager::SetNoFollowersMap() -> void {
    (this->MapManager->NextMap->NoFollowers = true);
}

auto ::ProjectZ::InGame::Things::GameManager::SetFinalMap() -> void {
    (this->MapManager->NextMap->IsFinalMap = true);
}

auto ::ProjectZ::InGame::Things::GameManager::HasAllDungeonItems() -> bool {
    for (::System::String* location : ::System::iter(*(::ProjectZ::InGame::Things::GameManager::_dungeonItemLocations)))
    {
        for (::System::String* type : ::System::iter(*(::ProjectZ::InGame::Things::GameManager::_dungeonItemTypes)))
        {
            if ((!this->HasCollectedItem(type, location)))
            {
                return false;
            }
        }
    }
    return true;
}

auto ::ProjectZ::InGame::Things::GameManager::HasCollectedItem(::System::String* name, ::System::String* location) -> bool {
    {
        int32_t i = 0;
        for (; (i < this->CollectedItems->get_Count()); (i++))
        {
            if ((::System::String::op_Equality(this->CollectedItems->get_Item(i)->Name, name) && ::System::String::op_Equality(this->CollectedItems->get_Item(i)->LocationBounding, location)))
            {
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Things::GameManager::GetItem(::System::String* itemId) -> ::ProjectZ::InGame::Things::GameItemCollected* {
    {
        int32_t i = 0;
        for (; (i < this->Equipment->get_Length()); (i++))
        {
            if ((((static_cast<::System::Object*>(this->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(this->Equipment->at(i)->Name, itemId)) && (::System::String::IsNullOrEmpty(this->Equipment->at(i)->LocationBounding) || ::System::String::op_Equality(this->Equipment->at(i)->LocationBounding, this->MapManager->CurrentMap->LocationName))))
            {
                return this->Equipment->at(i);
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->CollectedItems->get_Count()); (i++))
        {
            if ((::System::String::op_Equality(this->CollectedItems->get_Item(i)->Name, itemId) && (::System::String::IsNullOrEmpty(this->CollectedItems->get_Item(i)->LocationBounding) || ::System::String::op_Equality(this->CollectedItems->get_Item(i)->LocationBounding, this->MapManager->CurrentMap->LocationName))))
            {
                return this->CollectedItems->get_Item(i);
            }
        }
    }
    return static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr);
}

auto ::ProjectZ::InGame::Things::GameManager::CollectItem(::ProjectZ::InGame::Things::GameItemCollected* itemCollected, int32_t equipmentSlot, bool storeCollected, bool skipAchievements) -> void {
    if (::System::String::op_Equality(itemCollected->LocationBounding, __S(0)))
    {
        (itemCollected->LocationBounding = static_cast<::System::String*>(nullptr));
    }
    ::ProjectZ::InGame::Things::GameItem* item = this->ItemManager->get_Item(itemCollected->Name);
    ::ProjectZ::InGame::Things::GameItem* baseItem = this->ItemManager->get_Item(item->Name);
    (itemCollected->Name = item->Name);
    if (::System::String::op_Equality(itemCollected->Name, __S(79)))
    {
        ::ProjectZ::InGame::Things::GameItemCollected* arrow = this->GetItem(__S(78));
        if ((static_cast<::System::Object*>(arrow) != static_cast<::System::Object*>(nullptr)))
        {
            (itemCollected->Count += arrow->Count);
            this->RemoveItem(__S(78), arrow->Count);
        }
    }
    if (::System::String::op_Equality(itemCollected->Name, __S(78)))
    {
        ::ProjectZ::InGame::Things::GameItemCollected* bow = this->GetItem(__S(79));
        if ((static_cast<::System::Object*>(bow) != static_cast<::System::Object*>(nullptr)))
        {
            (itemCollected->Name = __S(79));
            (item = this->ItemManager->get_Item(itemCollected->Name));
            (baseItem = this->ItemManager->get_Item(item->Name));
        }
    }
    if ((((((!skipAchievements) && ::System::String::op_Equality(itemCollected->Name, __S(101))) && !::System::String::op_Equality(itemCollected->LocationBounding, static_cast<::System::String*>(nullptr))) && ::System::String::op_Equality(itemCollected->LocationBounding, __S(400))) && (!this->get_Link()->HasFlippers)))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(56, true);
    }
    if (((storeCollected && ::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(::ProjectZ::InGame::Things::GameManager::_equipmentTypes), itemCollected->Name)) && (!this->SaveManager->ContainsValue(::System::String::Concat(__S(430), itemCollected->Name)))))
    {
        this->SaveManager->SetString(::System::String::Concat(__S(430), itemCollected->Name), __S(73));
    }
    if (::System::String::op_Equality(itemCollected->Name, __S(431)))
    {
        (this->CloakType = ::ProjectZ::InGame::Things::GameManager::CloakBlue);
    }
    else
    {
        if (::System::String::op_Equality(itemCollected->Name, __S(432)))
        {
            (this->CloakType = ::ProjectZ::InGame::Things::GameManager::CloakRed);
        }
    }
    if (::System::String::op_Equality(itemCollected->Name, __S(433)))
    {
        (this->OcarinaSongs->at(0) = 1);
        if ((this->SelectedOcarinaSong == -1))
        {
            (this->SelectedOcarinaSong = 0);
        }
    }
    if (::System::String::op_Equality(itemCollected->Name, __S(434)))
    {
        (this->OcarinaSongs->at(1) = 1);
        if ((this->SelectedOcarinaSong == -1))
        {
            (this->SelectedOcarinaSong = 1);
        }
    }
    if (::System::String::op_Equality(itemCollected->Name, __S(435)))
    {
        (this->OcarinaSongs->at(2) = 1);
        if ((this->SelectedOcarinaSong == -1))
        {
            (this->SelectedOcarinaSong = 2);
        }
    }
    if ((((((!skipAchievements) && itemCollected->Name->Contains(__S(111))) && (this->OcarinaSongs->at(0) == 1)) && (this->OcarinaSongs->at(1) == 1)) && (this->OcarinaSongs->at(2) == 1)))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(82, true);
    }
    if (::System::String::op_Equality(itemCollected->Name, __S(436)))
    {
        (this->HasMagnifyingLens = true);
    }
    if (::System::String::op_Equality(item->Name, __S(83)))
    {
        {
            int32_t i = 0;
            for (; (i < this->Equipment->get_Length()); (i++))
            {
                if (::System::String::op_Equality(([&]() -> ::System::String* { auto __t1 = this->Equipment->at(i); return __t1 != nullptr ? (::System::String*)__t1->Name : static_cast<::System::String*>(nullptr); }()), __S(437)))
                {
                    (this->Equipment->at(i) = static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr));
                    (equipmentSlot = i);
                    break;
                }
            }
        }
    }
    if (baseItem->Equipable)
    {
        int32_t maxCount = baseItem->MaxCount;
        if (::System::String::op_Equality(itemCollected->Name, __S(406)))
        {
            (this->SwordLevel = 1);
        }
        else
        {
            if (::System::String::op_Equality(itemCollected->Name, __S(407)))
            {
                (this->SwordLevel = 2);
            }
        }
        if ((::System::String::op_Equality(itemCollected->Name, __S(80)) || ::System::String::op_Equality(itemCollected->Name, __S(81))))
        {
            (this->ShieldLevel = item->Level);
        }
        if ((::System::String::op_Equality(itemCollected->Name, __S(409)) || ::System::String::op_Equality(itemCollected->Name, __S(410))))
        {
            (this->StoneGrabberLevel = item->Level);
        }
        if ((::System::String::op_Equality(item->Name, __S(83)) && ::System::String::op_Equality(this->SaveManager->GetString_s(__S(84)), __S(73))))
        {
            (maxCount += 20);
        }
        if ((::System::String::op_Equality(item->Name, __S(85)) && ::System::String::op_Equality(this->SaveManager->GetString_s(__S(86)), __S(73))))
        {
            (maxCount += 30);
        }
        if ((::System::String::op_Equality(item->Name, __S(79)) && ::System::String::op_Equality(this->SaveManager->GetString_s(__S(87)), __S(73))))
        {
            (maxCount += 30);
        }
        {
            int32_t i = 0;
            for (; (i < this->Equipment->get_Length()); (i++))
            {
                if (((static_cast<::System::Object*>(this->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(this->Equipment->at(i)->Name, item->Name)))
                {
                    (this->Equipment->at(i)->Count += itemCollected->Count);
                    if (((maxCount > 0) && (this->Equipment->at(i)->Count > maxCount)))
                    {
                        (this->Equipment->at(i)->Count = maxCount);
                    }
                    return;
                }
            }
        }
        if (((maxCount > 0) && (itemCollected->Count > maxCount)))
        {
            (itemCollected->Count = maxCount);
        }
        if ((((0 <= equipmentSlot) && (equipmentSlot < this->Equipment->get_Length())) && (static_cast<::System::Object*>(this->Equipment->at(equipmentSlot)) == static_cast<::System::Object*>(nullptr))))
        {
            this->SetEquipment(equipmentSlot, itemCollected);
            return;
        }
        int32_t start = ((equipmentSlot < 0) ? 4 : 0);
        {
            int32_t i = start;
            for (; (i < this->Equipment->get_Length()); (i++))
            {
                if ((static_cast<::System::Object*>(this->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)))
                {
                    continue;
                }
                this->SetEquipment(i, itemCollected);
                return;
            }
        }
    }
    else
    {
        bool found = false;
        {
            int32_t i = 0;
            for (; (i < this->CollectedItems->get_Count()); (i++))
            {
                if ((::System::String::op_Equality(this->CollectedItems->get_Item(i)->Name, item->Name) && ::System::String::op_Equality(this->CollectedItems->get_Item(i)->LocationBounding, itemCollected->LocationBounding)))
                {
                    (this->CollectedItems->get_Item(i)->Count += itemCollected->Count);
                    if (((baseItem->MaxCount > 0) && (this->CollectedItems->get_Item(i)->Count > baseItem->MaxCount)))
                    {
                        (this->CollectedItems->get_Item(i)->Count = baseItem->MaxCount);
                    }
                    if ((((!skipAchievements) && ::System::String::op_Equality(this->CollectedItems->get_Item(i)->Name, __S(77))) && (this->CollectedItems->get_Item(i)->Count >= 999)))
                    {
                        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(106, true);
                    }
                    (found = true);
                    break;
                }
            }
        }
        if ((!found))
        {
            this->CollectedItems->Add(itemCollected);
        }
        if ((::System::String::op_Equality(item->Name, __S(119)) || ::System::String::op_Equality(item->Name, __S(438))))
        {
            ::ProjectZ::InGame::Things::GameItemCollected* heart = this->GetItem(item->Name);
            while ((([&]() -> ::System::Nullable<int32_t> { auto __t2 = heart; return __t2 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t2->Count) : ::System::Nullable<int32_t>{}; }()) >= ::System::Nullable<int32_t>((int32_t)(4))))
            {
                (heart->Count -= 4);
                (this->MaxHearts++);
                this->HealPlayer(99);
                ::ProjectZ::InGame::Graphics::ItemDrawHelper::EnableHeartAnimationSound();
            }
        }
        if (((!skipAchievements) && itemCollected->Name->Contains(__S(119))))
        {
            if ((this->MaxHearts >= 14))
            {
                ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(100, true);
            }
            else
            {
                if ((this->MaxHearts >= 7))
                {
                    ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(40, true);
                }
            }
        }
        else
        {
            if (::System::String::op_Equality(item->Name, __S(114)))
            {
                (this->get_Link()->HasFlippers = true);
            }
        }
        if ((((!skipAchievements) && ((::System::String::op_Equality(item->Name, __S(98)) || ::System::String::op_Equality(item->Name, __S(99))) || ::System::String::op_Equality(item->Name, __S(100)))) && this->HasAllDungeonItems()))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(95, true);
        }
    }
}

auto ::ProjectZ::InGame::Things::GameManager::GetEquipmentSlot(::System::String* itemName) -> int32_t {
    {
        int32_t i = 0;
        for (; (i < this->Equipment->get_Length()); (i++))
        {
            if (((static_cast<::System::Object*>(this->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(this->Equipment->at(i)->Name, itemName)))
            {
                return i;
            }
        }
    }
    return 0;
}

auto ::ProjectZ::InGame::Things::GameManager::RemoveItem(::System::String* itemName, int32_t count) -> bool {
    {
        int32_t i = 0;
        for (; (i < this->Equipment->get_Length()); (i++))
        {
            if (((static_cast<::System::Object*>(this->Equipment->at(i)) == static_cast<::System::Object*>(nullptr)) || !::System::String::op_Equality(this->Equipment->at(i)->Name, itemName)))
            {
                continue;
            }
            if (((this->ItemManager->get_Item(this->Equipment->at(i)->Name)->Level == 0) && (this->Equipment->at(i)->Count < count)))
            {
                continue;
            }
            (this->Equipment->at(i)->Count -= count);
            if (((this->Equipment->at(i)->Count <= 0) && (this->ItemManager->get_Item(this->Equipment->at(i)->Name)->MaxCount == 1)))
            {
                (this->Equipment->at(i) = static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr));
            }
            if (((::System::String::op_Equality(itemName, __S(83)) && (static_cast<::System::Object*>(this->Equipment->at(i)) != static_cast<::System::Object*>(nullptr))) && (this->Equipment->at(i)->Count == 0)))
            {
                (this->Equipment->at(i) = static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr));
            }
            return true;
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->CollectedItems->get_Count()); (i++))
        {
            if ((static_cast<::System::Object*>(this->CollectedItems->get_Item(i)) == static_cast<::System::Object*>(nullptr)))
            {
                continue;
            }
            bool nameMismatch = !::System::String::op_Equality(this->CollectedItems->get_Item(i)->Name, itemName);
            bool cannotRemove = ((this->ItemManager->get_Item(this->CollectedItems->get_Item(i)->Name)->Level == 0) && (this->CollectedItems->get_Item(i)->Count < count));
            bool wrongMapBind = ((!::System::String::IsNullOrEmpty(this->CollectedItems->get_Item(i)->LocationBounding)) && !::System::String::op_Equality(this->CollectedItems->get_Item(i)->LocationBounding, this->MapManager->CurrentMap->LocationName));
            if (((nameMismatch || cannotRemove) || wrongMapBind))
            {
                continue;
            }
            (this->CollectedItems->get_Item(i)->Count -= count);
            if (((this->ItemManager->get_Item(this->CollectedItems->get_Item(i)->Name)->Level != 0) || (this->CollectedItems->get_Item(i)->Count == 0)))
            {
                this->CollectedItems->RemoveAt(i);
                if (::System::String::op_Equality(itemName, __S(114)))
                {
                    (this->get_Link()->HasFlippers = false);
                }
            }
            return true;
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Things::GameManager::RemoveEquipment(::System::String* itemName) -> bool {
    {
        int32_t i = 0;
        for (; (i < this->Equipment->get_Length()); (i++))
        {
            if (((static_cast<::System::Object*>(this->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(this->Equipment->at(i)->Name, itemName)))
            {
                (this->Equipment->at(i) = static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr));
                this->UpdateEquipment();
                if (::System::String::op_Equality(itemName, __S(114)))
                {
                    (this->get_Link()->HasFlippers = false);
                }
                return true;
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->CollectedItems->get_Count()); (i++))
        {
            if (((static_cast<::System::Object*>(this->CollectedItems->get_Item(i)) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(this->CollectedItems->get_Item(i)->Name, itemName)))
            {
                this->CollectedItems->RemoveAt(i);
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Things::GameManager::ChangeItem(int32_t oldSlot, int32_t newSlot) -> void {
    ::ProjectZ::InGame::Things::GameItemCollected* tempAcc = this->Equipment->at(oldSlot);
    this->SetEquipment(oldSlot, this->Equipment->at(newSlot));
    this->SetEquipment(newSlot, tempAcc);
}

auto ::ProjectZ::InGame::Things::GameManager::SetEquipment(int32_t index_, ::ProjectZ::InGame::Things::GameItemCollected* item) -> void {
    (this->Equipment->at(index_) = item);
    this->UpdateEquipment();
}

auto ::ProjectZ::InGame::Things::GameManager::UpdateEquipment() -> void {
    (this->get_Link()->CarrySword = false);
    (this->get_Link()->CarryShield = false);
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Things::Values::HandItemSlots); (i++))
        {
            if ((::System::String::op_Equality(([&]() -> ::System::String* { auto __t1 = this->Equipment->at(i); return __t1 != nullptr ? (::System::String*)__t1->Name : static_cast<::System::String*>(nullptr); }()), __S(406)) || ::System::String::op_Equality(([&]() -> ::System::String* { auto __t2 = this->Equipment->at(i); return __t2 != nullptr ? (::System::String*)__t2->Name : static_cast<::System::String*>(nullptr); }()), __S(407))))
            {
                (this->get_Link()->CarrySword = true);
            }
            else
            {
                if ((::System::String::op_Equality(([&]() -> ::System::String* { auto __t3 = this->Equipment->at(i); return __t3 != nullptr ? (::System::String*)__t3->Name : static_cast<::System::String*>(nullptr); }()), __S(80)) || ::System::String::op_Equality(([&]() -> ::System::String* { auto __t4 = this->Equipment->at(i); return __t4 != nullptr ? (::System::String*)__t4->Name : static_cast<::System::String*>(nullptr); }()), __S(81))))
                {
                    (this->get_Link()->CarryShield = true);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Things::GameManager::ResetAchievementStrings() -> void {
    ::ProjectZ::InGame::SaveLoad::SaveManager* saveManager = ::ProjectZ::Game1::GameManager->SaveManager;
    saveManager->RemoveInt(__S(439));
    saveManager->RemoveString(__S(440));
    saveManager->RemoveString(__S(441));
    if (::System::String::op_Equality(saveManager->GetString_s_s(__S(442), __S(7)), __S(88)))
    {
        saveManager->RemoveString(__S(324));
    }
    saveManager->RemoveString(__S(443));
    saveManager->RemoveInt(__S(444));
    {
        int32_t i = 1;
        for (; (i <= 5); (i++))
        {
            saveManager->RemoveString(::System::String::Concat(__S(445), ::System::Prim<int32_t>::ToString(i)));
        }
    }
    saveManager->RemoveString(__S(446));
    saveManager->RemoveString(__S(447));
    saveManager->RemoveInt(__S(448));
    {
        int32_t i = 1;
        for (; (i <= 9); (i++))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(::System::String::Concat(__S(449), ::System::Prim<int32_t>::ToString(i)));
        }
    }
    saveManager->RemoveString(__S(450));
    {
        int32_t i = 1;
        for (; (i <= 4); (i++))
        {
            saveManager->RemoveString(::System::String::Concat(__S(451), ::System::Prim<int32_t>::ToString(i)));
        }
    }
}

auto ::ProjectZ::InGame::Things::GameManager::CreateNewSaveFile(int32_t slot, ::System::String* slotName) -> void {
    this->ResetStuff();
    (this->SaveSlot = slot);
    this->set_SaveName(slotName);
    (this->TotalPlaytime = 0.0f);
    (this->CurrentSessionPlaytime = 0.0f);
    (this->Equipment = ::System::Array<::ProjectZ::InGame::Things::GameItemCollected*>::New(12));
    this->UpdateEquipment();
    this->SaveManager->Reset();
    this->SaveManager->SetString(__S(452), this->SaveFileVersion);
    this->CollectedItems->Clear();
    this->DungeonMaps->Clear();
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::Init();
    (this->CloakType = ::ProjectZ::InGame::Things::GameManager::CloakGreen);
    (this->ThiefState = false);
    (this->GameCleared = false);
    (this->HasMagnifyingLens = false);
    (this->GuardianAcornIsActive = false);
    (this->PieceOfPowerIsActive = false);
    (this->MaxHearts = 3);
    (this->CurrentHealth = 12);
    (this->KillCount = 0);
    (this->DeathCount = 0);
    (this->SwordLevel = 0);
    (this->ShieldLevel = 0);
    (this->StoneGrabberLevel = 0);
    (this->GuardianAcornCount = 0);
    (this->GuardianAcornDamageCount = 0);
    (this->PieceOfPowerCount = 0);
    (this->PieceOfPowerDamageCount = 0);
    (this->SelectedOcarinaSong = -1);
    (this->OcarinaSongs->at(0) = 0);
    (this->OcarinaSongs->at(1) = 0);
    (this->OcarinaSongs->at(2) = 0);
    (this->PlayerMapPosition = ::System::Nullable<::Microsoft::Xna::Framework::Point>{});
    (this->MapVisibility = ::System::Array2<bool>::New(16, 16));
    this->SaveManager->SetString(__S(453), ::System::Prim<int32_t>::ToString(::ProjectZ::Game1::RandomNumber->Next(0, 4)));
    this->SaveManager->SetString(__S(454), __S(73));
}

auto ::ProjectZ::InGame::Things::GameManager::LoadSaveFile(int32_t slot) -> void {
    this->ResetStuff();
    this->get_Link()->InitGame();
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::LoadSaveFile(this, slot);
    this->SaveFileFix_v0();
    this->SaveFileFix_v1();
    this->SaveFileFix_v2();
    this->SaveFileFix_v3();
    this->SaveFileFix_v4();
    this->SaveFileFix_v5();
    this->get_Link()->InitEnabledCheats();
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::Init();
    this->UpdateEquipment();
    (this->MapManager->CurrentMap = ::ProjectZ::InGame::Map::Map::CreateEmptyMap());
    this->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->get_Link()));
    (this->get_Link()->Map = this->MapManager->CurrentMap);
    (this->get_Link()->SaveMap = this->LoadedMap);
    ((this->get_Link()->SavePosition).X = static_cast<float>(this->SavePositionX));
    ((this->get_Link()->SavePosition).Y = static_cast<float>(this->SavePositionY));
    (this->get_Link()->SaveDirection = this->SaveDirection);
    (this->get_Link()->Direction = this->SaveDirection);
    (this->get_Link()->DirectionEntry = this->SaveDirection);
    this->get_Link()->SetWalkingDirection(this->SaveDirection);
    (::ProjectZ::InGame::Map::MapManager::CameraOffset = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::Map::MapManager::Camera->ForceUpdate(::ProjectZ::InGame::Map::MapManager::GetCameraTargetLink());
    (this->get_Link()->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->get_Link()->EntityPosition->get_Position())));
    (this->get_Link()->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->get_Link()->EntityPosition->get_Position())));
    (this->get_Link()->TransitionOutWalking = false);
    (this->get_Link()->TransitionInWalking = false);
    (this->get_Link()->BlackScreenOverride = true);
    (this->get_Link()->EntityPosition->Z = 0.0f);
    this->get_Link()->ToggleLowHealthBeep(true);
    ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(this->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
    this->get_Link()->SetNextMapPosition_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->SavePositionX), static_cast<float>(this->SavePositionY)));
    transitionSystem->LoadMapFromFile(this->LoadedMap, true, true, ::ProjectZ::InGame::Things::Values::MapFirstTransitionColor, false);
    (transitionSystem->AdditionalBlackScreenDelay = ::ProjectZ::InGame::Things::Values::GameSaveBlackScreen);
    this->get_Link()->FreezeAnimations(false);
    this->get_Link()->DisableInventory(false);
    this->ResetAchievementStrings();
}

auto ::ProjectZ::InGame::Things::GameManager::SaveFileFix_v0() -> void {
    bool secondchance = ::System::String::op_Equality(this->SaveManager->GetString_s_s(__S(455), __S(7)), __S(7));
    bool instrument07 = (static_cast<::System::Object*>(this->GetItem(__S(456))) != static_cast<::System::Object*>(nullptr));
    bool instrument08 = (static_cast<::System::Object*>(this->GetItem(__S(457))) != static_cast<::System::Object*>(nullptr));
    if (((secondchance && instrument07) && instrument08))
    {
        this->SaveManager->SetString(__S(455), __S(73));
    }
}

auto ::ProjectZ::InGame::Things::GameManager::SaveFileFix_v1() -> void {
    ::System::String* saveVersionStr = this->SaveManager->GetString_s_s(__S(452), __S(7));
    int32_t saveVersion{};
    ::System::Prim<int32_t>::TryParse(saveVersionStr, saveVersion);
    if ((saveVersion <= 1))
    {
        ::System::String* teleporter1 = this->SaveManager->GetString_s_s(__S(458), __S(459));
        ::System::String* teleporter2 = this->SaveManager->GetString_s_s(__S(460), __S(459));
        if (!::System::String::op_Equality(teleporter1, teleporter2))
        {
            if (::System::String::op_Equality(teleporter1, __S(73)))
            {
                this->SaveManager->SetString(__S(460), __S(73));
                this->SaveManager->RemoveString(__S(458));
            }
            if (::System::String::op_Equality(teleporter2, __S(73)))
            {
                this->SaveManager->SetString(__S(458), __S(73));
                this->SaveManager->RemoveString(__S(460));
            }
        }
        this->SaveManager->SetString(__S(452), __S(88));
    }
}

auto ::ProjectZ::InGame::Things::GameManager::SaveFileFix_v2() -> void {
    ::System::String* saveVersionStr = this->SaveManager->GetString_s_s(__S(452), __S(7));
    int32_t saveVersion{};
    ::System::Prim<int32_t>::TryParse(saveVersionStr, saveVersion);
    if (((saveVersion < 3) || ::System::String::op_Equality(this->LoadedMap, __S(461))))
    {
        if (::System::String::op_Equality(this->LoadedMap, __S(461)))
        {
            (this->LoadedMap = __S(462));
            (this->SavePositionX = 256);
            (this->SavePositionY = 1032);
            this->SaveManager->SetString(__S(463), this->LoadedMap);
            this->SaveManager->SetInt(__S(91), this->SavePositionX);
            this->SaveManager->SetInt(__S(92), this->SavePositionY);
        }
        this->SaveManager->SetString(__S(452), __S(464));
    }
}

auto ::ProjectZ::InGame::Things::GameManager::SaveFileFix_v3() -> void {
    ::System::String* saveVersionStr = this->SaveManager->GetString_s_s(__S(452), __S(7));
    int32_t saveVersion{};
    ::System::Prim<int32_t>::TryParse(saveVersionStr, saveVersion);
    if ((saveVersion < 4))
    {
        bool notInEgg = ::System::String::op_Equality(this->SaveManager->GetString_s(__S(465)), static_cast<::System::String*>(nullptr));
        if (notInEgg)
        {
            (this->GameCleared = false);
        }
        this->SaveManager->SetString(__S(452), __S(466));
    }
}

auto ::ProjectZ::InGame::Things::GameManager::SaveFileFix_v4() -> void {
    ::System::String* saveVersionStr = this->SaveManager->GetString_s_s(__S(452), __S(7));
    int32_t saveVersion{};
    ::System::Prim<int32_t>::TryParse(saveVersionStr, saveVersion);
    if ((saveVersion < 5))
    {
        ::ProjectZ::InGame::Things::GameItemCollected* hasMarinSong = ::ProjectZ::Game1::GameManager->GetItem(__S(433));
        ::ProjectZ::InGame::Things::GameItemCollected* hasManboSong = ::ProjectZ::Game1::GameManager->GetItem(__S(434));
        ::ProjectZ::InGame::Things::GameItemCollected* hasMamusSong = ::ProjectZ::Game1::GameManager->GetItem(__S(435));
        if ((((static_cast<::System::Object*>(hasMarinSong) == static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(hasManboSong) == static_cast<::System::Object*>(nullptr))) && (static_cast<::System::Object*>(hasMamusSong) == static_cast<::System::Object*>(nullptr))))
        {
            this->SaveManager->SetString(__S(467), __S(468));
            (this->SelectedOcarinaSong = -1);
        }
        this->SaveManager->SetString(__S(452), __S(469));
    }
}

auto ::ProjectZ::InGame::Things::GameManager::SaveFileFix_v5() -> void {
    ::System::String* saveVersionStr = this->SaveManager->GetString_s_s(__S(452), __S(7));
    int32_t saveVersion{};
    ::System::Prim<int32_t>::TryParse(saveVersionStr, saveVersion);
    if ((saveVersion < 6))
    {
        {
            int32_t i = 0;
            for (; (i < this->Equipment->get_Length()); (i++))
            {
                ::System::String* strItem = this->SaveManager->GetString_s(::System::String::Concat(__S(470), ::System::ToStr(i)));
                if (::System::String::IsNullOrEmpty(strItem))
                {
                    continue;
                }
                ::System::String* name = strItem->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0))->at(0);
                if ((::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(::ProjectZ::InGame::Things::GameManager::_equipmentTypes), name) && (!this->SaveManager->ContainsValue(::System::String::Concat(__S(430), name)))))
                {
                    this->SaveManager->SetString(::System::String::Concat(__S(430), name), __S(73));
                }
            }
        }
        ::System::String* strObject = static_cast<::System::String*>(nullptr);
        int32_t counter = 0;
        while (!::System::String::op_Equality((strObject = this->SaveManager->GetString_s(::System::String::Concat(__S(471), ::System::ToStr(counter)))), static_cast<::System::String*>(nullptr)))
        {
            ::System::String* name = strObject->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0))->at(0);
            if ((::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(::ProjectZ::InGame::Things::GameManager::_equipmentTypes), name) && (!this->SaveManager->ContainsValue(::System::String::Concat(__S(430), name)))))
            {
                this->SaveManager->SetString(::System::String::Concat(__S(430), name), __S(73));
            }
            (counter++);
        }
        this->SaveManager->SetString(__S(452), __S(386));
    }
}

auto ::ProjectZ::InGame::Things::GameManager::RespawnPlayer() -> void {
    if (this->SaveManager->get_HistoryEnabled())
    {
        this->SaveManager->RevertHistory();
        this->SaveManager->DisableHistory();
    }
    this->ResetStuff();
    (this->MapManager->CurrentMap = ::ProjectZ::InGame::Map::Map::CreateEmptyMap());
    this->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->get_Link()));
    (this->get_Link()->Map = this->MapManager->CurrentMap);
    ::ProjectZ::InGame::Map::MapManager::Camera->ForceUpdate(::ProjectZ::InGame::Map::MapManager::GetCameraTargetLink());
    this->get_Link()->Respawn();
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::Init();
    (this->get_Link()->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->get_Link()->EntityPosition->get_Position())));
    (this->get_Link()->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->get_Link()->EntityPosition->get_Position())));
    (this->get_Link()->TransitionOutWalking = false);
    (this->get_Link()->TransitionInWalking = false);
    (this->get_Link()->BlackScreenOverride = true);
    (this->get_Link()->DirectionEntry = 3);
    this->get_Link()->SetWalkingDirection(3);
    this->get_Link()->SetNextMapPosition_Vector2(this->get_Link()->SavePosition);
    ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(this->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
    transitionSystem->LoadMapFromFile(this->get_Link()->SaveMap, true, true, ::ProjectZ::InGame::Things::Values::MapFirstTransitionColor, false);
    (transitionSystem->AdditionalBlackScreenDelay = ::ProjectZ::InGame::Things::Values::GameRespawnBlackScreen);
}

auto ::ProjectZ::InGame::Things::GameManager::ResetStuff() -> void {
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::ClearSaveState();
    this->SaveManager->DisableHistory();
    (::ProjectZ::Game1::TotalGameTime = 0.0);
    (::ProjectZ::Game1::TotalGameTimeLast = 0.0);
    (::ProjectZ::Game1::FreezeTime = 0.0);
    (this->_shakeCountX = 0.0f);
    (this->_shakeCountY = 0.0f);
}

auto ::ProjectZ::InGame::Things::GameManager::get_GetMatrix() -> ::Microsoft::Xna::Framework::Matrix {
    if ((static_cast<::System::Object*>(this->_activeRenderTarget) == static_cast<::System::Object*>(nullptr)))
    {
        return ::Microsoft::Xna::Framework::Matrix::get_Identity();
    }
    int32_t denomX = static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowWidth) * this->_scaleMultiplier));
    int32_t denomY = static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowHeight) * this->_scaleMultiplier));
    (denomX = ::System::Math::Max(1, denomX));
    (denomY = ::System::Math::Max(1, denomY));
    float scaleX = (static_cast<float>(this->_activeRenderTarget->get_Width()) / static_cast<float>(denomX));
    float scaleY = (static_cast<float>(this->_activeRenderTarget->get_Height()) / static_cast<float>(denomY));
    if ((((::System::Prim<float>::IsNaN(scaleX) || ::System::Prim<float>::IsNaN(scaleY)) || ::System::Prim<float>::IsInfinity(scaleX)) || ::System::Prim<float>::IsInfinity(scaleY)))
    {
        return ::Microsoft::Xna::Framework::Matrix::get_Identity();
    }
    return ::Microsoft::Xna::Framework::Matrix::CreateScale(scaleX, scaleY, 1.0f);
}

auto ::ProjectZ::InGame::Things::GameManager::get_BlurRenderTargetWidth() -> int32_t {
    return (static_cast<int32_t>(((static_cast<float>(::ProjectZ::Game1::RenderWidth) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) / 2.0f)) + 8);
}

auto ::ProjectZ::InGame::Things::GameManager::get_BlurRenderTargetHeight() -> int32_t {
    return (static_cast<int32_t>(((static_cast<float>(::ProjectZ::Game1::RenderHeight) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) / 2.0f)) + 8);
}

auto ::ProjectZ::InGame::Things::GameManager::get_SideBlurRenderTargetWidth() -> int32_t {
    return (this->get_BlurRenderTargetWidth() * 2);
}

auto ::ProjectZ::InGame::Things::GameManager::get_SideBlurRenderTargetHeight() -> int32_t {
    return (this->get_BlurRenderTargetHeight() * 2);
}

auto ::ProjectZ::InGame::Things::GameManager::get__audioManager() -> ::ProjectZ::InGame::Audio::AudioManager* {
    return ::ProjectZ::Game1::AudioManager;
}

auto ::ProjectZ::InGame::Things::GameManager::get_SaveName() -> ::System::String* {
    return (this->ThiefState ? ::ProjectZ::Game1::LanguageManager->GetString(__S(472), __S(38), true, false) : this->RealSaveName);
}

void ::ProjectZ::InGame::Things::GameManager::set_SaveName(::System::String* value) {
    (this->RealSaveName = value);
}

auto ::ProjectZ::InGame::Things::GameManager::get_CloakColor() -> ::Microsoft::Xna::Framework::Color {
    return ::ProjectZ::InGame::Graphics::ItemDrawHelper::CloakColors->at(this->CloakType);
}

auto ::ProjectZ::InGame::Things::GameManager::get_Link() -> ::ProjectZ::InGame::GameObjects::ObjLink* {
    return ::ProjectZ::InGame::Map::MapManager::ObjLink;
}

