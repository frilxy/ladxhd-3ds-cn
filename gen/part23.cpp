// Generated. Do not edit.
#include "types_impl.h"
// ---- GameBoyCPUInstructions.cs
auto ::GBSPlayer::GameBoyCPU::NOP() -> void {
}

auto ::GBSPlayer::GameBoyCPU::STOP() -> void {
}

auto ::GBSPlayer::GameBoyCPU::HALT() -> void {
    (this->CPUHalt = true);
}

auto ::GBSPlayer::GameBoyCPU::DI() -> void {
    (this->IME = false);
}

auto ::GBSPlayer::GameBoyCPU::EI() -> void {
    (this->IME = true);
}

auto ::GBSPlayer::GameBoyCPU::LDH_a8_A() -> void {
    this->_memory->set_Item((65280 + static_cast<int32_t>(this->get_data8())), this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LDH_A_a8() -> void {
    (this->reg_A = this->_memory->get_Item((65280 + static_cast<int32_t>(this->get_data8()))));
}

auto ::GBSPlayer::GameBoyCPU::LD_A_a16() -> void {
    (this->reg_A = this->_memory->get_Item(static_cast<int32_t>(this->get_data16())));
}

auto ::GBSPlayer::GameBoyCPU::LD_BC_d16() -> void {
    this->set_reg_BC(this->get_data16());
}

auto ::GBSPlayer::GameBoyCPU::LD_DE_d16() -> void {
    this->set_reg_DE(this->get_data16());
}

auto ::GBSPlayer::GameBoyCPU::LD_HL_d16() -> void {
    this->set_reg_HL(this->get_data16());
}

auto ::GBSPlayer::GameBoyCPU::LD_SP_d16() -> void {
    (this->reg_SP = this->get_data16());
}

auto ::GBSPlayer::GameBoyCPU::LD_aHLp_A() -> void {
    this->LD_aHL_A();
    this->INC_HL();
}

auto ::GBSPlayer::GameBoyCPU::LD_aHLm_A() -> void {
    this->LD_aHL_A();
    this->DEC_HL();
}

auto ::GBSPlayer::GameBoyCPU::LD_aHL_d8() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->get_data8());
}

auto ::GBSPlayer::GameBoyCPU::LD_aBC_A() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_BC()), this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_aDE_A() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_DE()), this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_a16_A() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_data16()), this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_A_aC() -> void {
    (this->reg_A = this->_memory->get_Item((65280 + static_cast<int32_t>(this->reg_C))));
}

auto ::GBSPlayer::GameBoyCPU::LD_A_aBC() -> void {
    (this->reg_A = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_BC())));
}

auto ::GBSPlayer::GameBoyCPU::LD_A_aDE() -> void {
    (this->reg_A = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_DE())));
}

auto ::GBSPlayer::GameBoyCPU::LD_A_aHLp() -> void {
    this->LD_A_aHL();
    this->INC_HL();
}

auto ::GBSPlayer::GameBoyCPU::LD_A_aHLm() -> void {
    this->LD_A_aHL();
    this->DEC_HL();
}

auto ::GBSPlayer::GameBoyCPU::LD_aC_A() -> void {
    this->_memory->set_Item((65280 + static_cast<int32_t>(this->reg_C)), this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_a16_SP() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_data16()), static_cast<uint8_t>((static_cast<int32_t>(this->reg_SP) & 255)));
    this->_memory->set_Item((static_cast<int32_t>(this->get_data16()) + 1), static_cast<uint8_t>((static_cast<int32_t>(this->reg_SP) >> 8)));
}

auto ::GBSPlayer::GameBoyCPU::LD_HL_SPr8() -> void {
    this->set_reg_HL(static_cast<uint16_t>((static_cast<int32_t>(this->reg_SP) + static_cast<int32_t>(static_cast<int8_t>(this->get_data8())))));
    this->set_flag_Z(false);
    this->set_flag_N(false);
    this->set_flag_H(((((static_cast<int32_t>(this->reg_SP) ^ static_cast<int32_t>(static_cast<int8_t>(this->get_data8()))) ^ ((static_cast<int32_t>(this->reg_SP) + static_cast<int32_t>(static_cast<int8_t>(this->get_data8()))) & 65535)) & 16) == 16));
    this->set_flag_C(((((static_cast<int32_t>(this->reg_SP) ^ static_cast<int32_t>(static_cast<int8_t>(this->get_data8()))) ^ ((static_cast<int32_t>(this->reg_SP) + static_cast<int32_t>(static_cast<int8_t>(this->get_data8()))) & 65535)) & 256) == 256));
}

auto ::GBSPlayer::GameBoyCPU::LD_SP_HL() -> void {
    (this->reg_SP = this->get_reg_HL());
}

auto ::GBSPlayer::GameBoyCPU::LD_A_d8() -> void {
    (this->reg_A = this->get_data8());
}

auto ::GBSPlayer::GameBoyCPU::LD_B_d8() -> void {
    (this->reg_B = this->get_data8());
}

auto ::GBSPlayer::GameBoyCPU::LD_C_d8() -> void {
    (this->reg_C = this->get_data8());
}

auto ::GBSPlayer::GameBoyCPU::LD_D_d8() -> void {
    (this->reg_D = this->get_data8());
}

auto ::GBSPlayer::GameBoyCPU::LD_E_d8() -> void {
    (this->reg_E = this->get_data8());
}

auto ::GBSPlayer::GameBoyCPU::LD_H_d8() -> void {
    (this->reg_H = this->get_data8());
}

auto ::GBSPlayer::GameBoyCPU::LD_L_d8() -> void {
    (this->reg_L = this->get_data8());
}

auto ::GBSPlayer::GameBoyCPU::LD_aHL_A() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_aHL_B() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->reg_B);
}

auto ::GBSPlayer::GameBoyCPU::LD_aHL_C() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->reg_C);
}

auto ::GBSPlayer::GameBoyCPU::LD_aHL_D() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->reg_D);
}

auto ::GBSPlayer::GameBoyCPU::LD_aHL_E() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->reg_E);
}

auto ::GBSPlayer::GameBoyCPU::LD_aHL_H() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->reg_H);
}

auto ::GBSPlayer::GameBoyCPU::LD_aHL_L() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->reg_L);
}

auto ::GBSPlayer::GameBoyCPU::LD_A_A() -> void {
}

auto ::GBSPlayer::GameBoyCPU::LD_A_B() -> void {
    (this->reg_A = this->reg_B);
}

auto ::GBSPlayer::GameBoyCPU::LD_A_C() -> void {
    (this->reg_A = this->reg_C);
}

auto ::GBSPlayer::GameBoyCPU::LD_A_D() -> void {
    (this->reg_A = this->reg_D);
}

auto ::GBSPlayer::GameBoyCPU::LD_A_E() -> void {
    (this->reg_A = this->reg_E);
}

auto ::GBSPlayer::GameBoyCPU::LD_A_H() -> void {
    (this->reg_A = this->reg_H);
}

auto ::GBSPlayer::GameBoyCPU::LD_A_L() -> void {
    (this->reg_A = this->reg_L);
}

auto ::GBSPlayer::GameBoyCPU::LD_A_aHL() -> void {
    (this->reg_A = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())));
}

auto ::GBSPlayer::GameBoyCPU::LD_B_A() -> void {
    (this->reg_B = this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_B_B() -> void {
}

auto ::GBSPlayer::GameBoyCPU::LD_B_C() -> void {
    (this->reg_B = this->reg_C);
}

auto ::GBSPlayer::GameBoyCPU::LD_B_D() -> void {
    (this->reg_B = this->reg_D);
}

auto ::GBSPlayer::GameBoyCPU::LD_B_E() -> void {
    (this->reg_B = this->reg_E);
}

auto ::GBSPlayer::GameBoyCPU::LD_B_H() -> void {
    (this->reg_B = this->reg_H);
}

auto ::GBSPlayer::GameBoyCPU::LD_B_L() -> void {
    (this->reg_B = this->reg_L);
}

auto ::GBSPlayer::GameBoyCPU::LD_B_aHL() -> void {
    (this->reg_B = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())));
}

auto ::GBSPlayer::GameBoyCPU::LD_C_A() -> void {
    (this->reg_C = this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_C_B() -> void {
    (this->reg_C = this->reg_B);
}

auto ::GBSPlayer::GameBoyCPU::LD_C_C() -> void {
}

auto ::GBSPlayer::GameBoyCPU::LD_C_D() -> void {
    (this->reg_C = this->reg_D);
}

auto ::GBSPlayer::GameBoyCPU::LD_C_E() -> void {
    (this->reg_C = this->reg_E);
}

auto ::GBSPlayer::GameBoyCPU::LD_C_H() -> void {
    (this->reg_C = this->reg_H);
}

auto ::GBSPlayer::GameBoyCPU::LD_C_L() -> void {
    (this->reg_C = this->reg_L);
}

auto ::GBSPlayer::GameBoyCPU::LD_C_aHL() -> void {
    (this->reg_C = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())));
}

auto ::GBSPlayer::GameBoyCPU::LD_D_A() -> void {
    (this->reg_D = this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_D_B() -> void {
    (this->reg_D = this->reg_B);
}

auto ::GBSPlayer::GameBoyCPU::LD_D_C() -> void {
    (this->reg_D = this->reg_C);
}

auto ::GBSPlayer::GameBoyCPU::LD_D_D() -> void {
}

auto ::GBSPlayer::GameBoyCPU::LD_D_E() -> void {
    (this->reg_D = this->reg_E);
}

auto ::GBSPlayer::GameBoyCPU::LD_D_H() -> void {
    (this->reg_D = this->reg_H);
}

auto ::GBSPlayer::GameBoyCPU::LD_D_L() -> void {
    (this->reg_D = this->reg_L);
}

auto ::GBSPlayer::GameBoyCPU::LD_D_aHL() -> void {
    (this->reg_D = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())));
}

auto ::GBSPlayer::GameBoyCPU::LD_E_A() -> void {
    (this->reg_E = this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_E_B() -> void {
    (this->reg_E = this->reg_B);
}

auto ::GBSPlayer::GameBoyCPU::LD_E_C() -> void {
    (this->reg_E = this->reg_C);
}

auto ::GBSPlayer::GameBoyCPU::LD_E_D() -> void {
    (this->reg_E = this->reg_D);
}

auto ::GBSPlayer::GameBoyCPU::LD_E_E() -> void {
}

auto ::GBSPlayer::GameBoyCPU::LD_E_H() -> void {
    (this->reg_E = this->reg_H);
}

auto ::GBSPlayer::GameBoyCPU::LD_E_L() -> void {
    (this->reg_E = this->reg_L);
}

auto ::GBSPlayer::GameBoyCPU::LD_E_aHL() -> void {
    (this->reg_E = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())));
}

auto ::GBSPlayer::GameBoyCPU::LD_H_A() -> void {
    (this->reg_H = this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_H_B() -> void {
    (this->reg_H = this->reg_B);
}

auto ::GBSPlayer::GameBoyCPU::LD_H_C() -> void {
    (this->reg_H = this->reg_C);
}

auto ::GBSPlayer::GameBoyCPU::LD_H_D() -> void {
    (this->reg_H = this->reg_D);
}

auto ::GBSPlayer::GameBoyCPU::LD_H_E() -> void {
    (this->reg_H = this->reg_E);
}

auto ::GBSPlayer::GameBoyCPU::LD_H_H() -> void {
}

auto ::GBSPlayer::GameBoyCPU::LD_H_L() -> void {
    (this->reg_H = this->reg_L);
}

auto ::GBSPlayer::GameBoyCPU::LD_H_aHL() -> void {
    (this->reg_H = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())));
}

auto ::GBSPlayer::GameBoyCPU::LD_L_A() -> void {
    (this->reg_L = this->reg_A);
}

auto ::GBSPlayer::GameBoyCPU::LD_L_B() -> void {
    (this->reg_L = this->reg_B);
}

auto ::GBSPlayer::GameBoyCPU::LD_L_C() -> void {
    (this->reg_L = this->reg_C);
}

auto ::GBSPlayer::GameBoyCPU::LD_L_D() -> void {
    (this->reg_L = this->reg_D);
}

auto ::GBSPlayer::GameBoyCPU::LD_L_E() -> void {
    (this->reg_L = this->reg_E);
}

auto ::GBSPlayer::GameBoyCPU::LD_L_H() -> void {
    (this->reg_L = this->reg_H);
}

auto ::GBSPlayer::GameBoyCPU::LD_L_L() -> void {
}

auto ::GBSPlayer::GameBoyCPU::LD_L_aHL() -> void {
    (this->reg_L = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())));
}

auto ::GBSPlayer::GameBoyCPU::INC_A() -> void {
    (this->reg_A++);
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) == 0));
}

auto ::GBSPlayer::GameBoyCPU::INC_B() -> void {
    (this->reg_B++);
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(false);
    this->set_flag_H(((static_cast<int32_t>(this->reg_B) & 15) == 0));
}

auto ::GBSPlayer::GameBoyCPU::INC_C() -> void {
    (this->reg_C++);
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(false);
    this->set_flag_H(((static_cast<int32_t>(this->reg_C) & 15) == 0));
}

auto ::GBSPlayer::GameBoyCPU::INC_D() -> void {
    (this->reg_D++);
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(false);
    this->set_flag_H(((static_cast<int32_t>(this->reg_D) & 15) == 0));
}

auto ::GBSPlayer::GameBoyCPU::INC_E() -> void {
    (this->reg_E++);
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(false);
    this->set_flag_H(((static_cast<int32_t>(this->reg_E) & 15) == 0));
}

auto ::GBSPlayer::GameBoyCPU::INC_H() -> void {
    (this->reg_H++);
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(false);
    this->set_flag_H(((static_cast<int32_t>(this->reg_H) & 15) == 0));
}

auto ::GBSPlayer::GameBoyCPU::INC_L() -> void {
    (this->reg_L++);
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(false);
    this->set_flag_H(((static_cast<int32_t>(this->reg_L) & 15) == 0));
}

auto ::GBSPlayer::GameBoyCPU::INC_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) + 1);
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(false);
    this->set_flag_H(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 15) == 0));
}

auto ::GBSPlayer::GameBoyCPU::INC_BC() -> void {
    this->set_reg_BC(this->get_reg_BC() + 1);
}

auto ::GBSPlayer::GameBoyCPU::INC_DE() -> void {
    this->set_reg_DE(this->get_reg_DE() + 1);
}

auto ::GBSPlayer::GameBoyCPU::INC_HL() -> void {
    this->set_reg_HL(this->get_reg_HL() + 1);
}

auto ::GBSPlayer::GameBoyCPU::INC_SP() -> void {
    (this->reg_SP++);
}

auto ::GBSPlayer::GameBoyCPU::DEC_A() -> void {
    (this->reg_A--);
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) == 15));
}

auto ::GBSPlayer::GameBoyCPU::DEC_B() -> void {
    (this->reg_B--);
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_B) & 15) == 15));
}

auto ::GBSPlayer::GameBoyCPU::DEC_C() -> void {
    (this->reg_C--);
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_C) & 15) == 15));
}

auto ::GBSPlayer::GameBoyCPU::DEC_D() -> void {
    (this->reg_D--);
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_D) & 15) == 15));
}

auto ::GBSPlayer::GameBoyCPU::DEC_E() -> void {
    (this->reg_E--);
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_E) & 15) == 15));
}

auto ::GBSPlayer::GameBoyCPU::DEC_H() -> void {
    (this->reg_H--);
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_H) & 15) == 15));
}

auto ::GBSPlayer::GameBoyCPU::DEC_L() -> void {
    (this->reg_L--);
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_L) & 15) == 15));
}

auto ::GBSPlayer::GameBoyCPU::DEC_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) - 1);
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 15) == 15));
}

auto ::GBSPlayer::GameBoyCPU::DEC_BC() -> void {
    this->set_reg_BC(this->get_reg_BC() - 1);
}

auto ::GBSPlayer::GameBoyCPU::DEC_DE() -> void {
    this->set_reg_DE(this->get_reg_DE() - 1);
}

auto ::GBSPlayer::GameBoyCPU::DEC_HL() -> void {
    this->set_reg_HL(this->get_reg_HL() - 1);
}

auto ::GBSPlayer::GameBoyCPU::DEC_SP() -> void {
    (this->reg_SP--);
}

auto ::GBSPlayer::GameBoyCPU::ADD_A_A() -> void {
    this->set_flag_H((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_A) & 15)) > 15));
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_A)) > 255));
    (this->reg_A += static_cast<int32_t>(this->reg_A));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_A_B() -> void {
    this->set_flag_H((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_B) & 15)) > 15));
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_B)) > 255));
    (this->reg_A += static_cast<int32_t>(this->reg_B));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_A_C() -> void {
    this->set_flag_H((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_C) & 15)) > 15));
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_C)) > 255));
    (this->reg_A += static_cast<int32_t>(this->reg_C));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_A_D() -> void {
    this->set_flag_H((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_D) & 15)) > 15));
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_D)) > 255));
    (this->reg_A += static_cast<int32_t>(this->reg_D));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_A_E() -> void {
    this->set_flag_H((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_E) & 15)) > 15));
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_E)) > 255));
    (this->reg_A += static_cast<int32_t>(this->reg_E));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_A_H() -> void {
    this->set_flag_H((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_H) & 15)) > 15));
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_H)) > 255));
    (this->reg_A += static_cast<int32_t>(this->reg_H));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_A_L() -> void {
    this->set_flag_H((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_L) & 15)) > 15));
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_L)) > 255));
    (this->reg_A += static_cast<int32_t>(this->reg_L));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_A_d8() -> void {
    this->set_flag_H((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->get_data8()) & 15)) > 15));
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->get_data8())) > 255));
    (this->reg_A += static_cast<int32_t>(this->get_data8()));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_A_aHL() -> void {
    this->set_flag_H((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 15)) > 15));
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())))) > 255));
    (this->reg_A += static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_SP_r8() -> void {
    this->set_flag_Z(false);
    this->set_flag_N(false);
    this->set_flag_H(((((static_cast<int32_t>(this->reg_SP) ^ static_cast<int32_t>(static_cast<int8_t>(this->get_data8()))) ^ ((static_cast<int32_t>(this->reg_SP) + static_cast<int32_t>(static_cast<int8_t>(this->get_data8()))) & 65535)) & 16) == 16));
    this->set_flag_C(((((static_cast<int32_t>(this->reg_SP) ^ static_cast<int32_t>(static_cast<int8_t>(this->get_data8()))) ^ ((static_cast<int32_t>(this->reg_SP) + static_cast<int32_t>(static_cast<int8_t>(this->get_data8()))) & 65535)) & 256) == 256));
    (this->reg_SP = static_cast<uint16_t>((static_cast<int32_t>(this->reg_SP) + static_cast<int32_t>(static_cast<int8_t>(this->get_data8())))));
}

auto ::GBSPlayer::GameBoyCPU::ADC_A_A() -> void {
    int32_t sum = ((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_A)) + (this->get_flag_C() ? 1 : 0));
    this->set_flag_H(((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_A) & 15)) + (this->get_flag_C() ? 1 : 0)) > 15));
    this->set_flag_C((sum > 255));
    (this->reg_A = static_cast<uint8_t>(sum));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADC_A_B() -> void {
    int32_t sum = ((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_B)) + (this->get_flag_C() ? 1 : 0));
    this->set_flag_H(((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_B) & 15)) + (this->get_flag_C() ? 1 : 0)) > 15));
    this->set_flag_C((sum > 255));
    (this->reg_A = static_cast<uint8_t>(sum));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADC_A_C() -> void {
    int32_t sum = ((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_C)) + (this->get_flag_C() ? 1 : 0));
    this->set_flag_H(((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_C) & 15)) + (this->get_flag_C() ? 1 : 0)) > 15));
    this->set_flag_C((sum > 255));
    (this->reg_A = static_cast<uint8_t>(sum));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADC_A_D() -> void {
    int32_t sum = ((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_D)) + (this->get_flag_C() ? 1 : 0));
    this->set_flag_H(((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_D) & 15)) + (this->get_flag_C() ? 1 : 0)) > 15));
    this->set_flag_C((sum > 255));
    (this->reg_A = static_cast<uint8_t>(sum));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADC_A_E() -> void {
    int32_t sum = ((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_E)) + (this->get_flag_C() ? 1 : 0));
    this->set_flag_H(((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_E) & 15)) + (this->get_flag_C() ? 1 : 0)) > 15));
    this->set_flag_C((sum > 255));
    (this->reg_A = static_cast<uint8_t>(sum));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADC_A_H() -> void {
    int32_t sum = ((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_H)) + (this->get_flag_C() ? 1 : 0));
    this->set_flag_H(((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_H) & 15)) + (this->get_flag_C() ? 1 : 0)) > 15));
    this->set_flag_C((sum > 255));
    (this->reg_A = static_cast<uint8_t>(sum));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADC_A_L() -> void {
    int32_t sum = ((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->reg_L)) + (this->get_flag_C() ? 1 : 0));
    this->set_flag_H(((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->reg_L) & 15)) + (this->get_flag_C() ? 1 : 0)) > 15));
    this->set_flag_C((sum > 255));
    (this->reg_A = static_cast<uint8_t>(sum));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADC_A_d8() -> void {
    int32_t sum = ((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->get_data8())) + (this->get_flag_C() ? 1 : 0));
    this->set_flag_H(((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->get_data8()) & 15)) + (this->get_flag_C() ? 1 : 0)) > 15));
    this->set_flag_C((sum > 255));
    (this->reg_A = static_cast<uint8_t>(sum));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADC_A_aHL() -> void {
    int32_t sum = ((static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())))) + (this->get_flag_C() ? 1 : 0));
    this->set_flag_H(((((static_cast<int32_t>(this->reg_A) & 15) + (static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 15)) + (this->get_flag_C() ? 1 : 0)) > 15));
    this->set_flag_C((sum > 255));
    (this->reg_A = static_cast<uint8_t>(sum));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
}

auto ::GBSPlayer::GameBoyCPU::ADD_HL_BC() -> void {
    this->set_flag_N(false);
    this->set_flag_H((((static_cast<int32_t>(this->get_reg_HL()) & 4095) + (static_cast<int32_t>(this->get_reg_BC()) & 4095)) > 4095));
    this->set_flag_C(((static_cast<int32_t>(this->get_reg_HL()) + static_cast<int32_t>(this->get_reg_BC())) > 65535));
    this->set_reg_HL(static_cast<uint16_t>(this->get_reg_HL() + static_cast<int32_t>(this->get_reg_BC())));
}

auto ::GBSPlayer::GameBoyCPU::ADD_HL_DE() -> void {
    this->set_flag_N(false);
    this->set_flag_H((((static_cast<int32_t>(this->get_reg_HL()) & 4095) + (static_cast<int32_t>(this->get_reg_DE()) & 4095)) > 4095));
    this->set_flag_C(((static_cast<int32_t>(this->get_reg_HL()) + static_cast<int32_t>(this->get_reg_DE())) > 65535));
    this->set_reg_HL(static_cast<uint16_t>(this->get_reg_HL() + static_cast<int32_t>(this->get_reg_DE())));
}

auto ::GBSPlayer::GameBoyCPU::ADD_HL_HL() -> void {
    this->set_flag_N(false);
    this->set_flag_H((((static_cast<int32_t>(this->get_reg_HL()) & 4095) + (static_cast<int32_t>(this->get_reg_HL()) & 4095)) > 4095));
    this->set_flag_C(((static_cast<int32_t>(this->get_reg_HL()) + static_cast<int32_t>(this->get_reg_HL())) > 65535));
    this->set_reg_HL(static_cast<uint16_t>(this->get_reg_HL() + static_cast<int32_t>(this->get_reg_HL())));
}

auto ::GBSPlayer::GameBoyCPU::ADD_HL_SP() -> void {
    this->set_flag_N(false);
    this->set_flag_H((((static_cast<int32_t>(this->get_reg_HL()) & 4095) + (static_cast<int32_t>(this->reg_SP) & 4095)) > 4095));
    this->set_flag_C(((static_cast<int32_t>(this->get_reg_HL()) + static_cast<int32_t>(this->reg_SP)) > 65535));
    this->set_reg_HL(static_cast<uint16_t>(this->get_reg_HL() + static_cast<int32_t>(this->reg_SP)));
}

auto ::GBSPlayer::GameBoyCPU::SUB_A() -> void {
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_A) & 15)));
    this->set_flag_C(false);
    (this->reg_A -= static_cast<int32_t>(this->reg_A));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SUB_B() -> void {
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_B) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_B)));
    (this->reg_A -= static_cast<int32_t>(this->reg_B));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SUB_C() -> void {
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_C) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_C)));
    (this->reg_A -= static_cast<int32_t>(this->reg_C));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SUB_D() -> void {
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_D) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_D)));
    (this->reg_A -= static_cast<int32_t>(this->reg_D));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SUB_E() -> void {
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_E) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_E)));
    (this->reg_A -= static_cast<int32_t>(this->reg_E));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SUB_H() -> void {
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_H) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_H)));
    (this->reg_A -= static_cast<int32_t>(this->reg_H));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SUB_L() -> void {
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_L) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_L)));
    (this->reg_A -= static_cast<int32_t>(this->reg_L));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SUB_d8() -> void {
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->get_data8()) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->get_data8())));
    (this->reg_A -= static_cast<int32_t>(this->get_data8()));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SUB_aHL() -> void {
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())))));
    (this->reg_A -= static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SBC_A_A() -> void {
    int32_t temp = (static_cast<int32_t>(this->reg_A) + static_cast<int32_t>(this->get_flag_CBit()));
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < ((static_cast<int32_t>(this->reg_A) & 15) + static_cast<int32_t>(this->get_flag_CBit()))));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < temp));
    (this->reg_A -= static_cast<int32_t>(static_cast<uint8_t>(temp)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SBC_A_B() -> void {
    int32_t temp = (static_cast<int32_t>(this->reg_B) + static_cast<int32_t>(this->get_flag_CBit()));
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < ((static_cast<int32_t>(this->reg_B) & 15) + static_cast<int32_t>(this->get_flag_CBit()))));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < temp));
    (this->reg_A -= static_cast<int32_t>(static_cast<uint8_t>(temp)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SBC_A_C() -> void {
    int32_t temp = (static_cast<int32_t>(this->reg_C) + static_cast<int32_t>(this->get_flag_CBit()));
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < ((static_cast<int32_t>(this->reg_C) & 15) + static_cast<int32_t>(this->get_flag_CBit()))));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < temp));
    (this->reg_A -= static_cast<int32_t>(static_cast<uint8_t>(temp)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SBC_A_D() -> void {
    int32_t temp = (static_cast<int32_t>(this->reg_D) + static_cast<int32_t>(this->get_flag_CBit()));
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < ((static_cast<int32_t>(this->reg_D) & 15) + static_cast<int32_t>(this->get_flag_CBit()))));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < temp));
    (this->reg_A -= static_cast<int32_t>(static_cast<uint8_t>(temp)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SBC_A_E() -> void {
    int32_t temp = (static_cast<int32_t>(this->reg_E) + static_cast<int32_t>(this->get_flag_CBit()));
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < ((static_cast<int32_t>(this->reg_E) & 15) + static_cast<int32_t>(this->get_flag_CBit()))));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < temp));
    (this->reg_A -= static_cast<int32_t>(static_cast<uint8_t>(temp)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SBC_A_H() -> void {
    int32_t temp = (static_cast<int32_t>(this->reg_H) + static_cast<int32_t>(this->get_flag_CBit()));
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < ((static_cast<int32_t>(this->reg_H) & 15) + static_cast<int32_t>(this->get_flag_CBit()))));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < temp));
    (this->reg_A -= static_cast<int32_t>(static_cast<uint8_t>(temp)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SBC_A_L() -> void {
    int32_t temp = (static_cast<int32_t>(this->reg_L) + static_cast<int32_t>(this->get_flag_CBit()));
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < ((static_cast<int32_t>(this->reg_L) & 15) + static_cast<int32_t>(this->get_flag_CBit()))));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < temp));
    (this->reg_A -= static_cast<int32_t>(static_cast<uint8_t>(temp)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SBC_A_d8() -> void {
    int32_t temp = (static_cast<int32_t>(this->get_data8()) + static_cast<int32_t>(this->get_flag_CBit()));
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < ((static_cast<int32_t>(this->get_data8()) & 15) + static_cast<int32_t>(this->get_flag_CBit()))));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < temp));
    (this->reg_A -= static_cast<int32_t>(static_cast<uint8_t>(temp)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::SBC_A_aHL() -> void {
    int32_t temp = (static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) + static_cast<int32_t>(this->get_flag_CBit()));
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < ((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 15) + static_cast<int32_t>(this->get_flag_CBit()))));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < temp));
    (this->reg_A = static_cast<uint8_t>((static_cast<int32_t>(this->reg_A) - temp)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(true);
}

auto ::GBSPlayer::GameBoyCPU::AND_A() -> void {
    (this->reg_A &= static_cast<int32_t>(this->reg_A));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::AND_B() -> void {
    (this->reg_A &= static_cast<int32_t>(this->reg_B));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::AND_C() -> void {
    (this->reg_A &= static_cast<int32_t>(this->reg_C));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::AND_D() -> void {
    (this->reg_A &= static_cast<int32_t>(this->reg_D));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::AND_E() -> void {
    (this->reg_A &= static_cast<int32_t>(this->reg_E));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::AND_H() -> void {
    (this->reg_A &= static_cast<int32_t>(this->reg_H));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::AND_L() -> void {
    (this->reg_A &= static_cast<int32_t>(this->reg_L));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::AND_d8() -> void {
    (this->reg_A &= static_cast<int32_t>(this->get_data8()));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::AND_aHL() -> void {
    (this->reg_A &= static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::OR_A() -> void {
    (this->reg_A |= static_cast<int32_t>(this->reg_A));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::OR_B() -> void {
    (this->reg_A |= static_cast<int32_t>(this->reg_B));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::OR_C() -> void {
    (this->reg_A |= static_cast<int32_t>(this->reg_C));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::OR_D() -> void {
    (this->reg_A |= static_cast<int32_t>(this->reg_D));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::OR_E() -> void {
    (this->reg_A |= static_cast<int32_t>(this->reg_E));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::OR_H() -> void {
    (this->reg_A |= static_cast<int32_t>(this->reg_H));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::OR_L() -> void {
    (this->reg_A |= static_cast<int32_t>(this->reg_L));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::OR_d8() -> void {
    (this->reg_A |= static_cast<int32_t>(this->get_data8()));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::OR_aHL() -> void {
    (this->reg_A |= static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::XOR_A() -> void {
    (this->reg_A ^= static_cast<int32_t>(this->reg_A));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::XOR_B() -> void {
    (this->reg_A ^= static_cast<int32_t>(this->reg_B));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::XOR_C() -> void {
    (this->reg_A ^= static_cast<int32_t>(this->reg_C));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::XOR_D() -> void {
    (this->reg_A ^= static_cast<int32_t>(this->reg_D));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::XOR_E() -> void {
    (this->reg_A ^= static_cast<int32_t>(this->reg_E));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::XOR_H() -> void {
    (this->reg_A ^= static_cast<int32_t>(this->reg_H));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::XOR_L() -> void {
    (this->reg_A ^= static_cast<int32_t>(this->reg_L));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::XOR_d8() -> void {
    (this->reg_A ^= static_cast<int32_t>(this->get_data8()));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::XOR_aHL() -> void {
    (this->reg_A ^= static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::CP_A() -> void {
    this->set_flag_Z(true);
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_A) & 15)));
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::CP_B() -> void {
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == static_cast<int32_t>(this->reg_B)));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_B) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_B)));
}

auto ::GBSPlayer::GameBoyCPU::CP_C() -> void {
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == static_cast<int32_t>(this->reg_C)));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_C) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_C)));
}

auto ::GBSPlayer::GameBoyCPU::CP_D() -> void {
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == static_cast<int32_t>(this->reg_D)));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_D) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_D)));
}

auto ::GBSPlayer::GameBoyCPU::CP_E() -> void {
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == static_cast<int32_t>(this->reg_E)));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_E) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_E)));
}

auto ::GBSPlayer::GameBoyCPU::CP_H() -> void {
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == static_cast<int32_t>(this->reg_H)));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_H) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_H)));
}

auto ::GBSPlayer::GameBoyCPU::CP_L() -> void {
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == static_cast<int32_t>(this->reg_L)));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->reg_L) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->reg_L)));
}

auto ::GBSPlayer::GameBoyCPU::CP_d8() -> void {
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == static_cast<int32_t>(this->get_data8())));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->get_data8()) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->get_data8())));
}

auto ::GBSPlayer::GameBoyCPU::CP_aHL() -> void {
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())))));
    this->set_flag_N(true);
    this->set_flag_H(((static_cast<int32_t>(this->reg_A) & 15) < (static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 15)));
    this->set_flag_C((static_cast<int32_t>(this->reg_A) < static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())))));
}

auto ::GBSPlayer::GameBoyCPU::DAA() -> void {
    int32_t temp = static_cast<int32_t>(this->reg_A);
    if ((!this->get_flag_N()))
    {
        if ((this->get_flag_H() || ((temp & 15) > 9)))
        {
            (temp += 6);
        }
        if ((this->get_flag_C() || (temp > 159)))
        {
            (temp += 96);
        }
    }
    else
    {
        if (this->get_flag_H())
        {
            (temp = ((temp - 6) & 255));
        }
        if (this->get_flag_C())
        {
            (temp -= 96);
        }
    }
    this->set_flag_H(false);
    this->set_flag_Z(((temp & 255) == 0));
    if (((temp & 256) == 256))
    {
        this->set_flag_C(true);
    }
    (temp &= 255);
    (this->reg_A = static_cast<uint8_t>(temp));
}

auto ::GBSPlayer::GameBoyCPU::CPL() -> void {
    (this->reg_A = static_cast<uint8_t>((~static_cast<int32_t>(this->reg_A))));
    this->set_flag_N(true);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::SCF() -> void {
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(true);
}

auto ::GBSPlayer::GameBoyCPU::CCF() -> void {
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C((!this->get_flag_C()));
}

auto ::GBSPlayer::GameBoyCPU::JP_a16() -> void {
    (this->reg_PC = this->get_data16());
}

auto ::GBSPlayer::GameBoyCPU::JP_aHL() -> void {
    (this->reg_PC = this->get_reg_HL());
}

auto ::GBSPlayer::GameBoyCPU::JP_NZ_a16() -> void {
    if ((!this->get_flag_Z()))
    {
        this->JP_a16();
        (this->cycleCount += 4);
    }
}

auto ::GBSPlayer::GameBoyCPU::JP_Z_a16() -> void {
    if (this->get_flag_Z())
    {
        this->JP_a16();
        (this->cycleCount += 4);
    }
}

auto ::GBSPlayer::GameBoyCPU::JP_NC_a16() -> void {
    if ((!this->get_flag_C()))
    {
        this->JP_a16();
        (this->cycleCount += 4);
    }
}

auto ::GBSPlayer::GameBoyCPU::JP_C_a16() -> void {
    if (this->get_flag_C())
    {
        this->JP_a16();
        (this->cycleCount += 4);
    }
}

auto ::GBSPlayer::GameBoyCPU::JR_d8() -> void {
    (this->reg_PC = static_cast<uint16_t>((static_cast<int32_t>(this->reg_PC) + static_cast<int32_t>(static_cast<int8_t>(this->get_data8())))));
}

auto ::GBSPlayer::GameBoyCPU::JR_NZ_a8() -> void {
    if ((!this->get_flag_Z()))
    {
        this->JR_d8();
        (this->cycleCount += 4);
    }
}

auto ::GBSPlayer::GameBoyCPU::JR_Z_a8() -> void {
    if (this->get_flag_Z())
    {
        this->JR_d8();
        (this->cycleCount += 4);
    }
}

auto ::GBSPlayer::GameBoyCPU::JR_NC_a8() -> void {
    if ((!this->get_flag_C()))
    {
        this->JR_d8();
        (this->cycleCount += 4);
    }
}

auto ::GBSPlayer::GameBoyCPU::JR_C_a8() -> void {
    if (this->get_flag_C())
    {
        this->JR_d8();
        (this->cycleCount += 4);
    }
}

auto ::GBSPlayer::GameBoyCPU::POP_AF() -> void {
    (this->reg_F = static_cast<uint8_t>(([&]() { auto __t1 = static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++)))); auto __t2 = 240; return (__t1 & __t2); }())));
    (this->reg_A = this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++))));
}

auto ::GBSPlayer::GameBoyCPU::POP_BC() -> void {
    (this->reg_C = this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++))));
    (this->reg_B = this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++))));
}

auto ::GBSPlayer::GameBoyCPU::POP_DE() -> void {
    (this->reg_E = this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++))));
    (this->reg_D = this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++))));
}

auto ::GBSPlayer::GameBoyCPU::POP_HL() -> void {
    (this->reg_L = this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++))));
    (this->reg_H = this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++))));
}

auto ::GBSPlayer::GameBoyCPU::PUSH_AF() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), this->reg_A);
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), this->reg_F);
}

auto ::GBSPlayer::GameBoyCPU::PUSH_BC() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), this->reg_B);
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), this->reg_C);
}

auto ::GBSPlayer::GameBoyCPU::PUSH_DE() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), this->reg_D);
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), this->reg_E);
}

auto ::GBSPlayer::GameBoyCPU::PUSH_HL() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), this->reg_H);
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), this->reg_L);
}

auto ::GBSPlayer::GameBoyCPU::RET() -> void {
    (this->reg_PC = static_cast<uint16_t>(([&]() { auto __t3 = static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++)))); auto __t4 = ([&]() { auto __t1 = static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>((this->reg_SP++)))); auto __t2 = 8; return (__t1 << __t2); }()); return (__t3 | __t4); }())));
}

auto ::GBSPlayer::GameBoyCPU::RET_NZ() -> void {
    if ((!this->get_flag_Z()))
    {
        this->RET();
        (this->cycleCount += 12);
    }
}

auto ::GBSPlayer::GameBoyCPU::RET_Z() -> void {
    if (this->get_flag_Z())
    {
        this->RET();
        (this->cycleCount += 12);
    }
}

auto ::GBSPlayer::GameBoyCPU::RET_NC() -> void {
    if ((!this->get_flag_C()))
    {
        this->RET();
        (this->cycleCount += 12);
    }
}

auto ::GBSPlayer::GameBoyCPU::RET_C() -> void {
    if (this->get_flag_C())
    {
        this->RET();
        (this->cycleCount += 12);
    }
}

auto ::GBSPlayer::GameBoyCPU::RETI() -> void {
    this->RET();
    this->EI();
}

auto ::GBSPlayer::GameBoyCPU::CALL_a16() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) >> 8)));
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) & 255)));
    (this->reg_PC = this->get_data16());
}

auto ::GBSPlayer::GameBoyCPU::CALL_NZ_a16() -> void {
    if ((!this->get_flag_Z()))
    {
        this->CALL_a16();
        (this->cycleCount += 12);
    }
}

auto ::GBSPlayer::GameBoyCPU::CALL_Z_a16() -> void {
    if (this->get_flag_Z())
    {
        this->CALL_a16();
        (this->cycleCount += 12);
    }
}

auto ::GBSPlayer::GameBoyCPU::CALL_NC_a16() -> void {
    if ((!this->get_flag_C()))
    {
        this->CALL_a16();
        (this->cycleCount += 12);
    }
}

auto ::GBSPlayer::GameBoyCPU::CALL_C_a16() -> void {
    if (this->get_flag_C())
    {
        this->CALL_a16();
        (this->cycleCount += 12);
    }
}

auto ::GBSPlayer::GameBoyCPU::RST_00H() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) >> 8)));
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) & 255)));
    (this->reg_PC = static_cast<uint16_t>((0 + static_cast<int32_t>(this->_cartridge->LoadAddress))));
}

auto ::GBSPlayer::GameBoyCPU::RST_08H() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) >> 8)));
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) & 255)));
    (this->reg_PC = static_cast<uint16_t>((8 + static_cast<int32_t>(this->_cartridge->LoadAddress))));
}

auto ::GBSPlayer::GameBoyCPU::RST_10H() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) >> 8)));
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) & 255)));
    (this->reg_PC = static_cast<uint16_t>((16 + static_cast<int32_t>(this->_cartridge->LoadAddress))));
}

auto ::GBSPlayer::GameBoyCPU::RST_18H() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) >> 8)));
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) & 255)));
    (this->reg_PC = static_cast<uint16_t>((24 + static_cast<int32_t>(this->_cartridge->LoadAddress))));
}

auto ::GBSPlayer::GameBoyCPU::RST_20H() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) >> 8)));
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) & 255)));
    (this->reg_PC = static_cast<uint16_t>((32 + static_cast<int32_t>(this->_cartridge->LoadAddress))));
}

auto ::GBSPlayer::GameBoyCPU::RST_28H() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) >> 8)));
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) & 255)));
    (this->reg_PC = static_cast<uint16_t>((40 + static_cast<int32_t>(this->_cartridge->LoadAddress))));
}

auto ::GBSPlayer::GameBoyCPU::RST_30H() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) >> 8)));
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) & 255)));
    (this->reg_PC = static_cast<uint16_t>((48 + static_cast<int32_t>(this->_cartridge->LoadAddress))));
}

auto ::GBSPlayer::GameBoyCPU::RST_38H() -> void {
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) >> 8)));
    this->_memory->set_Item(static_cast<int32_t>((--this->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->reg_PC) & 255)));
    (this->reg_PC = static_cast<uint16_t>((56 + static_cast<int32_t>(this->_cartridge->LoadAddress))));
}

auto ::GBSPlayer::GameBoyCPU::RLCA() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) & 128) == 128));
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) << 1) | (static_cast<int32_t>(this->reg_A) >> 7))));
    this->set_flag_Z(false);
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RRCA() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) & 1) == 1));
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) >> 1) | ((static_cast<int32_t>(this->reg_A) & 1) << 7))));
    this->set_flag_Z(false);
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RLA() -> void {
    uint8_t temp = this->reg_A;
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) << 1) | (this->get_flag_C() ? 1 : 0))));
    this->set_flag_Z(false);
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 128) == 128));
}

auto ::GBSPlayer::GameBoyCPU::RRA() -> void {
    uint8_t temp = this->reg_A;
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) >> 1) | (this->get_flag_C() ? 128 : 0))));
    this->set_flag_Z(false);
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 1) == 1));
}

auto ::GBSPlayer::GameBoyCPU::RLC_A() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) & 128) == 128));
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) << 1) | (static_cast<int32_t>(this->reg_A) >> 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RLC_B() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_B) & 128) == 128));
    (this->reg_B = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_B) << 1) | (static_cast<int32_t>(this->reg_B) >> 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RLC_C() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_C) & 128) == 128));
    (this->reg_C = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_C) << 1) | (static_cast<int32_t>(this->reg_C) >> 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RLC_D() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_D) & 128) == 128));
    (this->reg_D = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_D) << 1) | (static_cast<int32_t>(this->reg_D) >> 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RLC_E() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_E) & 128) == 128));
    (this->reg_E = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_E) << 1) | (static_cast<int32_t>(this->reg_E) >> 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RLC_H() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_H) & 128) == 128));
    (this->reg_H = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_H) << 1) | (static_cast<int32_t>(this->reg_H) >> 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RLC_L() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_L) & 128) == 128));
    (this->reg_L = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_L) << 1) | (static_cast<int32_t>(this->reg_L) >> 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RLC_aHL() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 128) == 128));
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) << 1) | (static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) >> 7))));
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RRC_A() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) & 1) == 1));
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) >> 1) | ((static_cast<int32_t>(this->reg_A) & 1) << 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RRC_B() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_B) & 1) == 1));
    (this->reg_B = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_B) >> 1) | ((static_cast<int32_t>(this->reg_B) & 1) << 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RRC_C() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_C) & 1) == 1));
    (this->reg_C = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_C) >> 1) | ((static_cast<int32_t>(this->reg_C) & 1) << 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RRC_D() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_D) & 1) == 1));
    (this->reg_D = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_D) >> 1) | ((static_cast<int32_t>(this->reg_D) & 1) << 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RRC_E() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_E) & 1) == 1));
    (this->reg_E = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_E) >> 1) | ((static_cast<int32_t>(this->reg_E) & 1) << 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RRC_H() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_H) & 1) == 1));
    (this->reg_H = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_H) >> 1) | ((static_cast<int32_t>(this->reg_H) & 1) << 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RRC_L() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_L) & 1) == 1));
    (this->reg_L = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_L) >> 1) | ((static_cast<int32_t>(this->reg_L) & 1) << 7))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RRC_aHL() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 1) == 1));
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) >> 1) | ((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 1) << 7))));
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RL_A() -> void {
    uint8_t temp = this->reg_A;
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) << 1) | (this->get_flag_C() ? 1 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 128) == 128));
}

auto ::GBSPlayer::GameBoyCPU::RL_B() -> void {
    uint8_t temp = this->reg_B;
    (this->reg_B = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_B) << 1) | (this->get_flag_C() ? 1 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 128) == 128));
}

auto ::GBSPlayer::GameBoyCPU::RL_C() -> void {
    uint8_t temp = this->reg_C;
    (this->reg_C = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_C) << 1) | (this->get_flag_C() ? 1 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 128) == 128));
}

auto ::GBSPlayer::GameBoyCPU::RL_D() -> void {
    uint8_t temp = this->reg_D;
    (this->reg_D = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_D) << 1) | (this->get_flag_C() ? 1 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 128) == 128));
}

auto ::GBSPlayer::GameBoyCPU::RL_E() -> void {
    uint8_t temp = this->reg_E;
    (this->reg_E = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_E) << 1) | (this->get_flag_C() ? 1 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 128) == 128));
}

auto ::GBSPlayer::GameBoyCPU::RL_H() -> void {
    uint8_t temp = this->reg_H;
    (this->reg_H = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_H) << 1) | (this->get_flag_C() ? 1 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 128) == 128));
}

auto ::GBSPlayer::GameBoyCPU::RL_L() -> void {
    uint8_t temp = this->reg_L;
    (this->reg_L = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_L) << 1) | (this->get_flag_C() ? 1 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 128) == 128));
}

auto ::GBSPlayer::GameBoyCPU::RL_aHL() -> void {
    uint8_t temp = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()));
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) << 1) | (this->get_flag_C() ? 1 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 128) == 128));
}

auto ::GBSPlayer::GameBoyCPU::RR_A() -> void {
    uint8_t temp = this->reg_A;
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) >> 1) | (this->get_flag_C() ? 128 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 1) == 1));
}

auto ::GBSPlayer::GameBoyCPU::RR_B() -> void {
    uint8_t temp = this->reg_B;
    (this->reg_B = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_B) >> 1) | (this->get_flag_C() ? 128 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 1) == 1));
}

auto ::GBSPlayer::GameBoyCPU::RR_C() -> void {
    uint8_t temp = this->reg_C;
    (this->reg_C = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_C) >> 1) | (this->get_flag_C() ? 128 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 1) == 1));
}

auto ::GBSPlayer::GameBoyCPU::RR_D() -> void {
    uint8_t temp = this->reg_D;
    (this->reg_D = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_D) >> 1) | (this->get_flag_C() ? 128 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 1) == 1));
}

auto ::GBSPlayer::GameBoyCPU::RR_E() -> void {
    uint8_t temp = this->reg_E;
    (this->reg_E = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_E) >> 1) | (this->get_flag_C() ? 128 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 1) == 1));
}

auto ::GBSPlayer::GameBoyCPU::RR_H() -> void {
    uint8_t temp = this->reg_H;
    (this->reg_H = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_H) >> 1) | (this->get_flag_C() ? 128 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 1) == 1));
}

auto ::GBSPlayer::GameBoyCPU::RR_L() -> void {
    uint8_t temp = this->reg_L;
    (this->reg_L = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_L) >> 1) | (this->get_flag_C() ? 128 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 1) == 1));
}

auto ::GBSPlayer::GameBoyCPU::RR_aHL() -> void {
    uint8_t temp = this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()));
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) >> 1) | (this->get_flag_C() ? 128 : 0))));
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(((static_cast<int32_t>(temp) & 1) == 1));
}

auto ::GBSPlayer::GameBoyCPU::SLA_A() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) & 128) == 128));
    (this->reg_A = static_cast<uint8_t>((static_cast<int32_t>(this->reg_A) << 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SLA_B() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_B) & 128) == 128));
    (this->reg_B = static_cast<uint8_t>((static_cast<int32_t>(this->reg_B) << 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SLA_C() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_C) & 128) == 128));
    (this->reg_C = static_cast<uint8_t>((static_cast<int32_t>(this->reg_C) << 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SLA_D() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_D) & 128) == 128));
    (this->reg_D = static_cast<uint8_t>((static_cast<int32_t>(this->reg_D) << 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SLA_E() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_E) & 128) == 128));
    (this->reg_E = static_cast<uint8_t>((static_cast<int32_t>(this->reg_E) << 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SLA_H() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_H) & 128) == 128));
    (this->reg_H = static_cast<uint8_t>((static_cast<int32_t>(this->reg_H) << 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SLA_L() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_L) & 128) == 128));
    (this->reg_L = static_cast<uint8_t>((static_cast<int32_t>(this->reg_L) << 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SLA_aHL() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 128) == 128));
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) << 1)));
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRA_A() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) & 1) == 1));
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) >> 1) | (static_cast<int32_t>(this->reg_A) & 128))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRA_B() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_B) & 1) == 1));
    (this->reg_B = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_B) >> 1) | (static_cast<int32_t>(this->reg_B) & 128))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRA_C() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_C) & 1) == 1));
    (this->reg_C = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_C) >> 1) | (static_cast<int32_t>(this->reg_C) & 128))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRA_D() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_D) & 1) == 1));
    (this->reg_D = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_D) >> 1) | (static_cast<int32_t>(this->reg_D) & 128))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRA_E() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_E) & 1) == 1));
    (this->reg_E = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_E) >> 1) | (static_cast<int32_t>(this->reg_E) & 128))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRA_H() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_H) & 1) == 1));
    (this->reg_H = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_H) >> 1) | (static_cast<int32_t>(this->reg_H) & 128))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRA_L() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_L) & 1) == 1));
    (this->reg_L = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_L) >> 1) | (static_cast<int32_t>(this->reg_L) & 128))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRA_aHL() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 1) == 1));
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) >> 1) | (static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 128))));
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SWAP_A() -> void {
    (this->reg_A = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_A) >> 4) | (static_cast<int32_t>(this->reg_A) << 4))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::SWAP_B() -> void {
    (this->reg_B = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_B) >> 4) | (static_cast<int32_t>(this->reg_B) << 4))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::SWAP_C() -> void {
    (this->reg_C = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_C) >> 4) | (static_cast<int32_t>(this->reg_C) << 4))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::SWAP_D() -> void {
    (this->reg_D = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_D) >> 4) | (static_cast<int32_t>(this->reg_D) << 4))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::SWAP_E() -> void {
    (this->reg_E = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_E) >> 4) | (static_cast<int32_t>(this->reg_E) << 4))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::SWAP_H() -> void {
    (this->reg_H = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_H) >> 4) | (static_cast<int32_t>(this->reg_H) << 4))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::SWAP_L() -> void {
    (this->reg_L = static_cast<uint8_t>(((static_cast<int32_t>(this->reg_L) >> 4) | (static_cast<int32_t>(this->reg_L) << 4))));
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::SWAP_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) >> 4) | (static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) << 4))));
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
    this->set_flag_C(false);
}

auto ::GBSPlayer::GameBoyCPU::SRL_A() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_A) & 1) == 1));
    (this->reg_A = static_cast<uint8_t>((static_cast<int32_t>(this->reg_A) >> 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_A) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRL_B() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_B) & 1) == 1));
    (this->reg_B = static_cast<uint8_t>((static_cast<int32_t>(this->reg_B) >> 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_B) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRL_C() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_C) & 1) == 1));
    (this->reg_C = static_cast<uint8_t>((static_cast<int32_t>(this->reg_C) >> 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_C) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRL_D() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_D) & 1) == 1));
    (this->reg_D = static_cast<uint8_t>((static_cast<int32_t>(this->reg_D) >> 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_D) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRL_E() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_E) & 1) == 1));
    (this->reg_E = static_cast<uint8_t>((static_cast<int32_t>(this->reg_E) >> 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_E) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRL_H() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_H) & 1) == 1));
    (this->reg_H = static_cast<uint8_t>((static_cast<int32_t>(this->reg_H) >> 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_H) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRL_L() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->reg_L) & 1) == 1));
    (this->reg_L = static_cast<uint8_t>((static_cast<int32_t>(this->reg_L) >> 1)));
    this->set_flag_Z((static_cast<int32_t>(this->reg_L) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::SRL_aHL() -> void {
    this->set_flag_C(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 1) == 1));
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) >> 1)));
    this->set_flag_Z((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) == 0));
    this->set_flag_N(false);
    this->set_flag_H(false);
}

auto ::GBSPlayer::GameBoyCPU::RES_0_A() -> void {
    (this->reg_A &= 254);
}

auto ::GBSPlayer::GameBoyCPU::RES_0_B() -> void {
    (this->reg_B &= 254);
}

auto ::GBSPlayer::GameBoyCPU::RES_0_C() -> void {
    (this->reg_C &= 254);
}

auto ::GBSPlayer::GameBoyCPU::RES_0_D() -> void {
    (this->reg_D &= 254);
}

auto ::GBSPlayer::GameBoyCPU::RES_0_E() -> void {
    (this->reg_E &= 254);
}

auto ::GBSPlayer::GameBoyCPU::RES_0_H() -> void {
    (this->reg_H &= 254);
}

auto ::GBSPlayer::GameBoyCPU::RES_0_L() -> void {
    (this->reg_L &= 254);
}

auto ::GBSPlayer::GameBoyCPU::RES_0_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) & 254));
}

auto ::GBSPlayer::GameBoyCPU::RES_1_A() -> void {
    (this->reg_A &= 253);
}

auto ::GBSPlayer::GameBoyCPU::RES_1_B() -> void {
    (this->reg_B &= 253);
}

auto ::GBSPlayer::GameBoyCPU::RES_1_C() -> void {
    (this->reg_C &= 253);
}

auto ::GBSPlayer::GameBoyCPU::RES_1_D() -> void {
    (this->reg_D &= 253);
}

auto ::GBSPlayer::GameBoyCPU::RES_1_E() -> void {
    (this->reg_E &= 253);
}

auto ::GBSPlayer::GameBoyCPU::RES_1_H() -> void {
    (this->reg_H &= 253);
}

auto ::GBSPlayer::GameBoyCPU::RES_1_L() -> void {
    (this->reg_L &= 253);
}

auto ::GBSPlayer::GameBoyCPU::RES_1_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) & 253));
}

auto ::GBSPlayer::GameBoyCPU::RES_2_A() -> void {
    (this->reg_A &= 251);
}

auto ::GBSPlayer::GameBoyCPU::RES_2_B() -> void {
    (this->reg_B &= 251);
}

auto ::GBSPlayer::GameBoyCPU::RES_2_C() -> void {
    (this->reg_C &= 251);
}

auto ::GBSPlayer::GameBoyCPU::RES_2_D() -> void {
    (this->reg_D &= 251);
}

auto ::GBSPlayer::GameBoyCPU::RES_2_E() -> void {
    (this->reg_E &= 251);
}

auto ::GBSPlayer::GameBoyCPU::RES_2_H() -> void {
    (this->reg_H &= 251);
}

auto ::GBSPlayer::GameBoyCPU::RES_2_L() -> void {
    (this->reg_L &= 251);
}

auto ::GBSPlayer::GameBoyCPU::RES_2_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) & 251));
}

auto ::GBSPlayer::GameBoyCPU::RES_3_A() -> void {
    (this->reg_A &= 247);
}

auto ::GBSPlayer::GameBoyCPU::RES_3_B() -> void {
    (this->reg_B &= 247);
}

auto ::GBSPlayer::GameBoyCPU::RES_3_C() -> void {
    (this->reg_C &= 247);
}

auto ::GBSPlayer::GameBoyCPU::RES_3_D() -> void {
    (this->reg_D &= 247);
}

auto ::GBSPlayer::GameBoyCPU::RES_3_E() -> void {
    (this->reg_E &= 247);
}

auto ::GBSPlayer::GameBoyCPU::RES_3_H() -> void {
    (this->reg_H &= 247);
}

auto ::GBSPlayer::GameBoyCPU::RES_3_L() -> void {
    (this->reg_L &= 247);
}

auto ::GBSPlayer::GameBoyCPU::RES_3_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) & 247));
}

auto ::GBSPlayer::GameBoyCPU::RES_4_A() -> void {
    (this->reg_A &= 239);
}

auto ::GBSPlayer::GameBoyCPU::RES_4_B() -> void {
    (this->reg_B &= 239);
}

auto ::GBSPlayer::GameBoyCPU::RES_4_C() -> void {
    (this->reg_C &= 239);
}

auto ::GBSPlayer::GameBoyCPU::RES_4_D() -> void {
    (this->reg_D &= 239);
}

auto ::GBSPlayer::GameBoyCPU::RES_4_E() -> void {
    (this->reg_E &= 239);
}

auto ::GBSPlayer::GameBoyCPU::RES_4_H() -> void {
    (this->reg_H &= 239);
}

auto ::GBSPlayer::GameBoyCPU::RES_4_L() -> void {
    (this->reg_L &= 239);
}

auto ::GBSPlayer::GameBoyCPU::RES_4_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) & 239));
}

auto ::GBSPlayer::GameBoyCPU::RES_5_A() -> void {
    (this->reg_A &= 223);
}

auto ::GBSPlayer::GameBoyCPU::RES_5_B() -> void {
    (this->reg_B &= 223);
}

auto ::GBSPlayer::GameBoyCPU::RES_5_C() -> void {
    (this->reg_C &= 223);
}

auto ::GBSPlayer::GameBoyCPU::RES_5_D() -> void {
    (this->reg_D &= 223);
}

auto ::GBSPlayer::GameBoyCPU::RES_5_E() -> void {
    (this->reg_E &= 223);
}

auto ::GBSPlayer::GameBoyCPU::RES_5_H() -> void {
    (this->reg_H &= 223);
}

auto ::GBSPlayer::GameBoyCPU::RES_5_L() -> void {
    (this->reg_L &= 223);
}

auto ::GBSPlayer::GameBoyCPU::RES_5_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) & 223));
}

auto ::GBSPlayer::GameBoyCPU::RES_6_A() -> void {
    (this->reg_A &= 191);
}

auto ::GBSPlayer::GameBoyCPU::RES_6_B() -> void {
    (this->reg_B &= 191);
}

auto ::GBSPlayer::GameBoyCPU::RES_6_C() -> void {
    (this->reg_C &= 191);
}

auto ::GBSPlayer::GameBoyCPU::RES_6_D() -> void {
    (this->reg_D &= 191);
}

auto ::GBSPlayer::GameBoyCPU::RES_6_E() -> void {
    (this->reg_E &= 191);
}

auto ::GBSPlayer::GameBoyCPU::RES_6_H() -> void {
    (this->reg_H &= 191);
}

auto ::GBSPlayer::GameBoyCPU::RES_6_L() -> void {
    (this->reg_L &= 191);
}

auto ::GBSPlayer::GameBoyCPU::RES_6_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) & 191));
}

auto ::GBSPlayer::GameBoyCPU::RES_7_A() -> void {
    (this->reg_A &= 127);
}

auto ::GBSPlayer::GameBoyCPU::RES_7_B() -> void {
    (this->reg_B &= 127);
}

auto ::GBSPlayer::GameBoyCPU::RES_7_C() -> void {
    (this->reg_C &= 127);
}

auto ::GBSPlayer::GameBoyCPU::RES_7_D() -> void {
    (this->reg_D &= 127);
}

auto ::GBSPlayer::GameBoyCPU::RES_7_E() -> void {
    (this->reg_E &= 127);
}

auto ::GBSPlayer::GameBoyCPU::RES_7_H() -> void {
    (this->reg_H &= 127);
}

auto ::GBSPlayer::GameBoyCPU::RES_7_L() -> void {
    (this->reg_L &= 127);
}

auto ::GBSPlayer::GameBoyCPU::RES_7_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) & 127));
}

auto ::GBSPlayer::GameBoyCPU::SET_0_A() -> void {
    (this->reg_A |= 1);
}

auto ::GBSPlayer::GameBoyCPU::SET_0_B() -> void {
    (this->reg_B |= 1);
}

auto ::GBSPlayer::GameBoyCPU::SET_0_C() -> void {
    (this->reg_C |= 1);
}

auto ::GBSPlayer::GameBoyCPU::SET_0_D() -> void {
    (this->reg_D |= 1);
}

auto ::GBSPlayer::GameBoyCPU::SET_0_E() -> void {
    (this->reg_E |= 1);
}

auto ::GBSPlayer::GameBoyCPU::SET_0_H() -> void {
    (this->reg_H |= 1);
}

auto ::GBSPlayer::GameBoyCPU::SET_0_L() -> void {
    (this->reg_L |= 1);
}

auto ::GBSPlayer::GameBoyCPU::SET_0_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) | 1));
}

auto ::GBSPlayer::GameBoyCPU::SET_1_A() -> void {
    (this->reg_A |= 2);
}

auto ::GBSPlayer::GameBoyCPU::SET_1_B() -> void {
    (this->reg_B |= 2);
}

auto ::GBSPlayer::GameBoyCPU::SET_1_C() -> void {
    (this->reg_C |= 2);
}

auto ::GBSPlayer::GameBoyCPU::SET_1_D() -> void {
    (this->reg_D |= 2);
}

auto ::GBSPlayer::GameBoyCPU::SET_1_E() -> void {
    (this->reg_E |= 2);
}

auto ::GBSPlayer::GameBoyCPU::SET_1_H() -> void {
    (this->reg_H |= 2);
}

auto ::GBSPlayer::GameBoyCPU::SET_1_L() -> void {
    (this->reg_L |= 2);
}

auto ::GBSPlayer::GameBoyCPU::SET_1_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) | 2));
}

auto ::GBSPlayer::GameBoyCPU::SET_2_A() -> void {
    (this->reg_A |= 4);
}

auto ::GBSPlayer::GameBoyCPU::SET_2_B() -> void {
    (this->reg_B |= 4);
}

auto ::GBSPlayer::GameBoyCPU::SET_2_C() -> void {
    (this->reg_C |= 4);
}

auto ::GBSPlayer::GameBoyCPU::SET_2_D() -> void {
    (this->reg_D |= 4);
}

auto ::GBSPlayer::GameBoyCPU::SET_2_E() -> void {
    (this->reg_E |= 4);
}

auto ::GBSPlayer::GameBoyCPU::SET_2_H() -> void {
    (this->reg_H |= 4);
}

auto ::GBSPlayer::GameBoyCPU::SET_2_L() -> void {
    (this->reg_L |= 4);
}

auto ::GBSPlayer::GameBoyCPU::SET_2_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) | 4));
}

auto ::GBSPlayer::GameBoyCPU::SET_3_A() -> void {
    (this->reg_A |= 8);
}

auto ::GBSPlayer::GameBoyCPU::SET_3_B() -> void {
    (this->reg_B |= 8);
}

auto ::GBSPlayer::GameBoyCPU::SET_3_C() -> void {
    (this->reg_C |= 8);
}

auto ::GBSPlayer::GameBoyCPU::SET_3_D() -> void {
    (this->reg_D |= 8);
}

auto ::GBSPlayer::GameBoyCPU::SET_3_E() -> void {
    (this->reg_E |= 8);
}

auto ::GBSPlayer::GameBoyCPU::SET_3_H() -> void {
    (this->reg_H |= 8);
}

auto ::GBSPlayer::GameBoyCPU::SET_3_L() -> void {
    (this->reg_L |= 8);
}

auto ::GBSPlayer::GameBoyCPU::SET_3_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) | 8));
}

auto ::GBSPlayer::GameBoyCPU::SET_4_A() -> void {
    (this->reg_A |= 16);
}

auto ::GBSPlayer::GameBoyCPU::SET_4_B() -> void {
    (this->reg_B |= 16);
}

auto ::GBSPlayer::GameBoyCPU::SET_4_C() -> void {
    (this->reg_C |= 16);
}

auto ::GBSPlayer::GameBoyCPU::SET_4_D() -> void {
    (this->reg_D |= 16);
}

auto ::GBSPlayer::GameBoyCPU::SET_4_E() -> void {
    (this->reg_E |= 16);
}

auto ::GBSPlayer::GameBoyCPU::SET_4_H() -> void {
    (this->reg_H |= 16);
}

auto ::GBSPlayer::GameBoyCPU::SET_4_L() -> void {
    (this->reg_L |= 16);
}

auto ::GBSPlayer::GameBoyCPU::SET_4_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) | 16));
}

auto ::GBSPlayer::GameBoyCPU::SET_5_A() -> void {
    (this->reg_A |= 32);
}

auto ::GBSPlayer::GameBoyCPU::SET_5_B() -> void {
    (this->reg_B |= 32);
}

auto ::GBSPlayer::GameBoyCPU::SET_5_C() -> void {
    (this->reg_C |= 32);
}

auto ::GBSPlayer::GameBoyCPU::SET_5_D() -> void {
    (this->reg_D |= 32);
}

auto ::GBSPlayer::GameBoyCPU::SET_5_E() -> void {
    (this->reg_E |= 32);
}

auto ::GBSPlayer::GameBoyCPU::SET_5_H() -> void {
    (this->reg_H |= 32);
}

auto ::GBSPlayer::GameBoyCPU::SET_5_L() -> void {
    (this->reg_L |= 32);
}

auto ::GBSPlayer::GameBoyCPU::SET_5_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) | 32));
}

auto ::GBSPlayer::GameBoyCPU::SET_6_A() -> void {
    (this->reg_A |= 64);
}

auto ::GBSPlayer::GameBoyCPU::SET_6_B() -> void {
    (this->reg_B |= 64);
}

auto ::GBSPlayer::GameBoyCPU::SET_6_C() -> void {
    (this->reg_C |= 64);
}

auto ::GBSPlayer::GameBoyCPU::SET_6_D() -> void {
    (this->reg_D |= 64);
}

auto ::GBSPlayer::GameBoyCPU::SET_6_E() -> void {
    (this->reg_E |= 64);
}

auto ::GBSPlayer::GameBoyCPU::SET_6_H() -> void {
    (this->reg_H |= 64);
}

auto ::GBSPlayer::GameBoyCPU::SET_6_L() -> void {
    (this->reg_L |= 64);
}

auto ::GBSPlayer::GameBoyCPU::SET_6_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) | 64));
}

auto ::GBSPlayer::GameBoyCPU::SET_7_A() -> void {
    (this->reg_A |= 128);
}

auto ::GBSPlayer::GameBoyCPU::SET_7_B() -> void {
    (this->reg_B |= 128);
}

auto ::GBSPlayer::GameBoyCPU::SET_7_C() -> void {
    (this->reg_C |= 128);
}

auto ::GBSPlayer::GameBoyCPU::SET_7_D() -> void {
    (this->reg_D |= 128);
}

auto ::GBSPlayer::GameBoyCPU::SET_7_E() -> void {
    (this->reg_E |= 128);
}

auto ::GBSPlayer::GameBoyCPU::SET_7_H() -> void {
    (this->reg_H |= 128);
}

auto ::GBSPlayer::GameBoyCPU::SET_7_L() -> void {
    (this->reg_L |= 128);
}

auto ::GBSPlayer::GameBoyCPU::SET_7_aHL() -> void {
    this->_memory->set_Item(static_cast<int32_t>(this->get_reg_HL()), static_cast<uint8_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL())) | 128));
}

auto ::GBSPlayer::GameBoyCPU::BIT_0_A() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_A) & 1) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_0_B() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_B) & 1) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_0_C() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_C) & 1) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_0_D() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_D) & 1) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_0_E() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_E) & 1) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_0_H() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_H) & 1) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_0_L() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_L) & 1) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_0_aHL() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 1) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_1_A() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_A) & 2) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_1_B() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_B) & 2) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_1_C() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_C) & 2) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_1_D() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_D) & 2) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_1_E() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_E) & 2) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_1_H() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_H) & 2) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_1_L() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_L) & 2) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_1_aHL() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 2) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_2_A() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_A) & 4) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_2_B() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_B) & 4) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_2_C() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_C) & 4) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_2_D() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_D) & 4) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_2_E() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_E) & 4) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_2_H() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_H) & 4) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_2_L() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_L) & 4) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_2_aHL() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 4) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_3_A() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_A) & 8) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_3_B() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_B) & 8) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_3_C() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_C) & 8) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_3_D() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_D) & 8) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_3_E() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_E) & 8) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_3_H() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_H) & 8) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_3_L() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_L) & 8) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_3_aHL() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 8) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_4_A() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_A) & 16) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_4_B() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_B) & 16) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_4_C() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_C) & 16) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_4_D() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_D) & 16) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_4_E() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_E) & 16) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_4_H() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_H) & 16) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_4_L() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_L) & 16) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_4_aHL() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 16) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_5_A() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_A) & 32) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_5_B() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_B) & 32) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_5_C() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_C) & 32) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_5_D() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_D) & 32) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_5_E() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_E) & 32) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_5_H() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_H) & 32) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_5_L() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_L) & 32) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_5_aHL() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 32) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_6_A() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_A) & 64) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_6_B() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_B) & 64) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_6_C() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_C) & 64) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_6_D() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_D) & 64) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_6_E() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_E) & 64) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_6_H() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_H) & 64) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_6_L() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_L) & 64) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_6_aHL() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 64) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_7_A() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_A) & 128) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_7_B() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_B) & 128) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_7_C() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_C) & 128) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_7_D() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_D) & 128) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_7_E() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_E) & 128) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_7_H() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_H) & 128) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_7_L() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->reg_L) & 128) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

auto ::GBSPlayer::GameBoyCPU::BIT_7_aHL() -> void {
    this->set_flag_Z(((static_cast<int32_t>(this->_memory->get_Item(static_cast<int32_t>(this->get_reg_HL()))) & 128) == 0));
    this->set_flag_N(false);
    this->set_flag_H(true);
}

// ---- EnemyPairodd.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Pairodd;
    this->_dropIndex = 4;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1242));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Pairodd;
    this->_dropIndex = 4;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)999, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_centerPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_fieldRectangle).get_Center()).X), static_cast<float>((((this->_fieldRectangle).get_Center()).Y + 8))));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1243), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1000, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->AbsorbPercentage = 0.75f); (__t2->IgnoreInsideCollision = false); (__t2->InsideCollisionEscape = 0.5f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1001, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_teleportCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer>())->__ctor(300))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1002, __t5, [__t5]() -> void { __t5->UpdateSpawn(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreDespawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreDespawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(200, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1003, __t6, [__t6]() -> void { __t6->ToDespawn(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1004, __t7, [__t7]() -> void { __t7->UpdateDespawn(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(600, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1005, __t8, [__t8]() -> void { __t8->ToSpawning(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_shootCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1006, __t9, [__t9]() -> void { __t9->Shoot(); }); }()), true))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(1244), statePreDespawn);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->States->Add(__S(759), stateHidden);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, false, 396); (__t10->OnBurn = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1007, __t11, [__t11]() -> void { __t11->OnBurn(); }); }())); return __t10; }()));
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, animationComponent, 3300, 900); (__t12->ShakeOffset = 1.0f); (__t12->SilentStateChange = false); (__t12->ReturnState = __S(96)); (__t12->OnStun = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1008, __t13, [__t13]() -> void { __t13->OnStun(); }); }())); (__t12->OnStunRelease = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1009, __t14, [__t14]() -> void { __t14->OnStunRelease(); }); }())); return __t12; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1010, __t15, [__t15]() -> void { __t15->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -10.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t18 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1011, __t18, [__t18]() -> ::Microsoft::Xna::Framework::Vector3 { return __t18->CarryInit(); }); }()), ([&]() { auto __t19 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1012, __t19, [__t19](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t19->CarryUpdate(__a0); }); }()), ([&]() { auto __t20 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1013, __t20, [__t20](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t20->CarryThrow(__a0); }); }())); (__t21->IsInstant = true); (__t21->StartGrabbing = ([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)1014, __t22, [__t22]() -> void { __t22->StartGrabbing(); }); }())); (__t21->IsActive = false); return __t21; }()))); this->AddComponent(__t16, __t17); }());
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t23, __t24); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite))); this->AddComponent(__t25, __t26); }());
    ([&]() { auto __t27 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t28 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t30 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t29 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1015, __t29, [__t29](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t29->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t30->ArrowMultiplier = true); (__t30->StunBoomerang = true); return __t30; }()))); this->AddComponent(__t27, __t28); }());
    ([&]() { auto __t31 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t32 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t33 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1016, __t33, [__t33](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t33->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t31, __t32); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t34 = this; return ::System::Delegate<void()>::Method((intptr_t)1017, __t34, [__t34]() -> void { __t34->Update(); }); }()))));
    this->ToIdle();
    this->_shootCountdown->Stop();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_carriableComponent->IsActive = false);
    this->_shootCountdown->Stop();
    (this->_sprite->IsVisible = true);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Pairodd);
    (this->_animator->SpeedMultiplier = 1.0f);
    (this->_isThrown = false);
    this->_aiStunnedState->EndStun();
    this->ToIdle();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::Update() -> void {
    if (this->_isThrown)
    {
        ::Microsoft::Xna::Framework::Vector3 pos = ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() - 7.0f), (this->EntityPosition->get_Y() - 14.0f), this->EntityPosition->Z);
        ::Microsoft::Xna::Framework::Vector3 size = ::Microsoft::Xna::Framework::Vector3(14.0f, 14.0f, 8.0f);
        ::ProjectZ::Base::Box throwBox = ::ProjectZ::Base::Box(pos, size);
        if ((this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (throwBox).get_Center(), throwBox, ::ProjectZ::InGame::Things::HitType::ThrownObject, 2, false, true) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.5f));
            ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.5f));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::ToSpawning() -> void {
    this->_aiComponent->ChangeState(__S(752), false);
    this->_animator->Play_s(__S(752));
    (this->_sprite->IsVisible = true);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    ::Microsoft::Xna::Framework::Vector2 directionToCenter = (this->_centerPosition - this->EntityPosition->get_Position());
    if (((directionToCenter).Length() > 48.0f))
    {
        (directionToCenter).Normalize();
        (directionToCenter *= 56.0f);
    }
    ::Microsoft::Xna::Framework::Vector2 newPosition = (this->_centerPosition + directionToCenter);
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::UpdateSpawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->ToIdle();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::ToIdle() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    this->_animator->Play_s(__S(96));
    (this->_damageState->IsActive = true);
    (this->_shadowComponent->IsActive = true);
    (this->_body->IsActive = true);
    (this->_damageState->IsActive = true);
    (this->_damageField->IsActive = true);
    this->_shootCountdown->OnInit();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::UpdateIdle() -> void {
    if ((!this->_teleportCooldown->State))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerDistance = ((this->_body->BodyBox->Box).get_Center() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
    if (((playerDistance).Length() < 36.0f))
    {
        this->_aiComponent->ChangeState(__S(1244), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::Shoot() -> void {
    if ((!(this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        return;
    }
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairoddProjectile* projectile = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyPairoddProjectile>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f)), 1.5f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(projectile));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::ToDespawn() -> void {
    if (((this->_damageState->CurrentLives <= 0) && (this->_damageState->DamageTrigger->CurrentTime > 0.0)))
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1245), true, 1.0f, 0.0f, false, 0.0f);
    this->_aiComponent->ChangeState(__S(758), false);
    this->_animator->Play_s(__S(758));
    (this->_shadowComponent->IsActive = false);
    (this->_body->IsActive = false);
    (this->_damageState->IsActive = false);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::UpdateDespawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->ToHidden();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::ToHidden() -> void {
    this->_aiComponent->ChangeState(__S(759), false);
    (this->_sprite->IsVisible = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::OnHoleAbsorb() -> void {
    this->_animator->Play_s(__S(96));
    (this->_animator->SpeedMultiplier = 4.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((!this->_damageState->IsActive))
    {
        return false;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((!this->_damageState->IsActive) || this->_damageState->IsInDamageState()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
        (this->_carriableComponent->IsActive = false);
    }
    return hit;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
    }
}

// ---- EnemyVireBat.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector3 position, ::Microsoft::Xna::Framework::Vector2 direction) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat* {
    this->_liveTime = 1250.0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, (position).Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -48, 16, 48));
    this->set_IsVisible(false);
    (this->CanReset = false);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1322), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    auto _aiComponent = ::System::gc_new<::System::Cell<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent*>>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMove = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateMove->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({_aiComponent}, [=]() -> void
        {
            _aiComponent->v->ChangeState(__S(1018), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t1->Init = ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1280, __t2, [__t2]() -> void { __t2->InitWait(); }); }())); return __t1; }());
    stateWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({_aiComponent}, [=]() -> void
        {
            _aiComponent->v->ChangeState(__S(236), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1281, __t3, [__t3]() -> void { __t3->UpdateAttack(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1282, __t5, [__t5]() -> void { __t5->InitAttack(); }); }())); return __t4; }());
    _aiComponent->v->States->Add(__S(833), stateMove);
    _aiComponent->v->States->Add(__S(1018), stateWait);
    _aiComponent->v->States->Add(__S(236), stateAttack);
    _aiComponent->v->ChangeState(__S(833), false);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -12, 10, 12, 8); (__t6->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t6->FieldLocked = false); (__t6->IgnoresZ = true); (__t6->IgnoreHoles = true); (__t6->VelocityTarget = direction); (__t6->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t6; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -6.0f, 0.0f, 10.0f, 6.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -12.0f, 0.0f, 8.0f, 12.0f, 8.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(_aiComponent->v));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageCollider, ([&]() { auto __t7 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1283, __t7, [__t7](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t7->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t10 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1284, __t10, [__t10](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t10->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t11->BoomerangMultiplier = true); return __t11; }())); this->AddComponent(__t8, __t9); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(spriteShadow));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat::InitAttack() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)));
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
        (this->_body->VelocityTarget = (playerDirection * 2.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat::UpdateAttack() -> void {
    (this->_liveTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_liveTime <= 100.0))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(this->_liveTime) / 100.0f)));
    }
    if ((this->_liveTime < 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat::InitWait() -> void {
    (this->_isAttackable = true);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((!this->_isAttackable))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((!this->IsDead))
    {
        this->OnDeath();
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat::OnDeath() -> void {
    if (this->IsDead)
    {
        return;
    }
    (this->IsDead = true);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
    splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 16.0f)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- MBossGrimCreeper.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper* {
    this->_fly = ::System::Array<::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly*>::New(6);
    this->_positions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(1.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(3.5f, 1.0f), ::Microsoft::Xna::Framework::Vector2(3.5f, 5.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(3.5f, 1.0f), ::Microsoft::Xna::Framework::Vector2(3.5f, 5.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(4.5f, 3.0f), ::Microsoft::Xna::Framework::Vector2(2.5f, 3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.5f), ::Microsoft::Xna::Framework::Vector2(7.0f, 1.5f), ::Microsoft::Xna::Framework::Vector2(1.0f, 3.5f), ::Microsoft::Xna::Framework::Vector2(6.0f, 3.5f), ::Microsoft::Xna::Framework::Vector2(4.5f, 5.0f), ::Microsoft::Xna::Framework::Vector2(2.5f, 5.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 3.0f)});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2428));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper* {
    this->_fly = ::System::Array<::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly*>::New(6);
    this->_positions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(1.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(3.5f, 1.0f), ::Microsoft::Xna::Framework::Vector2(3.5f, 5.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(3.5f, 1.0f), ::Microsoft::Xna::Framework::Vector2(3.5f, 5.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(6.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(4.5f, 3.0f), ::Microsoft::Xna::Framework::Vector2(2.5f, 3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.5f), ::Microsoft::Xna::Framework::Vector2(7.0f, 1.5f), ::Microsoft::Xna::Framework::Vector2(1.0f, 3.5f), ::Microsoft::Xna::Framework::Vector2(6.0f, 3.5f), ::Microsoft::Xna::Framework::Vector2(4.5f, 5.0f), ::Microsoft::Xna::Framework::Vector2(2.5f, 5.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(5.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 5.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 3.0f)});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 32.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2429), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); (__t1->IsActive = false); (__t1->IsGrounded = false); (__t1->Gravity = -0.125f); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1828, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1829, __t3, [__t3]() -> void { __t3->UpdateSpawn(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1830, __t5, [__t5]() -> void { __t5->InitSpawn(); }); }())); return __t4; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostSpawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePostSpawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(2430), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSummoning = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1831, __t6, [__t6]() -> void { __t6->UpdateSummoning(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1832, __t8, [__t8]() -> void { __t8->InitSummoning(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1833, __t10, [__t10]() -> void { __t10->InitWait(); }); }())); return __t9; }());
    stateWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(3500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(236), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1834, __t11, [__t11]() -> void { __t11->UpdateAttack(); }); }())); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1835, __t13, [__t13]() -> void { __t13->InitAttack(); }); }())); return __t12; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1836, __t14, [__t14]() -> void { __t14->UpdatePostAttack(); }); }()));
    statePostAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1837, __t15, [__t15]() -> void { __t15->EndPostAttack(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFinished = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateFinished->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(2412), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1838, __t17, [__t17]() -> void { __t17->InitPreJump(); }); }())); return __t16; }());
    statePreJump->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1087), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)1839, __t18, [__t18]() -> void { __t18->UpdateJump(); }); }())); (__t19->Init = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1840, __t20, [__t20]() -> void { __t20->InitJump(); }); }())); return __t19; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSequence = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)1841, __t21, [__t21]() -> void { __t21->UpdateSaddleJump(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(2431), statePostSpawn);
    this->_aiComponent->States->Add(__S(2430), stateSummoning);
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(712), statePostAttack);
    this->_aiComponent->States->Add(__S(2432), stateFinished);
    this->_aiComponent->States->Add(__S(2412), statePreJump);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    this->_aiComponent->States->Add(__S(2433), stateSequence);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -16.0f, 0.0f, 16.0f, 16.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animatorComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite))); this->AddComponent(__t22, __t23); }());
    this->UpdateTransparency(24);
    (this->_flyOrigin = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX - 48)), static_cast<float>(((posY + 8) + 43))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::StartNightmareSequnece() -> void {
    (this->EntityPosition->Z = 0.0f);
    this->UpdateTransparency(24);
    this->_aiComponent->ChangeState(__S(2433), false);
    this->_animator->Play_s(__S(226));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::StartSaddleJump() -> void {
    (this->_body->IsActive = true);
    ((this->_body->Velocity).X = 0.9f);
    ((this->_body->Velocity).Y = -2.65f);
    (this->_body->DragAir = 1.0f);
    (this->_body->IsGrounded = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::UpdateSaddleJump() -> void {
    if ((((this->_body->Velocity).Y > 2.0f) || this->_body->IsGrounded))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::UpdateIdle() -> void {
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        this->_aiComponent->ChangeState(__S(752), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::InitSpawn() -> void {
    (this->_body->IsActive = true);
    this->_animator->Play_s(__S(236));
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::UpdateSpawn() -> void {
    this->UpdateTransparency(24);
    if (this->_body->IsGrounded)
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2434));
        this->_animator->Play_s(__S(2435));
        this->_aiComponent->ChangeState(__S(2431), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::InitSummoning() -> void {
    (this->_flyIndex = ::ProjectZ::Game1::RandomNumber->Next(0, 8));
    (this->_spawnCounter = 0.0f);
    (this->_spawnIndex = 0);
    this->_animator->Play_s(__S(2435));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::UpdateSummoning() -> void {
    (this->_spawnCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_spawnCounter < (500.0f * static_cast<float>(this->_spawnIndex))))
    {
        return;
    }
    int32_t index_ = ((this->_flyIndex * 6) + this->_spawnIndex);
    ::Microsoft::Xna::Framework::Vector2 targetPosition = (this->_flyOrigin + (::Microsoft::Xna::Framework::Vector2((this->_positions->at(index_)).X, (this->_positions->at(index_)).Y) * 16.0f));
    int32_t randomOffsetX = (::ProjectZ::Game1::RandomNumber->Next(0, 32) - 16);
    ::Microsoft::Xna::Framework::Vector2 startPosition = (targetPosition + (::Microsoft::Xna::Framework::Vector2(static_cast<float>(randomOffsetX), 64.0f) * static_cast<float>((((this->_positions->at(index_)).Y > 4.0f) ? 1 : -1))));
    (this->_fly->at(this->_spawnIndex) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly>())->__ctor(this->Map, this, startPosition, targetPosition));
    this->_fly->at(this->_spawnIndex)->FightInit();
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_fly->at(this->_spawnIndex)));
    (this->_spawnIndex++);
    if ((this->_spawnIndex >= 6))
    {
        this->_aiComponent->ChangeState(__S(1018), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::InitWait() -> void {
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::InitAttack() -> void {
    (this->_attackCounter = 0.0f);
    (this->_attackIndex = 0);
    this->_animator->Play_s(__S(236));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::UpdateAttack() -> void {
    (this->_attackCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_attackCounter < (550.0f * static_cast<float>(this->_attackIndex))))
    {
        return;
    }
    if ((this->_attackIndex >= 6))
    {
        this->_aiComponent->ChangeState(__S(712), false);
    }
    else
    {
        this->_fly->at(this->_attackIndex)->StartAttack();
        (this->_attackIndex++);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::UpdatePostAttack() -> void {
    bool finished = true;
    {
        int32_t i = 0;
        for (; (i < this->_fly->get_Length()); (i++))
        {
            if (this->_fly->at(i)->IsAlive())
            {
                (finished = false);
                break;
            }
        }
    }
    if (finished)
    {
        this->_aiComponent->ChangeState(__S(2432), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::EndPostAttack() -> void {
    if ((!this->_initDialog))
    {
        (this->_initDialog = true);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2436));
    }
    this->_aiComponent->ChangeState(__S(2430), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::InitJump() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2437), true, 1.0f, 0.0f, false, 0.0f);
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    if ((!this->DealtDamage))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(89, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::UpdateJump() -> void {
    if (this->_body->IsGrounded)
    {
        ((this->_body->Velocity).Z = 3.5f);
    }
    this->UpdateTransparency(16);
    if (((this->_shadowComponent->Transparency == 0.0f) || ((this->_body->Velocity).Z < 0.0f)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::InitPreJump() -> void {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2438));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::UpdateTransparency(int32_t offset) -> void {
    float transparency = (1.0f - ::Microsoft::Xna::Framework::MathHelper::Clamp(((this->EntityPosition->Z - static_cast<float>(offset)) / 8.0f), 0.0f, 1.0f));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * transparency));
    (this->_shadowComponent->Transparency = transparency);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

// ---- ObjFish.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t type, int32_t offset, int32_t wait) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjFish* {
    this->_animator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animator>())->__ctor();
    this->_lockOnCount = 500.0f;
    this->_direction = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Type = type);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprNpCs);
    (this->EditorIconSource = ((type == 0) ? ::Microsoft::Xna::Framework::Rectangle(487, 142, 15, 11) : ::Microsoft::Xna::Framework::Rectangle(528, 158, 16, 16)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -8, 48, 16));
    (this->_startPosition = this->EntityPosition->get_Position());
    this->EntityPosition->Set_Vector2((this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(static_cast<float>(offset), 0.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, 0, -6, 16, 11, 8); (__t1->IgnoreHeight = true); return __t1; }()));
    ::System::String* name = ((type == 0) ? __S(2213) : __S(2214));
    (this->DialogName = name);
    if ((type == 2))
    {
        (this->DialogName = ::System::String::Concat(this->DialogName, __S(2593)));
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(::System::String::Concat(__S(2594), name), false));
    this->_animator->Play_s(__S(1141));
    (this->_speed = ((type == 0) ? 0.9f : 0.35f));
    (this->_moveDistance = ((type == 0) ? 36 : 8));
    (this->_speedDistance = ((type == 0) ? 12 : 4));
    int32_t offsetY = ((type == 0) ? -6 : -8);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(8.0f, static_cast<float>(offsetY))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* waitCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2100, __t2, [__t2]() -> void { __t2->ToSwim(); }); }()), true);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSwim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2101, __t3, [__t3]() -> void { __t3->StateSwim(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(static_cast<::System::Delegate<void()>*>(nullptr));
    stateWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(waitCountdown));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2102, __t4, [__t4]() -> void { __t4->StateBite(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBitten = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2103, __t5, [__t5]() -> void { __t5->StateBitten(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2104, __t6, [__t6]() -> void { __t6->StateJump(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1141), stateSwim);
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(2595), stateBite);
    this->_aiComponent->States->Add(__S(2596), stateBitten);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    if ((wait > 0))
    {
        this->_aiComponent->ChangeState(__S(1018), false);
        (waitCountdown->CurrentTime = static_cast<double>(wait));
    }
    else
    {
        this->ToSwim();
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t7 = this; return ::System::Delegate<bool()>::Method((intptr_t)2105, __t7, [__t7]() -> bool { return __t7->Interact(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::Interact() -> bool {
    if (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HasFish)
    {
        return false;
    }
    (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HasFish = true);
    if ((!this->_interacted))
    {
        this->ToBite();
    }
    (this->_interacted = true);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::ToSwim() -> void {
    this->_aiComponent->ChangeState(__S(1141), false);
    this->_animator->Play_s(__S(1141));
    this->_animationComponent->set_MirroredH((this->_direction > 0));
    (this->_body->Drag = 1.0f);
    (this->_goalPosition = this->_startPosition);
    if ((this->_direction < 0))
    {
        (this->_goalPosition += ::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->_moveDistance), 0.0f));
    }
    (this->_direction = (-this->_direction));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::StateSwim() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (this->_goalPosition - this->EntityPosition->get_Position());
    float distanceLength = ((distance).X * static_cast<float>(this->_direction));
    if ((distanceLength >= static_cast<float>((this->_moveDistance - this->_speedDistance))))
    {
        ((this->_body->Velocity).X = (static_cast<float>(::System::Math::Sign((distance).X)) * (((1.0f - ((distanceLength - static_cast<float>((this->_moveDistance - this->_speedDistance))) / static_cast<float>(this->_speedDistance))) * this->_speed) + 0.05f)));
    }
    if ((distanceLength <= 0.0f))
    {
        this->EntityPosition->Set_Vector2(this->_goalPosition);
        ((this->_body->Velocity).X = 0.0f);
        this->_aiComponent->ChangeState(__S(1018), false);
        return;
    }
    if ((distanceLength < (static_cast<float>(this->_moveDistance) / 3.0f)))
    {
        (this->_animator->IsPlaying = false);
    }
    if ((distanceLength < 16.0f))
    {
        (this->_body->Drag = 0.95f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::ToBite() -> void {
    (this->_body->Drag = 0.975f);
    this->_aiComponent->ChangeState(__S(2595), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::StateBite() -> void {
    ::Microsoft::Xna::Framework::Vector2 goalPosition = ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition;
    bool flipped = ((goalPosition).X < (this->EntityPosition->get_X() + 8.0f));
    ((goalPosition).X += static_cast<float>((flipped ? 14 : -14)));
    (goalPosition += ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin((::ProjectZ::Game1::TotalGameTime * 0.005))), static_cast<float>(::System::Math::Cos((::ProjectZ::Game1::TotalGameTime * 0.004)))));
    ::Microsoft::Xna::Framework::Vector2 direction = (goalPosition - ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_Position()).X + 8.0f), (this->EntityPosition->get_Position()).Y));
    float swimSpeed = 0.5f;
    if (((direction).Length() < 1.0f))
    {
        (swimSpeed = ((direction).Length() * 0.5f));
        (this->_isLockedOn = true);
    }
    if (this->_isLockedOn)
    {
        (this->_lockOnCount -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_lockOnCount < 0.0f))
        {
            (direction = (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition - ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_Position()).X + 8.0f), (this->EntityPosition->get_Position()).Y)));
            (swimSpeed = 2.0f);
            if (((direction).Length() <= 2.0f))
            {
                this->ToBitten();
                return;
            }
        }
    }
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
    }
    ((this->_body->Velocity).X = ((direction).X * swimSpeed));
    ((this->_body->Velocity).Y = ((direction).Y * swimSpeed));
    this->_animator->Play_s(__S(2595));
    this->_animationComponent->set_MirroredH(flipped);
    this->_animationComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::ToBitten() -> void {
    this->_aiComponent->ChangeState(__S(2596), false);
    (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish = this);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::StateBitten() -> void {
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    this->_animator->Play_s(__S(1141));
    bool flipped = ((this->_body->Velocity).X < (this->_animationComponent->get_MirroredH() ? 0.2f : -0.2f));
    this->_animationComponent->set_MirroredH(flipped);
    this->_animationComponent->UpdateSprite();
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + static_cast<float>((flipped ? 0 : 16))), (this->EntityPosition->get_Y() - 2.0f));
    (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition = position);
    ::Microsoft::Xna::Framework::Vector2 goalVelocity = ((::Microsoft::Xna::Framework::Vector2(-16.0f, 80.0f) - this->EntityPosition->get_Position()) - ::Microsoft::Xna::Framework::Vector2((this->_body->Velocity).X, (this->_body->Velocity).Y));
    if ((goalVelocity != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (goalVelocity).Normalize();
    }
    ((this->_body->Velocity).X += (((goalVelocity).X * 0.025f) * ::ProjectZ::Game1::TimeMultiplier));
    ((this->_body->Velocity).Y += (((goalVelocity).Y * 0.025f) * ::ProjectZ::Game1::TimeMultiplier));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::ToJump() -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1087)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(1087), false);
    (this->_body->Drag = 1.0f);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.5f, -2.5f, 0.0f));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 36, 0, __S(693), __S(96), true);
    splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), 0.0f));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::StateJump() -> void {
    ((this->_body->Velocity).Y += (0.1f * ::ProjectZ::Game1::TimeMultiplier));
    if ((((this->_body->Velocity).Y > 0.0f) && (this->EntityPosition->get_Y() > 28.0f)))
    {
        (this->_sprite->IsVisible = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFish::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

// ---- ObjPapahlLost.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPapahlLost::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPapahlLost* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2741));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPapahlLost::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPapahlLost* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2742), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t1; }()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2220, __t2, [__t2]() -> void { __t2->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(262145))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t3 = this; return ::System::Delegate<bool()>::Method((intptr_t)2221, __t3, [__t3]() -> bool { return __t3->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2222, __t4, [__t4]() -> void { __t4->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPapahlLost::Update() -> void {
    if ((!(this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        return;
    }
    if (this->_eating)
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    float playerDistance = (playerDirection).Length();
    if ((playerDistance < 32.0f))
    {
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() > ((this->EntityPosition->get_X() - 4.0f) - static_cast<float>((this->_direction * 4)))))
        {
            (this->_direction = 2);
        }
        else
        {
            (this->_direction = 0);
        }
        this->_animator->Play_s(::System::String::Concat(__S(2743), ::System::ToStr(this->_direction)));
    }
    else
    {
        this->_animator->Play_s(::System::String::Concat(__S(2744), ::System::ToStr(this->_direction)));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPapahlLost::KeyChanged() -> void {
    ::System::String* strEat = __S(2745);
    ::System::String* eatValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(strEat);
    if (!::System::String::op_Equality(eatValue, static_cast<::System::String*>(nullptr)))
    {
        (this->_eating = true);
        this->_animator->Play_s(__S(2746));
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(strEat);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPapahlLost::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2747));
    return true;
}

// ---- ObjWalrus.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus* {
    this->_jumpCount = 5;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2186));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strDespawnKey) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus* {
    this->_jumpCount = 5;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (((!::System::String::IsNullOrEmpty(strDespawnKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(strDespawnKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2779), false));
    this->_animator->Play_s(__S(265));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 29)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_triggerRectangle = ::ProjectZ::Base::RectangleF(static_cast<float>((posX - 8)), static_cast<float>(posY), 32.0f, 32.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -16, -12, 32, 12, 8); (__t1->Gravity = -0.075f); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSleep = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2248, __t2, [__t2]() -> void { __t2->UpdateSleep(); }); }()));
    stateSleep->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2200, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2249, __t3, [__t3]() -> void { __t3->SpawnParticle(); }); }()), true); (__t4->ResetAfterEnd = true); return __t4; }())));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAwaken = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2250, __t5, [__t5]() -> void { __t5->UpdateAwaken(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2251, __t7, [__t7]() -> void { __t7->InitAwaken(); }); }())); return __t6; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDance = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2252, __t8, [__t8]() -> void { __t8->UpdateDance(); }); }())); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2253, __t10, [__t10]() -> void { __t10->InitDance(); }); }())); return __t9; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2254, __t11, [__t11]() -> void { __t11->UpdateJump(); }); }())); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)2255, __t13, [__t13]() -> void { __t13->InitJump(); }); }())); return __t12; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRoll = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2256, __t14, [__t14]() -> void { __t14->UpdateRoll(); }); }())); (__t15->Init = ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)2257, __t16, [__t16]() -> void { __t16->InitRoll(); }); }())); return __t15; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFall = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)2258, __t17, [__t17]() -> void { __t17->UpdateFall(); }); }())); (__t18->Init = ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)2259, __t19, [__t19]() -> void { __t19->InitFall(); }); }())); return __t18; }());
    this->_aiComponent->States->Add(__S(265), stateSleep);
    this->_aiComponent->States->Add(__S(2780), stateAwaken);
    this->_aiComponent->States->Add(__S(2689), stateDance);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    this->_aiComponent->States->Add(__S(2781), stateRoll);
    this->_aiComponent->States->Add(__S(1183), stateFall);
    this->_aiComponent->ChangeState(__S(265), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -16.0f, -24.0f, 32.0f, 24.0f, 8.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t20 = this; return ::System::Delegate<bool()>::Method((intptr_t)2260, __t20, [__t20]() -> bool { return __t20->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)2261, __t21, [__t21]() -> void { __t21->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t22 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2262, __t22, [__t22](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t22->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::KeyChanged() -> void {
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2782));
    if ((!::System::String::op_Equality(value, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(value, __S(73))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2782), __S(7));
        this->_aiComponent->ChangeState(__S(2780), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2186));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::SpawnParticle() -> void {
    ::ProjectZ::InGame::GameObjects::Things::ObjBubble* objBubble = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBubble>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() - 16.0f), this->EntityPosition->get_Y(), 19.0f), ::Microsoft::Xna::Framework::Vector3(-0.05f, 0.0f, 0.1f));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objBubble));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::UpdateSleep() -> void {
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded() && (this->_triggerRectangle).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle())))
    {
        if ((!this->_intersecting))
        {
            ::ProjectZ::InGame::Things::GameItemCollected* item = ::ProjectZ::Game1::GameManager->GetItem(__S(316));
            if (((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)) && (item->Count >= 1)))
            {
                ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2186));
            }
        }
        (this->_intersecting = true);
    }
    else
    {
        (this->_intersecting = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::InitAwaken() -> void {
    this->_animator->Play_s(__S(2783));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::UpdateAwaken() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(2689), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::InitDance() -> void {
    this->_animator->Play_s(__S(803));
    (this->_danceCounter = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::UpdateDance() -> void {
    (this->_danceCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_danceCounter > 250.0f))
    {
        (this->_danceCounter -= 9999.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2784), true, 1.0f, 0.0f, false, 0.0f);
    }
    if ((!this->_animator->IsPlaying))
    {
        (this->_delayCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_delayCounter > 575.0f))
        {
            if ((this->_jumpCount > 0))
            {
                (this->_delayCounter = 0.0f);
                this->_aiComponent->ChangeState(__S(1087), false);
            }
            else
            {
                this->_aiComponent->ChangeState(__S(2781), false);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::InitJump() -> void {
    this->_animator->Play_s(__S(1069));
    ((this->_body->Velocity).Z = 1.25f);
    (this->_jumpCount--);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::UpdateJump() -> void {
    if (((this->_body->Velocity).Z < 0.0f))
    {
        this->_animator->Play_s(__S(1070));
    }
    if (this->_body->IsGrounded)
    {
        this->_aiComponent->ChangeState(__S(2689), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::InitRoll() -> void {
    this->_animator->Play_s(__S(1087));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2784), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1590), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::UpdateRoll() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(1183), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::InitFall() -> void {
    this->_animator->Play_s(__S(1183));
    (this->EntityPosition->Z = 50.0f);
    this->EntityPosition->Offset(::Microsoft::Xna::Framework::Vector2(0.0f, 32.0f));
    (this->_spriteSourceRectangle = this->_sprite->SourceRectangle);
    (this->_isFalling = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::UpdateFall() -> void {
    if (((!this->_splashed) && (this->EntityPosition->Z < static_cast<float>((this->_spriteSourceRectangle).Height))))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2785), true, 1.0f, 0.0f, false, 0.0f);
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 6), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 1), 0, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 6), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 2), 0, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator0));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator1));
        (this->_splashed = true);
        (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index))->IsActive = false);
        this->_spriteShadow->Destroy();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->_isFalling)
    {
        ((this->_sprite->SourceRectangle).Y = ((this->_spriteSourceRectangle).Y + ::Microsoft::Xna::Framework::MathHelper::Clamp(((this->_spriteSourceRectangle).Height - static_cast<int32_t>(this->EntityPosition->Z)), 0, (this->_spriteSourceRectangle).Height)));
        ((this->_sprite->SourceRectangle).Height = ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<int32_t>(this->EntityPosition->Z), 0, (this->_spriteSourceRectangle).Height));
    }
    this->_sprite->Draw(spriteBatch);
}

// ---- ObjChainPlatform.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjChainPlatform::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strPlatformKey, int32_t bottom, int32_t chainTop) -> ::ProjectZ::InGame::GameObjects::Things::ObjChainPlatform* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_spritePlatform = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1474)));
    (this->_spriteChain = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1475)));
    (this->_strPlatformKey = strPlatformKey);
    (this->_strPlatformMovedKey = ::System::String::Concat(strPlatformKey, __S(1476)));
    (this->_strPlatformRestKey = ::System::String::Concat(strPlatformKey, __S(1477)));
    (this->SprEditorImage = this->_spritePlatform->Texture);
    (this->EditorIconSource = this->_spritePlatform->SourceRectangle);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, chainTop, 16, (((-chainTop) + bottom) + 16)));
    (this->_chainPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((posX + 8) - ((this->_spriteChain->SourceRectangle).Width / 2))), static_cast<float>((posY + chainTop))));
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->_bottomPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>((posY + bottom))));
    (this->_moveBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, -1.0f, 0.0f, 16.0f, 16.0f, 16.0f, false));
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, 16.0f, 16.0f, 16.0f));
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_cBoxCollision = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal); (__t3->DirectionFlag = 8); return __t3; }()))); this->AddComponent(__t1, __t2); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1483, __t4, [__t4]() -> void { __t4->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t5 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1484, __t5, [__t5](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t5->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    if (!::System::String::op_Equality(this->_strPlatformKey, static_cast<::System::String*>(nullptr)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strPlatformKey, __S(7));
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1485, __t6, [__t6]() -> void { __t6->OnKeyChange(); }); }()))));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChainPlatform::OnKeyChange() -> void {
    if (((!this->_wasMoved) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strPlatformMovedKey), __S(70))))
    {
        ::System::String* strPlatformOffset = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strPlatformKey);
        if ((!::System::String::IsNullOrEmpty(strPlatformOffset)))
        {
            float newOffset = ::System::Prim<float>::Parse(strPlatformOffset, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
            this->EntityPosition->Set_Vector2((this->_startPosition + ::Microsoft::Xna::Framework::Vector2(0.0f, newOffset)));
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strPlatformMovedKey, __S(71));
            (this->_resettingPlatforms = false);
        }
    }
    ::System::String* strReset = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strPlatformRestKey);
    if ((!::System::String::op_Equality(strReset, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(strReset, __S(70))))
    {
        (this->_resettingPlatforms = true);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strPlatformRestKey, __S(71));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChainPlatform::Update() -> void {
    (this->_wasMoved = false);
    bool standingOnTop = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(this->_moveBox->Box) && ::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded());
    if ((standingOnTop && this->PlayerIsMovable()))
    {
        (this->_currentVelocity += ::Microsoft::Xna::Framework::Vector2(0.0f, (0.025f * ::ProjectZ::Game1::TimeMultiplier)));
        ((this->_currentVelocity).Y = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_currentVelocity).Y, 0.0f, 1.0f));
        (this->_resettingPlatforms = false);
    }
    else
    {
        (this->_currentVelocity *= static_cast<float>(::System::Math::Pow(0.8500000238418579, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
    }
    if (((this->_currentVelocity).Length() > 0.1f))
    {
        this->MovePlatform(this->_currentVelocity);
    }
    if (this->_resettingPlatforms)
    {
        float offset = ((this->_startPosition).Y - this->EntityPosition->get_Y());
        (this->_resetVelocity += (0.035f * ::ProjectZ::Game1::TimeMultiplier));
        (this->_resetVelocity = ::Microsoft::Xna::Framework::MathHelper::Clamp(this->_resetVelocity, 0.0f, 0.4f));
        if ((::System::Math::Abs(offset) > this->_resetVelocity))
        {
            (offset = (static_cast<float>(::System::Math::Sign(offset)) * ::Microsoft::Xna::Framework::MathHelper::Clamp(::System::Math::Abs(offset), 0.0f, (this->_resetVelocity * ::ProjectZ::Game1::TimeMultiplier))));
            this->SetPosition((this->EntityPosition->get_Y() + offset));
        }
        else
        {
            (this->_resettingPlatforms = false);
            this->SetPosition((this->_startPosition).Y);
        }
    }
    else
    {
        (this->_resetVelocity = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChainPlatform::SetPosition(float newPositionY) -> void {
    (this->_wasMoved = true);
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), newPositionY));
    float platformOffset = ((this->_startPosition).Y - (this->EntityPosition->get_Position()).Y);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strPlatformKey, ::System::Prim<float>::ToString(platformOffset, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strPlatformMovedKey, __S(70));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChainPlatform::MovePlatform(::Microsoft::Xna::Framework::Vector2 offset) -> void {
    float maxOffset = ((this->_bottomPosition).Y - this->EntityPosition->get_Y());
    if ((maxOffset <= 0.0f))
    {
        return;
    }
    if (((offset).Y > maxOffset))
    {
        ((offset).Y = maxOffset);
    }
    this->EntityPosition->Move(offset);
    ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body(), (offset * ::ProjectZ::Game1::TimeMultiplier), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, false, false, false);
    (this->_wasMoved = true);
    if (!::System::String::op_Equality(this->_strPlatformKey, static_cast<::System::String*>(nullptr)))
    {
        float platformOffset = ((this->_startPosition).Y - (this->EntityPosition->get_Position()).Y);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strPlatformKey, ::System::Prim<float>::ToString(platformOffset, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strPlatformMovedKey, __S(70));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChainPlatform::PlayerIsMovable() -> bool {
    ::Microsoft::Xna::Framework::Vector2 lastPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position();
    (this->_cBoxCollision->IsActive = false);
    ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body(), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, false, false, false);
    (this->_cBoxCollision->IsActive = true);
    bool playerCanMove = (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() != (lastPosition).Y);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Set_Vector2(lastPosition);
    return playerCanMove;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChainPlatform::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    int32_t chainLinkCount = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>(((this->EntityPosition->get_Y() - (this->_chainPosition).Y) / 16.0f))));
    {
        int32_t i = 0;
        for (; (i < chainLinkCount); (i++))
        {
            spriteBatch->Draw(this->_spriteChain->Texture, ::Microsoft::Xna::Framework::Vector2((this->_chainPosition).X, ((this->_chainPosition).Y + static_cast<float>((i * 16)))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteChain->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
        }
    }
    spriteBatch->Draw(this->_spritePlatform->Texture, this->EntityPosition->get_Position(), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spritePlatform->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
}

// ---- ObjIceBlockRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlockRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool fromSpawner) -> ::ProjectZ::InGame::GameObjects::Things::ObjIceBlockRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_respawnedFromSpawner = fromSpawner);
    (this->_lastFieldTime = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position()));
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1544, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlockRespawner::Update() -> void {
    if (this->_respawnedFromSpawner)
    {
        this->DeleteThis();
        return;
    }
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            this->SpawnIceBlock();
        }
    }
    else
    {
        int32_t updateState = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position());
        if ((this->_lastFieldTime < updateState))
        {
            this->SpawnIceBlock();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlockRespawner::DeleteThis() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlockRespawner::SpawnIceBlock() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjIceBlock>())->__ctor_Map_i_i(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()))));
}

// ---- ObjKeyConditionSetter.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyConditionSetter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjKeyConditionSetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1566));
    (this->EditorColor = ::Microsoft::Xna::Framework::Color::get_Green());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyConditionSetter::__ctor_Map_i_i_s_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, ::System::String* strCondition, bool reset) -> ::ProjectZ::InGame::GameObjects::Things::ObjKeyConditionSetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((::System::String::IsNullOrEmpty(strKey) || ::System::String::IsNullOrEmpty(strCondition)))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_strKey = strKey);
    (this->_condition = ::ProjectZ::InGame::SaveLoad::SaveCondition::GetConditionNode(strCondition));
    (this->_reset = reset);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1561, __t1, [__t1]() -> void { __t1->KeyChanged(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyConditionSetter::KeyChanged() -> void {
    bool active = this->_condition->Check();
    if ((this->_init && (active == this->_state)))
    {
        return;
    }
    (this->_init = true);
    if ((active || this->_reset))
    {
        (this->_state = active);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, (active ? __S(73) : __S(7)));
        this->Map->Objects->TriggerKeyChange();
    }
}

// ---- ObjLavaField.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjLavaField::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId, int32_t frames, int32_t animationSpeed, bool sync, int32_t spriteEffects, int32_t drawLayer) -> ::ProjectZ::InGame::GameObjects::Things::ObjLavaField* {
    this->::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile::__ctor(map, posX, posY, spriteId, frames, animationSpeed, sync, spriteEffects, drawLayer);
    this->Map->AddFieldState((posX / 16), (posY / 16), ::ProjectZ::InGame::Map::MapStates_FieldStates::Lava);
    return this;
}

// ---- ObjLeafClassic.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool isGrass, bool isSwamp, int32_t leafIndex, float bushAlpha, float grassAlpha) -> ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_isSwamp = isSwamp);
    (leafIndex = ::System::Math::Clamp(leafIndex, 0, 3));
    (this->_waypoints = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(8));
    (this->_fxFrames = ::System::Array<::Microsoft::Xna::Framework::Graphics::SpriteEffects>::New(8));
    {
        int32_t f = 0;
        for (; (f < 8); (f++))
        {
            int32_t dx{};
            int32_t dy{};
            ::Microsoft::Xna::Framework::Graphics::SpriteEffects fx{};
            ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::FrameData->at(f, leafIndex); dx = __t1.Item1; dy = __t1.Item2; fx = __t1.Item3; }());
            (this->_waypoints->at(f) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(dx), static_cast<float>(dy)));
            (this->_fxFrames->at(f) = fx);
        }
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-10, -12, 28, 28));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1579), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1576, __t2, [__t2]() -> void { __t2->StateAnimating(); }); }())));
    this->_aiComponent->States->Add(__S(1091), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1577, __t3, [__t3]() -> void { __t3->StateFading(); }); }())));
    this->_aiComponent->ChangeState(__S(1579), false);
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1578));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, sourceRectangle, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->Color = (this->_isSwamp ? ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::SwampTint : (isGrass ? (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * grassAlpha)) : (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * bushAlpha)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::StateAnimating() -> void {
    (this->_animTimer += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    float t = static_cast<float>(::System::Math::Min((this->_animTimer / 272.0), 1.0));
    float scaledT = (t * 7.0f);
    int32_t seg = ::System::Math::Min(static_cast<int32_t>(scaledT), 6);
    float localT = (scaledT - static_cast<float>(seg));
    ::Microsoft::Xna::Framework::Vector2 p0 = this->_waypoints->at(::System::Math::Max((seg - 1), 0));
    ::Microsoft::Xna::Framework::Vector2 p1 = this->_waypoints->at(seg);
    ::Microsoft::Xna::Framework::Vector2 p2 = this->_waypoints->at((seg + 1));
    ::Microsoft::Xna::Framework::Vector2 p3 = this->_waypoints->at(::System::Math::Min((seg + 2), 7));
    (this->_sprite->DrawOffset = ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::CatmullRom(p0, p1, p2, p3, localT));
    (this->_sprite->SpriteEffect = this->_fxFrames->at(seg));
    if ((this->_animTimer >= 272.0))
    {
        this->_aiComponent->ChangeState(__S(1091), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::StateFading() -> void {
    (this->_fadeTimer += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    float alpha = (1.0f - static_cast<float>((this->_fadeTimer / 120.0)));
    ::Microsoft::Xna::Framework::Color baseColor = (this->_isSwamp ? ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::SwampTint : ::Microsoft::Xna::Framework::Color::get_White());
    (this->_sprite->Color = (baseColor * ::System::Math::Max(alpha, 0.0f)));
    if ((this->_fadeTimer >= 120.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::CatmullRom(::Microsoft::Xna::Framework::Vector2 p0, ::Microsoft::Xna::Framework::Vector2 p1, ::Microsoft::Xna::Framework::Vector2 p2, ::Microsoft::Xna::Framework::Vector2 p3, float t) -> ::Microsoft::Xna::Framework::Vector2 {
    float t2 = (t * t);
    float t3 = (t2 * t);
    return (0.5f * ((((2.0f * p1) + (((-p0) + p2) * t)) + (((((2.0f * p0) - (5.0f * p1)) + (4.0f * p2)) - p3) * t2)) + (((((-p0) + (3.0f * p1)) - (3.0f * p2)) + p3) * t3)));
}

// ---- ObjOnHitShellSpawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjOnDashSpawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjOnDashSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1607));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnDashSpawner::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, ::System::String* itemName) -> ::ProjectZ::InGame::GameObjects::Things::ObjOnDashSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_saveKey = strKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_itemName = itemName);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 32, 32));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, 32.0f, 32.0f, 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(box, ([&]() { auto __t1 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1610, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t1->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnDashSpawner::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType type, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((type & ::ProjectZ::InGame::Things::HitType::PegasusBootsPush) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        this->SpawnItem(direction);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnDashSpawner::SpawnItem(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    if (::System::String::op_Equality(this->_itemName, __S(473)))
    {
        ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy* objFairy = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 16), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 12), 0, static_cast<::System::String*>(nullptr));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objFairy));
        return;
    }
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 12), static_cast<::System::String*>(nullptr), this->_saveKey, this->_itemName, static_cast<::System::String*>(nullptr), false);
    (objItem->EntityPosition->Z = 16.0f);
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* itemBody = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(objItem->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
    (itemBody->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 1.25f), ((direction).Y * 1.25f), 1.0f));
    (itemBody->DragAir = 0.95f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
}

// ---- ObjRaft.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjRaft* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1625));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strActivationKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjRaft* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((!::System::String::IsNullOrEmpty(strActivationKey)))
    {
        ::System::String* activationValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(strActivationKey);
        if ((!::System::String::op_Equality(activationValue, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(activationValue, __S(73))))
        {
            (this->_isActive = true);
        }
    }
    int32_t offsetY = -5;
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((((posY + 16) + offsetY) + (this->_isActive ? 16 : 0))), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, (-16 - offsetY), 16, 16));
    (this->Body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, ((-offsetY) - 14), 8, 10, 8); (__t1->IsActive = false); (__t1->IgnoreHeight = true); (__t1->IgnoreHoles = true); (__t1->IsSlider = true); (__t1->Gravity = -0.2f); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1638, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnMoveCollision(__a0); }); }())); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(8193)); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1639, __t3, [__t3]() -> void { __t3->UpdateIdle(); }); }())));
    this->_aiComponent->States->Add(__S(709), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1640, __t4, [__t4]() -> void { __t4->UpdateMoving(); }); }())));
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1626), false));
    this->_animator->Play_s((this->_isActive ? __S(700) : __S(96)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* _sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, _sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, static_cast<float>(((-offsetY) - 15))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->Body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    if (this->_isActive)
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, static_cast<float>((-16 - offsetY)), -8.0f, 16.0f, 16.0f, 8.0f, false), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    }
    else
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, static_cast<float>(((-offsetY) - 1)), 16.0f, 1.0f, 8.0f), static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(131073))));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::Init() -> void {
    if (this->_isActive)
    {
        this->ToggleWater();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::ToggleWater() -> void {
    int32_t fieldX = (static_cast<int32_t>(this->EntityPosition->get_X()) / 16);
    int32_t fieldY = (static_cast<int32_t>(this->EntityPosition->get_Y()) / 16);
    ::ProjectZ::InGame::Map::MapStates_FieldStates oldState = this->Map->GetFieldState_i_i(fieldX, fieldY);
    this->Map->SetFieldState(fieldX, fieldY, (oldState ^ ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Left) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((offset).X -= 1.0f);
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Right) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((offset).X += 1.0f);
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Top) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((offset).Y -= 1.0f);
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((offset).Y += 1.0f);
    }
    ::ProjectZ::Base::Box box = this->Body->BodyBox->Box;
    ((box).X += (offset).X);
    ((box).Y += (offset).Y);
    ::ProjectZ::Base::Box outBox = ::ProjectZ::Base::Box::Empty;
    this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(box, box, ::ProjectZ::InGame::Things::Values_CollisionTypes::RaftExit, 0, 0, outBox);
    if (::ProjectZ::Base::Box::op_Inequality(outBox, ::ProjectZ::Base::Box::Empty))
    {
        ::Microsoft::Xna::Framework::Vector2 exitCenter = (outBox).get_Center();
        ::Microsoft::Xna::Framework::Vector2 direction = (exitCenter - this->EntityPosition->get_Position());
        float alignSpeed = (0.5f * ::ProjectZ::Game1::TimeMultiplier);
        int32_t maxAlignDist = 6;
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            (this->Body->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->Body->LastAdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            if (((alignSpeed < ::System::Math::Abs((direction).X)) && (::System::Math::Abs((direction).X) < static_cast<float>(maxAlignDist))))
            {
                ((this->Body->SlideOffset).X = (static_cast<float>(::System::Math::Sign((direction).X)) * alignSpeed));
            }
            else
            {
                if ((::System::Math::Abs((direction).X) < static_cast<float>(maxAlignDist)))
                {
                    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((exitCenter).X, this->EntityPosition->get_Y()));
                    this->ExitRaft();
                }
            }
        }
        else
        {
            if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
            {
                (this->Body->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                (this->Body->LastAdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                if (((alignSpeed < ::System::Math::Abs((direction).Y)) && (::System::Math::Abs((direction).Y) < static_cast<float>(maxAlignDist))))
                {
                    ((this->Body->SlideOffset).Y = (static_cast<float>(::System::Math::Sign((direction).Y)) * alignSpeed));
                }
                else
                {
                    if ((::System::Math::Abs((direction).Y) < static_cast<float>(maxAlignDist)))
                    {
                        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (exitCenter).Y));
                        this->ExitRaft();
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::TargetVelocity(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    ::Microsoft::Xna::Framework::Vector2 targetDir = (direction - this->Body->VelocityTarget);
    if (((targetDir).Length() > (0.1f * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (targetDir).Normalize();
        (this->Body->VelocityTarget += ((targetDir * 0.1f) * ::ProjectZ::Game1::TimeMultiplier));
    }
    else
    {
        (this->Body->VelocityTarget = direction);
    }
    (this->_wasMoved = true);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::Jump(::Microsoft::Xna::Framework::Vector2 targetPosition, int32_t time_) -> void {
    ((targetPosition).Y -= 7.0f);
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_targetPosition = targetPosition);
    float percentage = (((targetPosition).Y - (this->_startPosition).Y) / 80.0f);
    (this->_jumpMoveTime = 150.0f);
    (this->_jumpTime = (1000.0f * percentage));
    (this->_jumpCounter = 0.0f);
    (this->Body->IsActive = false);
    (this->Body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->IsGrounded = false);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::UpdateIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 1.0f)));
    bool isColliding = ((::System::Math::Abs((distance).X) <= 12.0f) && (::System::Math::Abs((distance).Y) <= 3.0f));
    if (((this->_isActive && isColliding) && (!this->_wasColliding)))
    {
        this->EnterRaft();
    }
    (this->_wasColliding = isColliding);
    if ((::System::Math::Abs((distance).X) > 2.0f))
    {
        (this->_wasColliding = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::UpdateMoving() -> void {
    if ((!this->_wasMoved))
    {
        this->TargetVelocity(::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    (this->_wasMoved = false);
    if ((this->_jumpTime > 0.0f))
    {
        float lastJumpCounter = this->_jumpCounter;
        (this->_jumpCounter += ::ProjectZ::Game1::DeltaTime);
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded() || (this->_jumpCounter > this->_jumpTime)))
        {
            (this->_jumpTime = 0.0f);
            this->EntityPosition->Set_Vector2(this->_targetPosition);
            (this->Map->CameraTarget = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
        }
        else
        {
            float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_jumpCounter / this->_jumpMoveTime), 0.0f, 1.0f);
            if ((this->_jumpCounter <= this->_jumpMoveTime))
            {
                float percentageHeight = (this->_jumpCounter / this->_jumpMoveTime);
                float posZ = ::System::MathF::Sin(((percentageHeight * 3.1415927f) * 0.5f));
                (this->EntityPosition->Z = ((posZ * 12.0f) + (percentage * ((this->_targetPosition).Y - (this->_startPosition).Y))));
                (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z = ((posZ * 16.0f) + (percentage * ((this->_targetPosition).Y - (this->_startPosition).Y))));
            }
            else
            {
                if ((lastJumpCounter <= this->_jumpMoveTime))
                {
                    (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->IsActive = true);
                    (this->Body->IsActive = true);
                }
            }
            (this->Map->CameraTarget = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z)))));
            ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_targetPosition, percentage);
            this->EntityPosition->Set_Vector2(newPosition);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::EnterRaft() -> void {
    this->ToggleWater();
    (this->Body->IsActive = true);
    (this->Body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_aiComponent->ChangeState(__S(709), false);
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjRaft>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)1641, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->OnPositionChange(__a0); }); }()));
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->StartRaftRiding(this);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::ExitRaft() -> void {
    this->ToggleWater();
    (this->Body->IsActive = false);
    (this->Body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_aiComponent->ChangeState(__S(96), false);
    this->EntityPosition->RemovePositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjRaft>());
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->Layer = ::ProjectZ::InGame::Things::Values::LayerBottom);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->ExitRaft();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::OnPositionChange(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* newPosition) -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(::Microsoft::Xna::Framework::Vector2(newPosition->get_X(), (newPosition->get_Y() + 1.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaft::TrackRupees(int32_t amount) -> void {
    (this->RupeesCollected += amount);
    if (((this->RupeesCollected >= 100) && (!::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(74))))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(74, true);
    }
}

// ---- InterfaceImageInstrument.cs
auto ::InterfaceImageInstrument::__ctor(::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite) -> ::InterfaceImageInstrument* {
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    (this->_sprite = sprite);
    (this->Size = ::Microsoft::Xna::Framework::Point((sprite->ScaledRectangle).Width, (sprite->ScaledRectangle).Height));
    return this;
}

auto ::InterfaceImageInstrument::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    (scale = (scale * 0.9f));
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawInstrument_SpriteBatch_DictAtlasEntry_Vector2_f(spriteBatch, this->_sprite, drawPosition, scale);
}

// ---- InterfaceLabel.cs
auto ::ProjectZ::InGame::Interface::InterfaceLabel::__ctor_SpriteFont_s_Point_Point(::Microsoft::Xna::Framework::Graphics::SpriteFont* font, ::System::String* key, ::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin) -> ::ProjectZ::InGame::Interface::InterfaceLabel* {
    this->Translate = true;
    this->_textScale = 1.0f;
    this->OverrideText = __S(0);
    this->_textAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Center;
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    (this->TextColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor);
    (this->_font = font);
    (this->Size = size);
    (this->Margin = margin);
    if (::System::String::IsNullOrEmpty(key))
    {
        return this;
    }
    (this->_textKey = key);
    this->UpdateLanguageText();
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::__ctor_s_Point_Point(::System::String* key, ::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin) -> ::ProjectZ::InGame::Interface::InterfaceLabel* {
    this->::ProjectZ::InGame::Interface::InterfaceLabel::__ctor_SpriteFont_s_Point_Point(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteFont*>(nullptr), key, size, margin);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::__ctor_s(::System::String* key) -> ::ProjectZ::InGame::Interface::InterfaceLabel* {
    this->::ProjectZ::InGame::Interface::InterfaceLabel::__ctor_s_Point_Point(key, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Point::get_Zero());
    (this->Size = ::Microsoft::Xna::Framework::Point(static_cast<int32_t>((this->_textSize).X), static_cast<int32_t>((this->_textSize).Y)));
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::FilterUnsupportedCharacters(::System::String* input) -> ::System::String* {
    if (::System::String::IsNullOrEmpty(input))
    {
        return input;
    }
    if (this->get_UseChinaFont())
    {
        return input;
    }
    ::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>* supported = ([&]() -> ::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>* { auto __t1 = ([&]() -> ::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>* { auto __t2 = this->_font; return __t2 != nullptr ? (::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>*)__t2->get_Characters() : static_cast<::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>*>(nullptr); }()); return __t1 != nullptr ? (::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>*)__t1 : ::ProjectZ::InGame::Graphics::Resources::get_GameFont()->get_Characters(); }());
    ::System::Text::StringBuilder* result = ::System::gc_new<::System::Text::StringBuilder>(input->get_Length());
    for (char16_t c : ::System::iter(*(input)))
    {
        if (supported->Contains(c))
        {
            result->Append(c);
        }
        else
        {
            result->Append((char16_t)63);
        }
    }
    return result->ToString();
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::SetText(::System::String* strText) -> void {
    this->set_Text(this->FilterUnsupportedCharacters(strText));
    {
        try
        {
            (this->_textSize = (this->get_UseChinaFont() ? ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Graphics::Resources::get_ChinaFont()->MeasureString(this->get_Text())) : ([&]() -> ::Microsoft::Xna::Framework::Graphics::SpriteFont* { auto __t1 = this->_font; return __t1 != nullptr ? (::Microsoft::Xna::Framework::Graphics::SpriteFont*)__t1 : ::ProjectZ::InGame::Graphics::Resources::get_GameFont(); }())->MeasureString(this->get_Text())));
        }
        catch (...)
        {
            {
                this->set_Text(__S(0));
                (this->_textSize = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            }
        }
    }
    if ((this->Size != ::Microsoft::Xna::Framework::Point::get_Zero()))
    {
        float scaledW = ((this->_textSize).X * this->_textScale);
        float scaledH = ((this->_textSize).Y * this->_textScale);
        (this->_drawOffset = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(((this->Size).X / 2)) - (scaledW / 2.0f)), (static_cast<float>(((this->Size).Y / 2)) - (scaledH / 2.0f))));
        if (((this->get_TextAlignment() & ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left) != static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(0)))
        {
            ((this->_drawOffset).X = 0.0f);
        }
        else
        {
            if (((this->get_TextAlignment() & ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right) != static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(0)))
            {
                ((this->_drawOffset).X = (static_cast<float>((this->Size).X) - scaledW));
            }
        }
        if (((this->get_TextAlignment() & ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top) != static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(0)))
        {
            ((this->_drawOffset).Y = 0.0f);
        }
        else
        {
            if (((this->get_TextAlignment() & ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Bottom) != static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(0)))
            {
                ((this->_drawOffset).Y = (static_cast<float>((this->Size).Y) - scaledH));
            }
        }
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::UpdateLanguageText() -> void {
    if (::System::String::IsNullOrEmpty(this->OverrideText))
    {
        ::System::String* setText = ::ProjectZ::Game1::LanguageManager->GetString(this->_textKey, __S(38), false, false);
        this->SetText(setText);
    }
    else
    {
        this->SetText(this->OverrideText);
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    this->::ProjectZ::InGame::Interface::InterfaceElement::Draw(spriteBatch, drawPosition, scale, transparency);
    if ((!::System::String::op_Equality(this->OverrideText, __S(0)) || ((this->Translate && !::System::String::op_Equality(this->_textKey, static_cast<::System::String*>(nullptr))) && !::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->GetString(this->_textKey, __S(38), false, false), this->get_Text()))))
    {
        this->UpdateLanguageText();
    }
    if (::System::String::op_Equality(this->get_Text(), static_cast<::System::String*>(nullptr)))
    {
        return;
    }
    if (this->get_UseChinaFont())
    {
        ::MonoGame::Extended::BitmapFonts::BitmapFontExtensions::DrawString(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::get_ChinaFont(), this->get_Text(), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>(((drawPosition).X + ((this->_drawOffset).X * scale)))), static_cast<float>(static_cast<int32_t>(((drawPosition).Y + (((this->_drawOffset).Y + 1.0f) * scale))))), (this->TextColor * transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2((scale * this->_textScale), (scale * this->_textScale)), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>());
    }
    else
    {
        spriteBatch->DrawString(([&]() -> ::Microsoft::Xna::Framework::Graphics::SpriteFont* { auto __t1 = this->_font; return __t1 != nullptr ? (::Microsoft::Xna::Framework::Graphics::SpriteFont*)__t1 : ::ProjectZ::InGame::Graphics::Resources::get_GameFont(); }()), this->get_Text(), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>(((drawPosition).X + ((this->_drawOffset).X * scale)))), static_cast<float>(static_cast<int32_t>(((drawPosition).Y + (((this->_drawOffset).Y + 1.0f) * scale))))), (this->TextColor * transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2((scale * this->_textScale)), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::get_Font() -> ::Microsoft::Xna::Framework::Graphics::SpriteFont* {
    return ([&]() -> ::Microsoft::Xna::Framework::Graphics::SpriteFont* { auto __t1 = this->_font; return __t1 != nullptr ? (::Microsoft::Xna::Framework::Graphics::SpriteFont*)__t1 : ::ProjectZ::InGame::Graphics::Resources::get_GameFont(); }());
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::get_UseChinaFont() -> bool {
    return ((static_cast<::System::Object*>(this->_font) == static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)));
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::get_TextAlignment() -> ::ProjectZ::InGame::Interface::InterfaceElement_Gravities {
    return this->_textAlignment;
}

void ::ProjectZ::InGame::Interface::InterfaceLabel::set_TextAlignment(::ProjectZ::InGame::Interface::InterfaceElement_Gravities value) {
    (this->_textAlignment = value);
    if (!::System::String::op_Equality(this->get_Text(), static_cast<::System::String*>(nullptr)))
    {
        this->SetText(this->get_Text());
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceLabel::get_TextScale() -> float {
    return this->_textScale;
}

void ::ProjectZ::InGame::Interface::InterfaceLabel::set_TextScale(float value) {
    (this->_textScale = value);
    if (!::System::String::op_Equality(this->get_Text(), static_cast<::System::String*>(nullptr)))
    {
        this->SetText(this->get_Text());
    }
}

// ---- MapOverlay.cs
auto ::ProjectZ::InGame::Overlay::MapOverlay::__ctor(int32_t width, int32_t height, int32_t margin, bool fullMap) -> ::ProjectZ::InGame::Overlay::MapOverlay* {
    this->_recMap = ::Microsoft::Xna::Framework::Rectangle(8, 0, 144, 144);
    this->_recHide = ::Microsoft::Xna::Framework::Rectangle(167, 103, 9, 9);
    this->_recIcon = ::Microsoft::Xna::Framework::Rectangle(161, 1, 30, 30);
    this->_animationPlayer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animator>())->__ctor();
    this->_animationSelection = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animator>())->__ctor();
    this->_mapIcons = ::System::Array2<int32_t>::New(16, 16);
    this->_mapDialog = ::System::Array2<::System::String*>::Of({{__S(121), __S(121), __S(121), __S(121), __S(121), __S(121), __S(122), __S(123), __S(124), __S(121), __S(125), __S(121), __S(121), __S(121), __S(126), __S(121)}, {__S(127), __S(128), __S(121), __S(121), __S(121), __S(121), __S(129), __S(130), __S(121), __S(121), __S(121), __S(121), __S(121), __S(121), __S(121), __S(121)}, {__S(131), __S(131), __S(131), __S(131), __S(132), __S(133), __S(133), __S(133), __S(133), __S(133), __S(133), __S(134), __S(133), __S(133), __S(133), __S(133)}, {__S(135), __S(128), __S(131), __S(131), __S(131), __S(133), __S(136), __S(137), __S(133), __S(133), __S(133), __S(133), __S(133), __S(133), __S(133), __S(138)}, {__S(139), __S(140), __S(139), __S(139), __S(141), __S(142), __S(143), __S(143), __S(144), __S(144), __S(144), __S(128), __S(145), __S(145), __S(145), __S(145)}, {__S(139), __S(139), __S(139), __S(139), __S(141), __S(141), __S(143), __S(143), __S(144), __S(144), __S(144), __S(144), __S(145), __S(145), __S(145), __S(145)}, {__S(139), __S(139), __S(139), __S(139), __S(146), __S(147), __S(148), __S(148), __S(144), __S(144), __S(144), __S(144), __S(145), __S(145), __S(145), __S(145)}, {__S(139), __S(139), __S(139), __S(139), __S(141), __S(141), __S(148), __S(148), __S(144), __S(144), __S(144), __S(144), __S(145), __S(145), __S(145), __S(145)}, {__S(149), __S(150), __S(151), __S(152), __S(153), __S(153), __S(153), __S(153), __S(128), __S(153), __S(154), __S(153), __S(155), __S(156), __S(145), __S(145)}, {__S(139), __S(139), __S(157), __S(158), __S(153), __S(153), __S(153), __S(153), __S(153), __S(153), __S(153), __S(153), __S(159), __S(160), __S(145), __S(145)}, {__S(157), __S(161), __S(162), __S(157), __S(128), __S(153), __S(153), __S(153), __S(153), __S(153), __S(153), __S(153), __S(163), __S(156), __S(156), __S(156)}, {__S(164), __S(165), __S(128), __S(166), __S(153), __S(167), __S(168), __S(153), __S(153), __S(153), __S(153), __S(153), __S(156), __S(156), __S(156), __S(156)}, {__S(169), __S(169), __S(169), __S(169), __S(170), __S(170), __S(171), __S(171), __S(172), __S(172), __S(172), __S(172), __S(173), __S(173), __S(174), __S(174)}, {__S(169), __S(169), __S(175), __S(176), __S(170), __S(170), __S(177), __S(171), __S(172), __S(178), __S(172), __S(128), __S(173), __S(173), __S(174), __S(174)}, {__S(179), __S(179), __S(179), __S(180), __S(179), __S(179), __S(172), __S(172), __S(128), __S(172), __S(172), __S(172), __S(181), __S(181), __S(182), __S(174)}, {__S(179), __S(179), __S(183), __S(179), __S(179), __S(179), __S(184), __S(172), __S(172), __S(172), __S(172), __S(172), __S(181), __S(181), __S(174), __S(174)}});
    this->_renderScale = 1;
    this->_animTeleporters = ::System::Array<::ProjectZ::InGame::GameObjects::Base::Animator*>::New(4);
    this->_animDungeons = ::System::Array<::ProjectZ::InGame::GameObjects::Base::Animator*>::New(8);
    this->_manboPond = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animator>())->__ctor();
    this->_dungeonPosition = ::System::Array<::Microsoft::Xna::Framework::Point>::New(8);
    this->_manboPosition = ::Microsoft::Xna::Framework::Point(5, 4);
    (this->_width = width);
    (this->_height = height);
    (this->_margin = margin);
    (this->_fullMap = fullMap);
    (this->_mapIcons->at(6, 0) = 2);
    (this->_mapIcons->at(8, 0) = 4);
    (this->_mapIcons->at(10, 0) = 2);
    (this->_mapIcons->at(14, 0) = 3);
    (this->_mapIcons->at(0, 1) = 3);
    (this->_mapIcons->at(1, 1) = 2);
    (this->_mapIcons->at(6, 1) = 4);
    (this->_mapIcons->at(7, 1) = 4);
    (this->_mapIcons->at(4, 2) = 3);
    (this->_mapIcons->at(11, 2) = 3);
    (this->_mapIcons->at(0, 3) = 2);
    (this->_mapIcons->at(1, 3) = 2);
    (this->_mapIcons->at(6, 3) = 4);
    (this->_mapIcons->at(7, 3) = 1);
    (this->_mapIcons->at(15, 3) = 1);
    (this->_mapIcons->at(1, 4) = 4);
    (this->_mapIcons->at(5, 4) = 1);
    (this->_mapIcons->at(11, 4) = 2);
    (this->_mapIcons->at(4, 6) = 4);
    (this->_mapIcons->at(5, 6) = 1);
    (this->_mapIcons->at(0, 8) = 4);
    (this->_mapIcons->at(1, 8) = 1);
    (this->_mapIcons->at(2, 8) = 2);
    (this->_mapIcons->at(3, 8) = 2);
    (this->_mapIcons->at(8, 8) = 2);
    (this->_mapIcons->at(10, 8) = 2);
    (this->_mapIcons->at(12, 8) = 3);
    (this->_mapIcons->at(3, 9) = 1);
    (this->_mapIcons->at(12, 9) = 4);
    (this->_mapIcons->at(13, 9) = 4);
    (this->_mapIcons->at(1, 10) = 2);
    (this->_mapIcons->at(2, 10) = 2);
    (this->_mapIcons->at(4, 10) = 2);
    (this->_mapIcons->at(12, 10) = 4);
    (this->_mapIcons->at(0, 11) = 2);
    (this->_mapIcons->at(1, 11) = 2);
    (this->_mapIcons->at(2, 11) = 2);
    (this->_mapIcons->at(3, 11) = 1);
    (this->_mapIcons->at(5, 11) = 3);
    (this->_mapIcons->at(6, 11) = 4);
    (this->_mapIcons->at(2, 13) = 4);
    (this->_mapIcons->at(3, 13) = 3);
    (this->_mapIcons->at(6, 13) = 2);
    (this->_mapIcons->at(9, 13) = 3);
    (this->_mapIcons->at(11, 13) = 2);
    (this->_mapIcons->at(3, 14) = 2);
    (this->_mapIcons->at(8, 14) = 2);
    (this->_mapIcons->at(14, 14) = 4);
    (this->_mapIcons->at(2, 15) = 4);
    (this->_mapIcons->at(6, 15) = 2);
    (this->_dungeonPosition->at(0) = ::Microsoft::Xna::Framework::Point(3, 13));
    (this->_dungeonPosition->at(1) = ::Microsoft::Xna::Framework::Point(4, 2));
    (this->_dungeonPosition->at(2) = ::Microsoft::Xna::Framework::Point(5, 11));
    (this->_dungeonPosition->at(3) = ::Microsoft::Xna::Framework::Point(11, 2));
    (this->_dungeonPosition->at(4) = ::Microsoft::Xna::Framework::Point(9, 13));
    (this->_dungeonPosition->at(5) = ::Microsoft::Xna::Framework::Point(12, 8));
    (this->_dungeonPosition->at(6) = ::Microsoft::Xna::Framework::Point(14, 0));
    (this->_dungeonPosition->at(7) = ::Microsoft::Xna::Framework::Point(0, 1));
    return this;
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::Load() -> void {
    (this->_animationPlayer = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(185), false));
    (this->_animationSelection = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(186), false));
    this->_animationPlayer->Play_s(__S(96));
    this->_animationSelection->Play_s(__S(96));
    {
        int32_t i = 0;
        for (; (i < 8); (i++))
        {
            (this->_animDungeons->at(i) = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(187), false));
            this->_animDungeons->at(i)->Play_s(__S(96));
        }
    }
    (this->_manboPond = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(188), false));
    this->_manboPond->Play_s(__S(96));
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            (this->_animTeleporters->at(i) = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(189), false));
            this->_animTeleporters->at(i)->Play_s(__S(96));
        }
    }
    ::System::String* customMapOverlay = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(190));
    this->LoadMapDataFromFile(customMapOverlay);
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::LoadMapDataFromFile(::System::String* path) -> void {
    {
        try
        {
            if ((::System::String::IsNullOrEmpty(path) || (!::ProjectZ::InGame::Things::GameFS::Exists(path))))
            {
                return;
            }
            this->LoadMapData(::ProjectZ::InGame::Things::GameFS::ReadAllText(path));
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::LoadMapData(::System::String* content) -> void {
    if (::System::String::IsNullOrWhiteSpace(content))
    {
        return;
    }
    int32_t height = this->_mapDialog->GetLength(0);
    int32_t width = this->_mapDialog->GetLength(1);
    ::System::Collections::Generic::List<::System::Array<::System::String*>*>* dialogRows = ::System::gc_new<::System::Collections::Generic::List<::System::Array<::System::String*>*>>();
    ::System::Collections::Generic::List<::System::ValueTuple<int32_t, int32_t, int32_t>>* iconEntries = ::System::gc_new<::System::Collections::Generic::List<::System::ValueTuple<int32_t, int32_t, int32_t>>>();
    ::System::Collections::Generic::List<::System::ValueTuple<int32_t, int32_t, int32_t>>* dungeonEntries = ::System::gc_new<::System::Collections::Generic::List<::System::ValueTuple<int32_t, int32_t, int32_t>>>();
    bool hasDialog = false;
    bool hasIcons = false;
    bool hasDungeons = false;
    ::System::String* section = static_cast<::System::String*>(nullptr);
    for (::System::String* rawLine : ::System::iter(*(content->Split((char16_t)10, static_cast<::System::StringSplitOptions>(0)))))
    {
        ::System::String* line = rawLine->Trim();
        if (((((line->get_Length() == 0) || (static_cast<int32_t>(line->get_Chars(0)) == 59)) || (static_cast<int32_t>(line->get_Chars(0)) == 35)) || (((line->get_Length() >= 2) && (static_cast<int32_t>(line->get_Chars(0)) == 47)) && (static_cast<int32_t>(line->get_Chars(1)) == 47))))
        {
            continue;
        }
        if (((static_cast<int32_t>(line->get_Chars(0)) == 91) && (static_cast<int32_t>(line->get_Chars((line->get_Length() - 1))) == 93)))
        {
            (section = line->Substring(1, (line->get_Length() - 2))->Trim());
            if (::System::String::op_Equality(section, __S(191)))
            {
                (hasDialog = true);
            }
            else
            {
                if (::System::String::op_Equality(section, __S(192)))
                {
                    (hasIcons = true);
                }
                else
                {
                    if (::System::String::op_Equality(section, __S(193)))
                    {
                        (hasDungeons = true);
                    }
                }
            }
            continue;
        }
        if (::System::String::op_Equality(section, __S(191)))
        {
            ::System::Array<::System::String*>* cells = line->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
            {
                int32_t i = 0;
                for (; (i < cells->get_Length()); (i++))
                {
                    (cells->at(i) = cells->at(i)->Trim());
                }
            }
            dialogRows->Add(cells);
        }
        else
        {
            if (::System::String::op_Equality(section, __S(192)))
            {
                int32_t eq = line->IndexOf((char16_t)61);
                if ((eq < 0))
                {
                    continue;
                }
                ::System::Array<::System::String*>* coords = line->Substring(0, eq)->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
                int32_t ix{};
                int32_t iy{};
                int32_t value{};
                if (((((coords->get_Length() != 2) || (!::System::Prim<int32_t>::TryParse(coords->at(0)->Trim(), ix))) || (!::System::Prim<int32_t>::TryParse(coords->at(1)->Trim(), iy))) || (!::System::Prim<int32_t>::TryParse(line->Substring((eq + 1))->Trim(), value))))
                {
                    continue;
                }
                if (((((ix < 0) || (ix >= width)) || (iy < 0)) || (iy >= height)))
                {
                    continue;
                }
                iconEntries->Add(::System::ValueTuple<int32_t, int32_t, int32_t>(::System::ValueTuple<int32_t, int32_t, int32_t>(ix, iy, value)));
            }
            else
            {
                if (::System::String::op_Equality(section, __S(193)))
                {
                    int32_t eq = line->IndexOf((char16_t)61);
                    if ((eq < 0))
                    {
                        continue;
                    }
                    int32_t index_{};
                    if ((!::System::Prim<int32_t>::TryParse(line->Substring(0, eq)->Trim(), index_)))
                    {
                        continue;
                    }
                    ::System::Array<::System::String*>* coords = line->Substring((eq + 1))->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
                    int32_t dx{};
                    int32_t dy{};
                    if ((((coords->get_Length() != 2) || (!::System::Prim<int32_t>::TryParse(coords->at(0)->Trim(), dx))) || (!::System::Prim<int32_t>::TryParse(coords->at(1)->Trim(), dy))))
                    {
                        continue;
                    }
                    if (((index_ < 0) || (index_ >= this->_dungeonPosition->get_Length())))
                    {
                        continue;
                    }
                    if (((((dx < 0) || (dx >= width)) || (dy < 0)) || (dy >= height)))
                    {
                        continue;
                    }
                    dungeonEntries->Add(::System::ValueTuple<int32_t, int32_t, int32_t>(::System::ValueTuple<int32_t, int32_t, int32_t>(index_, dx, dy)));
                }
            }
        }
    }
    if (hasDialog)
    {
        if ((dialogRows->get_Count() != height))
        {
            return;
        }
        for (::System::Array<::System::String*>* row : ::System::iter(*(dialogRows)))
        {
            if ((row->get_Length() != width))
            {
                return;
            }
        }
        {
            int32_t y = 0;
            for (; (y < height); (y++))
            {
                {
                    int32_t x = 0;
                    for (; (x < width); (x++))
                    {
                        (this->_mapDialog->at(y, x) = dialogRows->get_Item(y)->at(x));
                    }
                }
            }
        }
    }
    if (hasIcons)
    {
        ::System::ArrayBase::Clear(static_cast<::System::ArrayBase*>(this->_mapIcons), 0, this->_mapIcons->get_Length());
        for (::System::ValueTuple<int32_t, int32_t, int32_t> e : ::System::iter(*(iconEntries)))
        {
            (this->_mapIcons->at((e).Item1, (e).Item2) = (e).Item3);
        }
    }
    if (hasDungeons)
    {
        for (::System::ValueTuple<int32_t, int32_t, int32_t> d : ::System::iter(*(dungeonEntries)))
        {
            (this->_dungeonPosition->at((d).Item1) = ::Microsoft::Xna::Framework::Point((d).Item2, (d).Item3));
        }
    }
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::UpdateRenderTarget() -> void {
    int32_t renderScale = ::System::Math::Max(1, ::ProjectZ::InGame::Graphics::HdTexture::GetScale(::ProjectZ::InGame::Graphics::Resources::get_SprMiniMap()));
    if (((((static_cast<::System::Object*>(this->_renderTarget) == static_cast<::System::Object*>(nullptr)) || (this->_renderScale != renderScale)) || (this->_renderTarget->get_Width() != (this->_width * renderScale))) || (this->_renderTarget->get_Height() != (this->_height * renderScale))))
    {
        { auto __t1 = this->_renderTarget; if (__t1 != nullptr) { __t1->Dispose(); } };
        (this->_renderScale = renderScale);
        (this->_renderTarget = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), (this->_width * renderScale), (this->_height * renderScale)));
    }
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::DisposeRenderTargets() -> void {
    {
        try
        {
            { auto __t1 = this->_renderTarget; if (__t1 != nullptr) { __t1->Dispose(); } };
            (this->_renderTarget = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::TileIsDiscovered(::Microsoft::Xna::Framework::Point tilePosition) -> bool {
    if (((((((tilePosition).X >= 0) && ((tilePosition).Y >= 0)) && ((tilePosition).X < ::ProjectZ::Game1::GameManager->MapVisibility->GetLength(0))) && ((tilePosition).Y < ::ProjectZ::Game1::GameManager->MapVisibility->GetLength(1))) && (this->_fullMap || ::ProjectZ::Game1::GameManager->MapVisibility->at((tilePosition).X, (tilePosition).Y))))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::Update() -> void {
    this->_animationPlayer->Update();
    this->_animationSelection->Update();
    if ((::ProjectZ::InGame::Things::GameSettings::MapTeleport > 0))
    {
        {
            int32_t i = 0;
            for (; (i < 8); (i++))
            {
                this->_animDungeons->at(i)->Update();
            }
        }
    }
    if ((::ProjectZ::InGame::Things::GameSettings::MapTeleport > 0))
    {
        {
            int32_t i = 0;
            for (; (i < 4); (i++))
            {
                this->_animTeleporters->at(i)->Update();
            }
        }
    }
    this->_manboPond->Update();
    int32_t mapIcon = this->_mapIcons->at((this->_selectionPosition).X, (this->_selectionPosition).Y);
    if (((mapIcon == 4) && !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_mapDialog->at((this->_selectionPosition).Y, (this->_selectionPosition).X), __S(7)), __S(73))))
    {
        (mapIcon = 0);
    }
    if ((((mapIcon != this->_shownSelection) || ((mapIcon != 0) && (!this->IsSelected))) && (!this->_iconAnimationRunning)))
    {
        if ((((this->TileIsDiscovered(this->_selectionPosition) && (mapIcon != 0)) && (this->_shownSelection == 0)) && this->IsSelected))
        {
            this->PlayStartAnimation();
        }
        else
        {
            this->PlayStopAnimation();
        }
    }
    if (this->_iconAnimationRunning)
    {
        (this->_animationCount += ((::ProjectZ::Game1::DeltaTime / 100.0f) * static_cast<float>(this->_iconAnimationDirection)));
        if ((static_cast<double>(this->_animationCount) >= 1.5707963267948966))
        {
            (this->_iconAnimationRunning = false);
            (this->_animationCount = 1.5707964f);
        }
        else
        {
            if ((this->_animationCount < 0.0f))
            {
                (this->_iconAnimationRunning = false);
                (this->_shownSelection = 0);
            }
        }
        (this->_animationState = static_cast<float>(::System::Math::Sin(static_cast<double>(this->_animationCount))));
    }
    if ((!this->IsSelected))
    {
        return;
    }
    if ((!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen))
    {
        this->UpdateInput();
    }
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::UpdateInput() -> void {
    if ((((::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Left) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Right)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Up)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Down)))
    {
        (this->_buttonDownCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    else
    {
        (this->_buttonDownCounter = 225.0);
    }
    if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Left, false) || (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Left) && (this->_buttonDownCounter < 0.0))))
    {
        (this->_buttonDownCounter += 50.0);
        this->MoveSelection((this->_selectionPosition + ::Microsoft::Xna::Framework::Point(-1, 0)));
    }
    if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Right, false) || (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Right) && (this->_buttonDownCounter < 0.0))))
    {
        (this->_buttonDownCounter += 50.0);
        this->MoveSelection((this->_selectionPosition + ::Microsoft::Xna::Framework::Point(1, 0)));
    }
    if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Up, false) || (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Up) && (this->_buttonDownCounter < 0.0))))
    {
        (this->_buttonDownCounter += 50.0);
        this->MoveSelection((this->_selectionPosition + ::Microsoft::Xna::Framework::Point(0, -1)));
    }
    if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Down, false) || (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Down) && (this->_buttonDownCounter < 0.0))))
    {
        (this->_buttonDownCounter += 50.0);
        this->MoveSelection((this->_selectionPosition + ::Microsoft::Xna::Framework::Point(0, 1)));
    }
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false))
    {
        if ((((((0 <= (this->_selectionPosition).X) && ((this->_selectionPosition).X < this->_mapDialog->GetLength(1))) && (0 <= (this->_selectionPosition).Y)) && ((this->_selectionPosition).Y < this->_mapDialog->GetLength(0))) && this->TileIsDiscovered(this->_selectionPosition)))
        {
            ::ProjectZ::Game1::GameManager->RunDialog(this->_mapDialog->at((this->_selectionPosition).Y, (this->_selectionPosition).X));
        }
        else
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::X, false))
    {
        bool validMapState = (::ProjectZ::Game1::GameManager->InGameOverlay->get_InventoryState() || this->_fullMap);
        ::Microsoft::Xna::Framework::Vector2 teleportPoint{};
        if (((!validMapState) || (!::ProjectZ::Game1::GameManager->InGameOverlay->TryGetMapTeleportTarget(this->_selectionPosition, teleportPoint))))
        {
            return;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body();
        (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 100.0f);
        ::ProjectZ::Game1::GameManager->InGameOverlay->ToggleInventoryMap();
        ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
        body->Position->Set_Vector2(teleportPoint);
        (body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        (body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction = 3);
        ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>* followers = ::ProjectZ::InGame::Map::MapManager::ObjLink->Followers;
        if ((followers->get_Count() > 0))
        {
            for (::ProjectZ::InGame::GameObjects::Base::GameObjectFollower* follower : ::System::iter(*(followers)))
            {
                ::Microsoft::Xna::Framework::Vector2 followerPos = ::Microsoft::Xna::Framework::Vector2((teleportPoint).X, ((teleportPoint).Y - 16.0f));
                follower->EntityPosition->Set_Vector2(followerPos);
                follower->SetFacingDirection(3);
            }
        }
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(::ProjectZ::InGame::Map::MapManager::ObjLink->Map, static_cast<int32_t>((teleportPoint).X), (static_cast<int32_t>((teleportPoint).Y) - 8), ::ProjectZ::InGame::Things::Values::LayerTop, __S(195), __S(196), true);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(197), true, 1.0f, 0.0f, false, 0.0f);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->ManboTeleport = false);
    }
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::PlayStartAnimation() -> void {
    (this->_iconPosition = ::Microsoft::Xna::Framework::Point(8, 8));
    ((this->_iconPosition).X += (((this->_selectionPosition).X >= (this->_mapIcons->GetLength(0) / 2)) ? 8 : (((this->_mapIcons->GetLength(0) * 8) - (this->_recIcon).Width) - 8)));
    ((this->_iconPosition).Y += (((this->_selectionPosition).Y >= (this->_mapIcons->GetLength(1) / 2)) ? (((this->_mapIcons->GetLength(1) * 8) - (this->_recIcon).Height) - 8) : 8));
    (this->_animationCount = 0.0f);
    (this->_iconAnimationDirection = 1);
    (this->_iconAnimationRunning = true);
    (this->_shownSelection = this->_mapIcons->at((this->_selectionPosition).X, (this->_selectionPosition).Y));
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::PlayStopAnimation() -> void {
    (this->_animationCount = 1.5707964f);
    (this->_iconAnimationDirection = -1);
    (this->_iconAnimationRunning = true);
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::OnFocus() -> void {
    (this->_shownSelection = 0);
    (this->_animationState = 0.0f);
    if (!::System::nullable_eq(::ProjectZ::Game1::GameManager->PlayerMapPosition, ::System::Nullable<::Microsoft::Xna::Framework::Point>{}))
    {
        (this->_selectionPosition = (::ProjectZ::Game1::GameManager->PlayerMapPosition).get_Value());
    }
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::MoveSelection(::Microsoft::Xna::Framework::Point newPosition) -> void {
    if (((newPosition).X < 0))
    {
        ((newPosition).X += ::ProjectZ::Game1::GameManager->MapVisibility->GetLength(0));
    }
    if (((newPosition).X >= ::ProjectZ::Game1::GameManager->MapVisibility->GetLength(0)))
    {
        ((newPosition).X -= ::ProjectZ::Game1::GameManager->MapVisibility->GetLength(0));
    }
    if (((newPosition).Y < 0))
    {
        ((newPosition).Y += ::ProjectZ::Game1::GameManager->MapVisibility->GetLength(1));
    }
    if (((newPosition).Y >= ::ProjectZ::Game1::GameManager->MapVisibility->GetLength(1)))
    {
        ((newPosition).Y -= ::ProjectZ::Game1::GameManager->MapVisibility->GetLength(1));
    }
    if ((this->TileIsDiscovered(newPosition) || ::ProjectZ::Game1::GameManager->InGameOverlay->get_MapFreeNavigation()))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(41), true, 1.0f, 0.0f, false, 0.0f);
        (this->_selectionPosition = newPosition);
        this->_animationSelection->Stop();
        this->_animationSelection->Play_s(__S(96));
    }
    else
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Rectangle drawPosition, ::Microsoft::Xna::Framework::Color color, ::System::Nullable<::Microsoft::Xna::Framework::Matrix> matrix) -> void {
    if ((static_cast<::System::Object*>(this->_renderTarget) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(13))->SetValue(this->get__scale());
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(2.0f);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue(this->_width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue(this->_height);
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect, matrix);
    spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_renderTarget), ((drawPosition).get_Location()).ToVector2(), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>{}, color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), (this->get__scale() / static_cast<float>(this->_renderScale)), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), matrix);
    if (!::System::nullable_eq(::ProjectZ::Game1::GameManager->PlayerMapPosition, ::System::Nullable<::Microsoft::Xna::Framework::Point>{}))
    {
        ::Microsoft::Xna::Framework::Point mapRectangle = ::Microsoft::Xna::Framework::Point(((drawPosition).X + this->_margin), ((drawPosition).Y + this->_margin));
        if ((((((::ProjectZ::InGame::Things::GameSettings::MapTeleport == 1) || (::ProjectZ::InGame::Things::GameSettings::MapTeleport == 3)) || ((::ProjectZ::InGame::Things::GameSettings::MapTeleport == 2) && ::ProjectZ::InGame::Map::MapManager::ObjLink->ManboTeleport)) && this->IsSelected) && ::ProjectZ::InGame::Map::MapManager::ObjLink->Map->IsOverworld))
        {
            {
                int32_t i = 0;
                for (; (i < 8); (i++))
                {
                    ::ProjectZ::InGame::Things::GameItemCollected* hasInstrument = ::ProjectZ::Game1::GameManager->GetItem(::System::String::Concat(__S(113), ::System::ToStr(i)));
                    if (((static_cast<::System::Object*>(hasInstrument) == static_cast<::System::Object*>(nullptr)) || (hasInstrument->Count < 1)))
                    {
                        continue;
                    }
                    ::Microsoft::Xna::Framework::Vector2 animLocation = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((mapRectangle).X) + (static_cast<float>(((8 + ((this->_dungeonPosition->at(i)).X * 8)) + 1)) * this->get__scale())), (static_cast<float>((mapRectangle).Y) + (static_cast<float>(((8 + ((this->_dungeonPosition->at(i)).Y * 8)) + 1)) * this->get__scale())));
                    this->_animDungeons->at(i)->DrawBasic(spriteBatch, animLocation, color, this->get__scale());
                }
            }
        }
        if ((((((::ProjectZ::InGame::Things::GameSettings::MapTeleport == 1) || (::ProjectZ::InGame::Things::GameSettings::MapTeleport == 3)) || ((::ProjectZ::InGame::Things::GameSettings::MapTeleport == 2) && ::ProjectZ::InGame::Map::MapManager::ObjLink->ManboTeleport)) && this->IsSelected) && ::ProjectZ::InGame::Map::MapManager::ObjLink->Map->IsOverworld))
        {
            for (::System::Collections::Generic::KeyValuePair<::Microsoft::Xna::Framework::Point, ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>> entry : ::System::iter(*(::ProjectZ::Game1::GameManager->InGameOverlay->TeleportMap)))
            {
                if (((((entry).get_Value()).Item1 < 100) || (((entry).get_Value()).Item1 > 103)))
                {
                    continue;
                }
                int32_t id = (((entry).get_Value()).Item1 - 100);
                if (((id < 0) || (id >= this->_animTeleporters->get_Length())))
                {
                    continue;
                }
                if (!::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(::System::String::Concat(__S(198), ::System::ToStr(id))), __S(73)))
                {
                    continue;
                }
                ::Microsoft::Xna::Framework::Vector2 animLocation = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((mapRectangle).X) + (static_cast<float>(((8 + (((entry).get_Key()).X * 8)) + 1)) * this->get__scale())), (static_cast<float>((mapRectangle).Y) + (static_cast<float>(((8 + (((entry).get_Key()).Y * 8)) + 1)) * this->get__scale())));
                this->_animTeleporters->at(id)->DrawBasic(spriteBatch, animLocation, color, this->get__scale());
            }
        }
        if (((::ProjectZ::InGame::Things::GameSettings::MapTeleport >= 2) && ::ProjectZ::InGame::Map::MapManager::ObjLink->ManboTeleport))
        {
            ::Microsoft::Xna::Framework::Vector2 manboLocation = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((mapRectangle).X) + (static_cast<float>(((8 + ((this->_manboPosition).X * 8)) + 1)) * this->get__scale())), (static_cast<float>((mapRectangle).Y) + (static_cast<float>(((8 + ((this->_manboPosition).Y * 8)) + 1)) * this->get__scale())));
            this->_manboPond->DrawBasic(spriteBatch, manboLocation, color, this->get__scale());
        }
        ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((mapRectangle).X) + (static_cast<float>(((8 + (((::ProjectZ::Game1::GameManager->PlayerMapPosition).get_Value()).X * 8)) + 2)) * this->get__scale())), (static_cast<float>((mapRectangle).Y) + (static_cast<float>(((8 + (((::ProjectZ::Game1::GameManager->PlayerMapPosition).get_Value()).Y * 8)) + 2)) * this->get__scale())));
        this->_animationPlayer->DrawBasic(spriteBatch, position, color, this->get__scale());
        if (this->IsSelected)
        {
            (position = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((mapRectangle).X) + (static_cast<float>(((8 + ((this->_selectionPosition).X * 8)) + 1)) * this->get__scale())), (static_cast<float>((mapRectangle).Y) + (static_cast<float>(((8 + ((this->_selectionPosition).Y * 8)) + 1)) * this->get__scale()))));
            this->_animationSelection->DrawBasic(spriteBatch, position, color, this->get__scale());
        }
        if ((this->_shownSelection > 0))
        {
            ::Microsoft::Xna::Framework::Point iconPosition = ::Microsoft::Xna::Framework::Point(((mapRectangle).X + static_cast<int32_t>((static_cast<float>((this->_iconPosition).X) * this->get__scale()))), ((mapRectangle).Y + static_cast<int32_t>((static_cast<float>((this->_iconPosition).Y) * this->get__scale()))));
            this->DrawIcon(spriteBatch, iconPosition, this->_shownSelection, this->get__scale(), this->_animationState);
        }
    }
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::DrawRenderTarget(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->UpdateRenderTarget();
    if ((static_cast<::System::Object*>(this->_renderTarget) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(this->_renderTarget);
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::Microsoft::Xna::Framework::Matrix::CreateScale(static_cast<float>(this->_renderScale)))));
    this->DrawMap(spriteBatch);
    spriteBatch->End();
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::DrawMap(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Point mapRectangle = ::Microsoft::Xna::Framework::Point(this->_margin, this->_margin);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprMiniMap(), ::Microsoft::Xna::Framework::Rectangle((mapRectangle).X, (mapRectangle).Y, (this->_recMap).Width, (this->_recMap).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_recMap)), ::Microsoft::Xna::Framework::Color::get_White());
    if ((!this->_fullMap))
    {
        {
            int32_t x = 0;
            for (; (x < 16); (x++))
            {
                {
                    int32_t y = 0;
                    for (; (y < 16); (y++))
                    {
                        if ((!::ProjectZ::Game1::GameManager->MapVisibility->at(x, y)))
                        {
                            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprMiniMap(), ::Microsoft::Xna::Framework::Rectangle((((mapRectangle).X + 8) + (x * 8)), (((mapRectangle).Y + 8) + (y * 8)), (this->_recHide).Width, (this->_recHide).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_recHide)), ::Microsoft::Xna::Framework::Color::get_White());
                        }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::DrawIcon(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point position, int32_t icon, float scale, float animationPercentage) -> void {
    int32_t width = (static_cast<int32_t>(((static_cast<float>((this->_recIcon).Width) * scale) * animationPercentage)) / 2);
    int32_t height = (static_cast<int32_t>(((static_cast<float>((this->_recIcon).Height) * scale) * animationPercentage)) / 2);
    int32_t posX = (((position).X + static_cast<int32_t>(((static_cast<float>((this->_recIcon).Width) * scale) / 2.0f))) - width);
    int32_t posY = (((position).Y + static_cast<int32_t>(((static_cast<float>((this->_recIcon).Height) * scale) / 2.0f))) - height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprMiniMap(), ::Microsoft::Xna::Framework::Rectangle(posX, posY, (width * 2), (height * 2)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_recIcon).X + ((this->_recIcon).Width * (icon - 1))), (this->_recIcon).Y, (this->_recIcon).Width, (this->_recIcon).Height))), ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::get__scale() -> float {
    return ::ProjectZ::Game1::GameManager->InGameOverlay->get_Scale();
}

auto ::ProjectZ::InGame::Overlay::MapOverlay::get_SelectionPosition() -> ::Microsoft::Xna::Framework::Point {
    return this->_selectionPosition;
}

// ---- DataMapSerializer.cs
auto ::ProjectZ::InGame::SaveLoad::DataMapSerializer::SaveDialog(::System::Array2<::System::String*>* data) -> void {
    auto __c_data = ::System::gc_new<::System::Cell<::System::Array2<::System::String*>*>>(data);
    ::ProjectZ::Game1::UiManager->EnqueueDeferredAction(::System::Delegate<void()>::New({__c_data}, [=]() -> void
        {
            ::ProjectZ::InGame::SaveLoad::DataMapSerializer::SaveDialogInternal(__c_data->v);
            return;
        }));
}

auto ::ProjectZ::InGame::SaveLoad::DataMapSerializer::SaveDialogInternal(::System::Array2<::System::String*>* data) -> void {
    ::System::String* path{};
    if (::ProjectZ::Game1::get_FileDialogService()->TrySave(__S(3523), static_cast<::System::String*>(nullptr), path))
    {
        ::ProjectZ::InGame::SaveLoad::DataMapSerializer::SaveData(path, data);
    }
}

auto ::ProjectZ::InGame::SaveLoad::DataMapSerializer::LoadDialog(::System::Delegate<void(::System::Array2<::System::String*>*)>* onLoad) -> void {
    auto __c_onLoad = ::System::gc_new<::System::Cell<::System::Delegate<void(::System::Array2<::System::String*>*)>*>>(onLoad);
    ::ProjectZ::Game1::UiManager->EnqueueDeferredAction(::System::Delegate<void()>::New({__c_onLoad}, [=]() -> void
        {
            ::ProjectZ::InGame::SaveLoad::DataMapSerializer::LoadDialogInternal(__c_onLoad->v);
            return;
        }));
}

auto ::ProjectZ::InGame::SaveLoad::DataMapSerializer::LoadDialogInternal(::System::Delegate<void(::System::Array2<::System::String*>*)>* onLoad) -> void {
    ::System::String* path{};
    if (::ProjectZ::Game1::get_FileDialogService()->TryOpen(__S(3523), static_cast<::System::String*>(nullptr), path))
    {
        onLoad->Invoke(::ProjectZ::InGame::SaveLoad::DataMapSerializer::LoadData(path));
    }
}

auto ::ProjectZ::InGame::SaveLoad::DataMapSerializer::SaveData(::System::String* path, ::System::Array2<::System::String*>* data) -> void {
    ::System::String* dir = ::System::IO::Path::GetDirectoryName(path);
    if ((!::System::String::IsNullOrEmpty(dir)))
    {
        ::System::IO::Directory::CreateDirectory(dir);
    }
    ::System::IO::StreamWriter* writer = ::System::gc_new<::System::IO::StreamWriter>(path);
    ::System::Finally __dispose_writer([&]{ if (writer) writer->Dispose(); });
    writer->WriteLine(data->GetLength(0));
    writer->WriteLine(data->GetLength(1));
    {
        int32_t y = 0;
        for (; (y < data->GetLength(1)); (y++))
        {
            ::System::String* line = __S(0);
            {
                int32_t x = 0;
                for (; (x < data->GetLength(0)); (x++))
                {
                    (line = ::System::String::Concat(line, ::System::String::Concat(([&]() -> ::System::String* { auto __t1 = data->at(x, y); return __t1 != nullptr ? (::System::String*)__t1 : __S(0); }()), __S(3524))));
                }
            }
            writer->WriteLine(line);
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::DataMapSerializer::LoadData(::System::String* path) -> ::System::Array2<::System::String*>* {
    ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenReadAny(path);
    ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
    ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(stream);
    ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
    int32_t lengthX{};
    int32_t lengthY{};
    if (((((!::System::Prim<int32_t>::TryParse(reader->ReadLine(), lengthX)) || (!::System::Prim<int32_t>::TryParse(reader->ReadLine(), lengthY))) || (lengthX < 0)) || (lengthY < 0)))
    {
        throw static_cast<::System::Exception*>(::System::gc_new<::System::IO::InvalidDataException>(::System::String::Concat({__S(3525), path, __S(3526)})));
    }
    std::unordered_map<std::u16string, ::System::String*> __interned;   // [perf-intern]
    ::System::Array2<::System::String*>* output = ::System::Array2<::System::String*>::New(lengthX, lengthY);
    {
        int32_t y = 0;
        for (; (y < lengthY); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < lengthX); (x++))
                {
                    (output->at(x, y) = __S(0));
                }
            }
        }
    }
    {
        int32_t y = 0;
        for (; (y < lengthY); (y++))
        {
            ::System::String* line = reader->ReadLine();
            if (::System::String::op_Equality(line, static_cast<::System::String*>(nullptr)))
            {
                break;
            }
            ::System::Array<::System::String*>* split = line->Split((char16_t)59, static_cast<::System::StringSplitOptions>(0));
            int32_t max_ = ::System::Math::Min(lengthX, split->get_Length());
            {
                int32_t x = 0;
                for (; (x < max_); (x++))
                {
                    // [perf-intern] one shared instance per distinct value (music ids,
                    // dig items): the overworld grids held ~28k copies of a few strings.
                    ::System::String* __v = split->at(x);
                    if (__v == nullptr || __v->s.empty()) __v = __S(0);
                    else {
                        auto __it = __interned.find(__v->s);
                        if (__it != __interned.end()) __v = __it->second;
                        else __interned.emplace(__v->s, __v);
                    }
                    (output->at(x, y) = __v);
                }
            }
        }
    }
    return output;
}

// ---- SaveStateManager.cs
auto ::ProjectZ::InGame::SaveLoad::SaveStateManager::LoadSaveData() -> void {
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            ::ProjectZ::InGame::SaveLoad::SaveManager* saveManager = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::SaveManager>())->__ctor();
            if (saveManager->LoadFile(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(i)))))
            {
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i) = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::SaveStateManager_SaveState>())->__ctor());
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Name = saveManager->GetString_s(__S(72)));
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CurrentHealth = saveManager->GetInt_s(__S(3579)));
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->MaxHearts = saveManager->GetInt_s(__S(3576)));
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CurrentRupees = saveManager->GetInt_s_i(__S(3586), 0));
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CurrentShells = saveManager->get_ShellCount());
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Deaths = saveManager->GetInt_s_i(__S(3577), 0));
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CloakType = saveManager->GetInt_s_i(__S(554), 0));
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->TotalPlaytime = saveManager->GetFloat_s_f(__S(3582), 0.0f));
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->SwordLevel2 = saveManager->get_HasSwordLevel2());
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->MirrorShield = saveManager->get_HasMirrorShield());
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Thief = saveManager->GetBool(__S(3575), false));
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->GameCleared = saveManager->GetBool(__S(3583), false));
                {
                    int32_t j = 0;
                    for (; (j < 8); (j++))
                    {
                        (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Instruments->at(j) = saveManager->HasInstrument(j));
                    }
                }
            }
            else
            {
                (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i) = static_cast<::ProjectZ::InGame::SaveLoad::SaveStateManager_SaveState*>(nullptr));
            }
        }
    }
}

// ---- IntroScreen.cs
auto ::ProjectZ::InGame::Screens::IntroScreen::__ctor(::System::String* screenId) -> ::ProjectZ::InGame::Screens::IntroScreen* {
    this->_thunder = ::System::Array<::ProjectZ::InGame::GameObjects::Base::Animator*>::New(2);
    this->_thunderPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(2);
    this->_thunderCounts = ::System::Array<float>::Of({1000.0f, 2000.0f});
    this->_scale = 1;
    this->_marinStates = ::System::Array<::ProjectZ::InGame::Screens::IntroScreen_MarinState>::Of({::ProjectZ::InGame::Screens::IntroScreen_MarinState::WalkSlow, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Stand, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Run, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Stand, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Walk, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Stand, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Walk, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Stand, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Walk, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Stand, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Hold, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Push, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Hold, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Push, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Hold, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Push, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Hold, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Push, ::ProjectZ::InGame::Screens::IntroScreen_MarinState::End});
    this->_marinTimes = ::System::Array<int32_t>::Of({1000, 1100, 900, 1300, 200, 2000, 500, 2100, 200, 400, 200, 250, 750});
    this->_marinGoalPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-150.0f, 219.0f), ::Microsoft::Xna::Framework::Vector2(-94.0f, 219.0f), ::Microsoft::Xna::Framework::Vector2(-72.0f, 219.0f), ::Microsoft::Xna::Framework::Vector2(-64.0f, 219.0f), ::Microsoft::Xna::Framework::Vector2(-18.0f, 219.0f)});
    this->_oceanCloudRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, 32, 32);
    this->_thunderCount = 250.0f;
    this->_oceanRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 144, 32, 32);
    this->_ocean0Rectangle = ::Microsoft::Xna::Framework::Rectangle(0, 288, 32, 16);
    this->_ocean1Rectangle = ::Microsoft::Xna::Framework::Rectangle(0, 306, 32, 16);
    this->_ocean2Rectangle = ::Microsoft::Xna::Framework::Rectangle(0, 324, 32, 16);
    this->_thunderFrame = ::System::Array<int32_t>::Of({1, 0, 1, 2, 1, 0, 1, 2, 1, 0, 1, 2, 1, 0});
    this->_treesRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 320, 32, 46);
    this->_sandRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 364, 32, 16);
    this->_waveRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, 32, 24);
    this->_lightPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(7.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(41.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 19.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 56.0f), ::Microsoft::Xna::Framework::Vector2(34.0f, 9.0f), ::Microsoft::Xna::Framework::Vector2(55.0f, 9.0f), ::Microsoft::Xna::Framework::Vector2(72.0f, 9.0f), ::Microsoft::Xna::Framework::Vector2(96.0f, 9.0f), ::Microsoft::Xna::Framework::Vector2(34.0f, 47.0f), ::Microsoft::Xna::Framework::Vector2(55.0f, 47.0f), ::Microsoft::Xna::Framework::Vector2(72.0f, 47.0f), ::Microsoft::Xna::Framework::Vector2(90.0f, 47.0f), ::Microsoft::Xna::Framework::Vector2(119.0f, 47.0f)});
    this->_oceanShoreCounter = 3600.0f;
    this->_screenWidth = 160;
    this->_screenHeight = 144;
    this->StrandFadeTime = 600.0f;
    this->_loadingTransparency = 0.75f;
    this->_waveTimes = ::System::Array<int32_t>::Of({500, 200, 200, 200, 500, 200, 200, 200, 200, 200});
    this->intro_sky_red = 24;
    this->intro_sky_grn = 56;
    this->intro_sky_blu = 40;
    this->intro_ocean_red = 0;
    this->intro_ocean_grn = 32;
    this->intro_ocean_blu = 168;
    this->intro_ocean_lightning1_red = 32;
    this->intro_ocean_lightning1_grn = 32;
    this->intro_ocean_lightning1_blu = 168;
    this->intro_ocean_lightning2_red = 96;
    this->intro_ocean_lightning2_grn = 96;
    this->intro_ocean_lightning2_blu = 232;
    this->intro_ocean_bottom_red = 16;
    this->intro_ocean_bottom_grn = 0;
    this->intro_ocean_bottom_blu = 104;
    this->intro_ocean_island_red = 104;
    this->intro_ocean_island_grn = 96;
    this->intro_ocean_island_blu = 248;
    this->title_screen_sky_red = 248;
    this->title_screen_sky_grn = 248;
    this->title_screen_sky_blu = 248;
    this->::ProjectZ::InGame::Screens::Screen::__ctor(screenId);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3711));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_raftSkyColor = ::Microsoft::Xna::Framework::Color(this->intro_sky_red, this->intro_sky_grn, this->intro_sky_blu));
    ::Microsoft::Xna::Framework::Color ocean_01 = ::Microsoft::Xna::Framework::Color(this->intro_ocean_red, this->intro_ocean_grn, this->intro_ocean_blu);
    ::Microsoft::Xna::Framework::Color ocean_02 = ::Microsoft::Xna::Framework::Color(this->intro_ocean_lightning1_red, this->intro_ocean_lightning1_grn, this->intro_ocean_lightning1_blu);
    ::Microsoft::Xna::Framework::Color ocean_03 = ::Microsoft::Xna::Framework::Color(this->intro_ocean_lightning2_red, this->intro_ocean_lightning2_grn, this->intro_ocean_lightning2_blu);
    (this->_raftOceanColor = ::System::Array<::Microsoft::Xna::Framework::Color>::Of({ocean_01, ocean_02, ocean_03}));
    (this->_raftLowerColor = ::Microsoft::Xna::Framework::Color(this->intro_ocean_bottom_red, this->intro_ocean_bottom_grn, this->intro_ocean_bottom_blu));
    (this->_islandOcean = ::Microsoft::Xna::Framework::Color(this->intro_ocean_island_red, this->intro_ocean_island_grn, this->intro_ocean_island_blu));
    (this->_titleScreenSky = ::Microsoft::Xna::Framework::Color(this->title_screen_sky_red, this->title_screen_sky_grn, this->title_screen_sky_blu));
    return this;
}

auto ::ProjectZ::InGame::Screens::IntroScreen::Snap(float value) -> float {
    return (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(value) : static_cast<float>((::System::Math::Round(static_cast<double>((value * static_cast<float>(this->_scale)))) / static_cast<double>(this->_scale))));
}

auto ::ProjectZ::InGame::Screens::IntroScreen::SnapFree_f(float value) -> float {
    return (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(value) : value);
}

auto ::ProjectZ::InGame::Screens::IntroScreen::SnapFree_Vector2(::Microsoft::Xna::Framework::Vector2 value) -> ::Microsoft::Xna::Framework::Vector2 {
    return (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((value).X), ::System::MathF::Round((value).Y)) : value);
}

auto ::ProjectZ::InGame::Screens::IntroScreen::ParallaxOffset(float cameraX, float factor, bool roundSubPixel) -> float {
    if ((!::ProjectZ::InGame::Things::GameSettings::PixelSnapping))
    {
        return (roundSubPixel ? static_cast<float>((::System::Math::Round(static_cast<double>(((cameraX * factor) * static_cast<float>(this->_scale)))) / static_cast<double>(this->_scale))) : (cameraX * factor));
    }
    float snapped = ::System::MathF::Round(cameraX);
    return (snapped - ::System::MathF::Round((snapped * (1.0f - factor))));
}

auto ::ProjectZ::InGame::Screens::IntroScreen::ParallaxRatio(float cameraX, int32_t numerator, int32_t denominator) -> float {
    if ((!::ProjectZ::InGame::Things::GameSettings::PixelSnapping))
    {
        return (cameraX * (1.0f - (static_cast<float>(numerator) / static_cast<float>(denominator))));
    }
    int32_t snapped = static_cast<int32_t>(::System::MathF::Round(cameraX));
    return static_cast<float>((snapped - ::ProjectZ::InGame::Screens::IntroScreen::FloorDiv((snapped * numerator), denominator)));
}

auto ::ProjectZ::InGame::Screens::IntroScreen::FloorDiv(int32_t a, int32_t b) -> int32_t {
    return static_cast<int32_t>(::System::Math::Floor((static_cast<double>(a) / static_cast<double>(b))));
}

auto ::ProjectZ::InGame::Screens::IntroScreen::Load(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    if (this->_loaded)
    {
        return;
    }
    (this->_loaded = true);
    (this->_spriteOceanBoat = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3712)));
    (this->_spriteBackground = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3713)));
    (this->_spriteMountain = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3714)));
    (this->_spriteLogo0 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3715)));
    (this->_spriteLogo1 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3716)));
    (this->_spriteDX = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3717)));
    (this->_spriteBigN = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3718)));
    ((this->_mountainLeftPosition).X = static_cast<float>((((-(this->_spriteBackground->SourceRectangle).Width) / 2) - (this->_spriteMountain->SourceRectangle).Width)));
    ((this->_mountainLeftPosition).Y = 0.0f);
    ((this->_mountainRightPosition).X = static_cast<float>(((this->_spriteBackground->SourceRectangle).Width / 2)));
    ((this->_mountainRightPosition).Y = 0.0f);
    ((this->_treePosition).X = 0.0f);
    ((this->_treePosition).Y = static_cast<float>(((this->_spriteBackground->SourceRectangle).Height - 16)));
    ((this->_wavePosition).X = (this->_treePosition).X);
    ((this->_wavePosition).Y = (((this->_treePosition).Y + static_cast<float>((this->_treesRectangle).Height)) + 16.0f));
    ((this->_logoPosition).X = static_cast<float>((((-(this->_spriteBackground->SourceRectangle).Width) / 2) + 16)));
    ((this->_logoPosition).Y = 3.0f);
    (this->_sprOcean = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3719)));
    (this->_sprRain = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3720)));
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_eng = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3721)));
#ifndef __3DS__
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_chn = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3722)));
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_deu = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3723)));
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_esp = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3724)));
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_fre = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3725)));
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_ind = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3726)));
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_ita = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3727)));
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_por = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3728)));
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_rus = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3729)));
    (::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_swe = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3730)));
#endif
    (this->_sprCloud = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3731)));
    (this->_sprWaves = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3732)));
    (this->_loadingAnimator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3733), false));
    this->_loadingAnimator->Play_s(__S(96));
    (this->_thunder->at(0) = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3734), false));
    (this->_thunder->at(1) = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3734), false));
    (this->_linkBoatAnimator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3735), false));
    (this->_marinAnimator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3736), false));
    (this->_linkAnimator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3737), false));
    (this->_lightAnimation = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3738), false));
}

auto ::ProjectZ::InGame::Screens::IntroScreen::RefreshIntroResources() -> void {
    using Resources = ::ProjectZ::InGame::Graphics::Resources;
    this->_spriteLogo0 = Resources::GetSprite(__S(3715));
    this->_spriteLogo1 = Resources::GetSprite(__S(3716));
    this->_spriteDX = Resources::GetSprite(__S(3717));
    if (!::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56))) return;

    // Chinese branding is optional and separate from the beach, mountains and icons.
    // Don't use GetTexture here: it can resolve a missing localized name to the base PNG.
    static bool triedChineseTitle = false;
    if (!triedChineseTitle) {
        triedChineseTitle = true;
        auto*& texture = ::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_chn;
        if (!Resources::TextureList->TryGetValue(__S(3722), texture) || !texture || texture->disposed) {
            auto* path = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(2951), __S(3722));
            if (::ProjectZ::InGame::Things::GameFS::Exists(path)) Resources::TryLoadTextures(texture, path);
        }
    }

    auto* texture = ::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_chn;
    if (!texture || texture->disposed || !texture->tex) return;
    auto findChinese = [texture](::System::String* key) -> ::ProjectZ::InGame::Graphics::DictAtlasEntry* {
        ::ProjectZ::InGame::Graphics::DictAtlasEntry* entry = nullptr;
        // The intro atlas may key its entries with the language tag ("..._chn") or without it.
        for (int pass = 0; pass < 2; ++pass) {
            auto* id = pass == 0 ? ::System::String::Concat(key, __S(3739)) : key;
            if (!Resources::SpriteAtlasChn->TryGetValue(id, entry) || !entry || entry->Texture != texture) { entry = nullptr; continue; }
            const auto& r = entry->ScaledRectangle;
            if (r.X >= 0 && r.Y >= 0 && r.Width > 0 && r.Height > 0 && r.get_Right() <= texture->w && r.get_Bottom() <= texture->h) return entry;
            entry = nullptr;
        }
        return nullptr;
    };
    auto* logo0 = findChinese(__S(3715));
    auto* logo1 = findChinese(__S(3716));
    auto* dx = findChinese(__S(3717));
    if (logo0 && logo1 && dx) {
        // The Chinese logo's (R) mark sits in the last column of the 128 px sprite; give the
        // entry two transparent columns of margin so no sampling edge can clip it.
        auto widen = [](::ProjectZ::InGame::Graphics::DictAtlasEntry* e, int px) -> ::ProjectZ::InGame::Graphics::DictAtlasEntry* {
            auto* n = ::System::gc_new<::ProjectZ::InGame::Graphics::DictAtlasEntry>();
            n->Texture = e->Texture;
            n->SourceRectangle = e->SourceRectangle;
            n->ScaledRectangle = e->ScaledRectangle;
            n->Origin = e->Origin;
            n->TexelScale = e->TexelScale;
            n->SourceRectangle.Width += px;
            n->ScaledRectangle.Width += px * (e->TexelScale > 0 ? e->TexelScale : 1);
            return n;
        };
        this->_spriteLogo0 = widen(logo0, 8);
        {
            char l[192];
            std::snprintf(l, sizeof l, "[cn] logo src=%d,%d %dx%d scaled=%d,%d %dx%d texel=%d tex=%dx%d",
                logo0->SourceRectangle.X, logo0->SourceRectangle.Y, logo0->SourceRectangle.Width, logo0->SourceRectangle.Height,
                logo0->ScaledRectangle.X, logo0->ScaledRectangle.Y, logo0->ScaledRectangle.Width, logo0->ScaledRectangle.Height,
                logo0->TexelScale, texture->w, texture->h);
            ::System::gc::memLogLine(l);
        }
        this->_spriteLogo1 = logo1;
        this->_spriteDX = dx;
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::OnLoad() -> void {
    this->Init();
}

auto ::ProjectZ::InGame::Screens::IntroScreen::Init() -> void {
    this->_linkAnimator->Play_s(__S(96));
    this->_marinAnimator->Play_s(__S(232));
    this->_lightAnimation->Stop();
    (this->_logoState = 0.0f);
    (this->_dxFadeInDelay = 0.0f);
    (this->_dxFadeInAlpha = 0.0f);
    (this->_currentState = ::ProjectZ::InGame::Screens::IntroScreen_States::OceanCamera);
    (this->_cameraCenter = ::Microsoft::Xna::Framework::Vector2(-220.0f, 55.0f));
    ::ProjectZ::Game1::AudioManager->ResetMusic();
    ::ProjectZ::Game1::AudioManager->StopMusic_b(false);
    ::ProjectZ::Game1::AudioManager->SetMusic(25, 0, true);
    ::ProjectZ::Game1::AudioManager->SetMusicVolumeMultiplier(1.0f);
    ::ProjectZ::Game1::AudioManager->PlayMusic(true);
    ::ProjectZ::Game1::AudioManager->SetMusicStopTime(51.25f);
}

auto ::ProjectZ::InGame::Screens::IntroScreen::Update(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    if ((::ProjectZ::Game1::get_FinishedLoading() && ::ProjectZ::Game1::AutoLoadSave))
    {
        int32_t LoadSlot = ((((::ProjectZ::Game1::AutoLoadSlot >= 0) && (::ProjectZ::Game1::AutoLoadSlot <= 3))) ? ::ProjectZ::Game1::AutoLoadSlot : 0);
        (::ProjectZ::Game1::AutoLoadSave = false);
        if (::ProjectZ::InGame::SaveLoad::SaveManager::FileExists(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::Prim<int32_t>::ToString(LoadSlot)))))
        {
            ::ProjectZ::Game1::ScreenManager->ChangeScreen(__S(55));
            ::ProjectZ::Game1::GameManager->LoadSaveFile(LoadSlot);
        }
    }
    if (::ProjectZ::Game1::AudioManager->GetMusicStopTimeExpired())
    {
        ::ProjectZ::Game1::AudioManager->SetMusic(0, 0, true);
        ::ProjectZ::Game1::AudioManager->PlayMusic(true);
    }
    if ((::ProjectZ::Game1::get_FinishedLoading() && (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false))))
    {
        if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::StrandLogo))
        {
            ::ProjectZ::Game1::ScreenManager->ChangeScreen(__S(3152));
        }
        else
        {
            ::ProjectZ::Game1::AudioManager->SetMusic(12, 0, true);
            (this->_strandFadeCount = 0.0f);
            (this->_cameraState = 0.0f);
            (this->_cameraCenter = ::Microsoft::Xna::Framework::Vector2(0.0f, (((this->_logoPosition).Y + static_cast<float>((this->_spriteLogo0->ScaledRectangle).Height)) + 5.0f)));
            (this->_cameraStart = this->_cameraCenter);
            (this->_cameraTarget = ::Microsoft::Xna::Framework::Vector2((this->_cameraCenter).X, (((this->_logoPosition).Y + static_cast<float>((this->_spriteLogo0->ScaledRectangle).Height)) + 5.0f)));
            (this->_logoCounter = 1500.0f);
            (this->_currentState = ::ProjectZ::InGame::Screens::IntroScreen_States::StrandPanning);
            (this->_linkPosition = ::Microsoft::Xna::Framework::Vector2(-1000.0f, -1000.0f));
            (this->_marinPosition = ::Microsoft::Xna::Framework::Vector2(-1000.0f, -1000.0f));
            (this->_oceanShorePlay = false);
            (this->_oceanShoreLimit = 0.0f);
            (this->_oceanShoreCounter = 3600.0f);
        }
    }
    if ((!::ProjectZ::Game1::get_FinishedLoading()))
    {
        this->_loadingAnimator->Update();
    }
    if (::ProjectZ::Game1::get_FinishedLoading())
    {
        (this->_loadingTransparency = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_loadingTransparency, 0.0f, (0.125f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    this->UpdateOcean();
    this->UpdateBeach();
    (this->_scale = ::Microsoft::Xna::Framework::MathHelper::Clamp(::System::Math::Min((::ProjectZ::Game1::WindowWidth / this->_screenWidth), (::ProjectZ::Game1::WindowHeight / this->_screenHeight)), 1, 10));
}

auto ::ProjectZ::InGame::Screens::IntroScreen::UpdateOcean() -> void {
    if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::OceanCamera))
    {
        ::Microsoft::Xna::Framework::Vector2 goalPosition = ::Microsoft::Xna::Framework::Vector2(0.0f, 55.0f);
        ::Microsoft::Xna::Framework::Vector2 direction = (goalPosition - this->_cameraCenter);
        if (((direction).Length() < (::ProjectZ::Game1::TimeMultiplier * 0.25f)))
        {
            (this->_currentState = ::ProjectZ::InGame::Screens::IntroScreen_States::OceanPicture);
            this->_linkBoatAnimator->Stop();
            this->_linkBoatAnimator->Play_s(__S(196));
        }
        else
        {
            (direction).Normalize();
            (this->_cameraCenter += ((direction * ::ProjectZ::Game1::TimeMultiplier) * 0.25f));
        }
        (this->_thunderIndex = 0);
        {
            int32_t i = 0;
            for (; (i < this->_thunder->get_Length()); (i++))
            {
                this->_thunder->at(i)->Update();
                if (this->_thunder->at(i)->IsPlaying)
                {
                    this->UpdateThunderIndex(this->_thunder->at(i)->get_FrameCounter());
                }
                (this->_thunderCounts->at(i) -= ::ProjectZ::Game1::DeltaTime);
                if ((this->_thunderCounts->at(i) <= 0.0f))
                {
                    int32_t animation = ::ProjectZ::Game1::RandomNumber->Next(0, 4);
                    this->_thunder->at(i)->Play_s(::System::String::Concat(__S(2529), ::System::ToStr(animation)));
                    (this->_thunderCounts->at(i) = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(2000, 4000)));
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
                    int32_t randomX = ((static_cast<int32_t>((this->_cameraCenter).X) - 150) + ::ProjectZ::Game1::RandomNumber->Next(0, 300));
                    if ((animation < 2))
                    {
                        (this->_thunderPositions->at(i) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(randomX), 28.0f));
                    }
                    else
                    {
                        (this->_thunderPositions->at(i) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(randomX), 14.0f));
                    }
                }
            }
        }
        (this->_oceanPosition0 = ::Microsoft::Xna::Framework::Vector2(this->ParallaxOffset((this->_cameraCenter).X, 0.1f, false), static_cast<float>((60 + static_cast<int32_t>(::System::Math::Round((::System::Math::Sin((::ProjectZ::Game1::TotalTime / 500.0)) * 1.0)))))));
        (this->_oceanPosition1 = ::Microsoft::Xna::Framework::Vector2(this->ParallaxOffset((this->_cameraCenter).X, 0.05f, false), static_cast<float>((60 + static_cast<int32_t>(::System::Math::Round((::System::Math::Sin(((::ProjectZ::Game1::TotalTime / 500.0) + 0.1)) * 2.0)))))));
        (this->_oceanPosition2 = ::Microsoft::Xna::Framework::Vector2(this->ParallaxOffset((this->_cameraCenter).X, -0.05f, false), static_cast<float>((60 + static_cast<int32_t>(::System::Math::Round((::System::Math::Sin(((::ProjectZ::Game1::TotalTime / 500.0) + 0.2)) * 3.0)))))));
        (this->_oceanPosition3 = ::Microsoft::Xna::Framework::Vector2(this->ParallaxOffset((this->_cameraCenter).X, -0.25f, false), static_cast<float>((60 + static_cast<int32_t>(::System::Math::Round((::System::Math::Sin(((::ProjectZ::Game1::TotalTime / 500.0) + 0.2)) * 3.0)))))));
        (this->_oceanBoatPosition = ::Microsoft::Xna::Framework::Vector2((-16.0f + ((this->_cameraCenter).X * 0.05f)), static_cast<float>((47 + static_cast<int32_t>(::System::Math::Round((::System::Math::Sin((::ProjectZ::Game1::TotalTime / 500.0)) * 2.5)))))));
    }
    else
    {
        if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::OceanPicture))
        {
            (this->_cameraCenter = ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
            this->_linkBoatAnimator->Update();
            if (((this->_oceanFrameIndex != this->_linkBoatAnimator->get_CurrentFrameIndex()) && ((this->_linkBoatAnimator->get_CurrentFrameIndex() == 1) || (this->_linkBoatAnimator->get_CurrentFrameIndex() == 10))))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
            }
            (this->_oceanFrameIndex = this->_linkBoatAnimator->get_CurrentFrameIndex());
            if ((!this->_linkBoatAnimator->IsPlaying))
            {
                (this->_currentState = ::ProjectZ::InGame::Screens::IntroScreen_States::OceanThunder);
                (this->_thunderTransition = 0.0f);
                (this->_thunderCount = 250.0f);
                this->_thunder->at(0)->Play_s(__S(561));
            }
        }
        else
        {
            if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::OceanThunder))
            {
                if ((this->_thunderCount < 0.0f))
                {
                    this->_thunder->at(0)->Play_s(__S(3740));
                    double counter = this->_thunder->at(0)->get_FrameCounter();
                    this->UpdateThunderIndex(counter);
                    if ((counter > 500.0))
                    {
                        (this->_thunderTransition = ((static_cast<float>(counter) - 500.0f) / 700.0f));
                        if ((this->_thunderTransition >= 1.0f))
                        {
                            this->InitBeach();
                            return;
                        }
                    }
                }
                else
                {
                    (this->_thunderCount -= ::ProjectZ::Game1::DeltaTime);
                }
                this->_thunder->at(0)->Update();
                (this->_cameraCenter = ::Microsoft::Xna::Framework::Vector2(0.0f, 55.0f));
                (this->_oceanPosition0 = ::Microsoft::Xna::Framework::Vector2(((this->_cameraCenter).X * 0.1f), 60.0f));
                (this->_oceanPosition1 = ::Microsoft::Xna::Framework::Vector2(((this->_cameraCenter).X * 0.05f), 60.0f));
                (this->_oceanPosition2 = ::Microsoft::Xna::Framework::Vector2(((-(this->_cameraCenter).X) * 0.05f), 60.0f));
                (this->_oceanPosition3 = ::Microsoft::Xna::Framework::Vector2(((-(this->_cameraCenter).X) * 0.25f), 60.0f));
                (this->_oceanBoatPosition = ::Microsoft::Xna::Framework::Vector2((-16.0f + ((this->_cameraCenter).X * 0.05f)), 47.0f));
                (this->_thunderPositions->at(0) = ::Microsoft::Xna::Framework::Vector2(-2.0f, -17.0f));
            }
        }
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::UpdateThunderIndex(double time_) -> void {
    int32_t index_ = static_cast<int32_t>((time_ / 33.333333333333336));
    if ((index_ < this->_thunderFrame->get_Length()))
    {
        (this->_thunderIndex = this->_thunderFrame->at(index_));
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::InitBeach() -> void {
    (this->_currentState = ::ProjectZ::InGame::Screens::IntroScreen_States::StrandFading);
    (this->_cameraCenter = ::Microsoft::Xna::Framework::Vector2(-400.0f, 210.0f));
    (this->_linkPosition = ::Microsoft::Xna::Framework::Vector2(-8.0f, 225.0f));
    (this->_marinPosition = ::Microsoft::Xna::Framework::Vector2(-250.0f, 219.0f));
    this->_marinAnimator->Play_s(__S(226));
    (this->_marinAnimator->SpeedMultiplier = 1.0f);
    (this->_logoState = 0.0f);
    (this->_strandFadeCount = (3700.0f + this->StrandFadeTime));
    (this->_marinIndex = 0);
    (this->_marinWalkIndex = 0);
    (this->_marinTimeIndex = 0);
    this->NextState();
}

auto ::ProjectZ::InGame::Screens::IntroScreen::UpdateBeach() -> void {
    if ((((((this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandFading) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandCamera)) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandMarin)) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandPanning)) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandLogo)))
    {
        return;
    }
    if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::StrandFading))
    {
        if ((!this->_oceanShorePlay))
        {
            (this->_oceanShorePlay = true);
        }
        (this->_strandFadeCount -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_strandFadeCount < this->StrandFadeTime))
        {
            this->UpdateMarin();
        }
        if ((this->_strandFadeCount <= 0.0f))
        {
            (this->_strandFadeCount = 0.0f);
            (this->_currentState = ::ProjectZ::InGame::Screens::IntroScreen_States::StrandCamera);
        }
    }
    else
    {
        if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::StrandCamera))
        {
            this->UpdateMarin();
            if (((this->_cameraCenter).X >= ((this->_marinPosition).X + 18.0f)))
            {
                (this->_currentState = ::ProjectZ::InGame::Screens::IntroScreen_States::StrandMarin);
            }
        }
        else
        {
            if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::StrandMarin))
            {
                this->UpdateMarin();
                if ((this->_marinIndex == (this->_marinStates->get_Length() - 1)))
                {
                    (this->_cameraState = 0.0f);
                    (this->_cameraStart = this->_cameraCenter);
                    (this->_cameraTarget = ::Microsoft::Xna::Framework::Vector2((this->_cameraCenter).X, (((this->_logoPosition).Y + static_cast<float>((this->_spriteLogo0->ScaledRectangle).Height)) + 5.0f)));
                    (this->_logoCounter = 0.0f);
                    (this->_currentState = ::ProjectZ::InGame::Screens::IntroScreen_States::StrandPanning);
                }
            }
            else
            {
                if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::StrandPanning))
                {
                    (this->_oceanShorePlay = false);
                    if ((!this->MoveCamera(0.0014f)))
                    {
                        (this->_logoCounter += ::ProjectZ::Game1::DeltaTime);
                        if (((this->_logoCounter > 750.0f) && (this->_logoState != 1.0f)))
                        {
                            (this->_logoState = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_logoState, 1.0f, (0.05f * ::ProjectZ::Game1::TimeMultiplier)));
                            if ((this->_logoState == 1.0f))
                            {
                                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(866), true, 1.0f, 0.0f, false, 0.0f);
                                (this->_currentState = ::ProjectZ::InGame::Screens::IntroScreen_States::StrandLogo);
                            }
                        }
                    }
                }
                else
                {
                    if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::StrandLogo))
                    {
                        if ((!this->_lightAnimation->IsPlaying))
                        {
                            this->_lightAnimation->Play_s(__S(96));
                            (this->_lightIndex = ((this->_lightIndex + ::ProjectZ::Game1::RandomNumber->Next(1, this->_lightPositions->get_Length())) % this->_lightPositions->get_Length()));
                            (this->_lightPosition = this->_lightPositions->at(this->_lightIndex));
                        }
                    }
                }
            }
        }
    }
    if (this->_oceanShorePlay)
    {
        (this->_oceanShoreCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_oceanShoreCounter <= 0.0f))
        {
            (this->_oceanShoreCounter += 2650.0f);
            if ((this->_oceanShoreLimit <= 9.0f))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(285), true, 1.0f, 0.0f, false, 0.0f);
                (this->_oceanShoreLimit++);
            }
        }
    }
    if ((((this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandPanning) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandLogo)) && (this->_strandFadeCount < this->StrandFadeTime)))
    {
        this->UpdateCamera(::Microsoft::Xna::Framework::Vector2(((this->_marinPosition).X + 18.0f), 210.0f), ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::StrandMarin) ? 1.0f : 0.54f));
    }
    this->_marinAnimator->Update();
    this->_linkAnimator->Update();
    this->_lightAnimation->Update();
    (this->_cloundLeftPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((-::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(this->_sprCloud))), 47.0f));
    (this->_waveCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_waveCounter > static_cast<float>(this->_waveTimes->at(this->_currentFrame))))
    {
        (this->_waveCounter -= static_cast<float>(this->_waveTimes->at(this->_currentFrame)));
        (this->_currentFrame = ((this->_currentFrame + 1) % 10));
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::UpdateCamera(::Microsoft::Xna::Framework::Vector2 tragetPosition, float maxSpeed) -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (tragetPosition - this->_cameraCenter);
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        float distance = (direction).Length();
        if ((distance <= (0.1f * ::ProjectZ::Game1::TimeMultiplier)))
        {
            (this->_cameraCenter = tragetPosition);
        }
        else
        {
            float speedMult = ::System::Math::Clamp(this->CameraFunction((distance / 12.5f)), 0.0f, maxSpeed);
            (direction).Normalize();
            ::Microsoft::Xna::Framework::Vector2 cameraSpeed = ((direction * speedMult) * ::ProjectZ::Game1::TimeMultiplier);
            (this->_cameraCenter += cameraSpeed);
        }
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::CameraFunction(float x) -> float {
    float y = ::System::MathF::Atan(x);
    if ((x > 2.0f))
    {
        (y += ((x - 2.0f) / 2.0f));
    }
    return (y + 0.1f);
}

auto ::ProjectZ::InGame::Screens::IntroScreen::MoveCamera(float speed) -> bool {
    if ((this->_cameraCenter == this->_cameraTarget))
    {
        return false;
    }
    (this->_cameraState += (speed * ::ProjectZ::Game1::TimeMultiplier));
    (this->_cameraState = ::System::Math::Clamp(this->_cameraState, 0.0f, 1.0f));
    (this->_cameraCenter = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_cameraStart, this->_cameraTarget, (0.5f + (::System::MathF::Sin((-1.5707964f + (this->_cameraState * 3.1415927f))) * 0.5f))));
    return true;
}

auto ::ProjectZ::InGame::Screens::IntroScreen::UpdateMarin() -> void {
    if ((this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Stand))
    {
        this->_marinAnimator->Play_s(__S(226));
        (this->_marinStateCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_marinStateCounter <= 0.0f))
        {
            this->NextState();
        }
    }
    else
    {
        if (((this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Walk) || (this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::WalkSlow)))
        {
            this->_marinAnimator->Play_s(__S(833));
            if (((this->_marinPosition).X < (this->_marinGoal).X))
            {
                ((this->_marinPosition).X += (::ProjectZ::Game1::TimeMultiplier * ((this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Walk) ? 0.45f : 0.2f)));
            }
            else
            {
                (this->_marinPosition = this->_marinGoal);
                this->NextState();
            }
        }
        else
        {
            if ((this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Run))
            {
                (this->_marinAnimator->SpeedMultiplier = 2.0f);
                this->_marinAnimator->Play_s(__S(833));
                if (((this->_marinPosition).X < (this->_marinGoal).X))
                {
                    ((this->_marinPosition).X += (::ProjectZ::Game1::TimeMultiplier * 1.0f));
                }
                else
                {
                    (this->_marinPosition = this->_marinGoal);
                    (this->_marinAnimator->SpeedMultiplier = 1.0f);
                    this->NextState();
                }
            }
            else
            {
                if ((this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Hold))
                {
                    this->_marinAnimator->Play_s(__S(3741));
                    this->_linkAnimator->Play_s(__S(96));
                    (this->_marinStateCounter -= ::ProjectZ::Game1::DeltaTime);
                    if ((this->_marinStateCounter <= 0.0f))
                    {
                        this->NextState();
                    }
                }
                else
                {
                    if ((this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Push))
                    {
                        this->_marinAnimator->Play_s(__S(3742));
                        this->_linkAnimator->Play_s(__S(2491));
                        (this->_marinStateCounter -= ::ProjectZ::Game1::DeltaTime);
                        if ((this->_marinStateCounter <= 0.0f))
                        {
                            this->NextState();
                        }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::NextState() -> void {
    (this->marinState = this->_marinStates->at(this->_marinIndex));
    (this->_marinIndex++);
    if ((((this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Stand) || (this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Hold)) || (this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Push)))
    {
        (this->_marinStateCounter = static_cast<float>(this->_marinTimes->at(this->_marinTimeIndex)));
        (this->_marinTimeIndex++);
    }
    else
    {
        if ((((this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Walk) || (this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::WalkSlow)) || (this->marinState == ::ProjectZ::InGame::Screens::IntroScreen_MarinState::Run)))
        {
            (this->_marinGoal = this->_marinGoalPositions->at(this->_marinWalkIndex));
            (this->_marinWalkIndex++);
        }
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::UpdatePixelGrid() -> void {
    if (((!::ProjectZ::InGame::Things::GameSettings::PixelSnapping) || (this->_scale < 2)))
    {
        return;
    }
    float tx = (static_cast<float>(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowWidth) * 0.5f))) - (this->Snap((this->_cameraCenter).X) * static_cast<float>(this->_scale)));
    float ty = (static_cast<float>(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowHeight) * 0.5f))) - (this->Snap((this->_cameraCenter).Y) * static_cast<float>(this->_scale)));
    (::ProjectZ::InGame::Screens::IntroScreen::PixelGridScale = static_cast<float>(this->_scale));
    (::ProjectZ::InGame::Screens::IntroScreen::PixelGridOffset = ::Microsoft::Xna::Framework::Vector2((::System::fmod_((-tx), static_cast<float>(this->_scale)) / static_cast<float>(this->_scale)), (::System::fmod_((-ty), static_cast<float>(this->_scale)) / static_cast<float>(this->_scale))));
    (::ProjectZ::InGame::Screens::IntroScreen::PixelGridRequested = true);
}

auto ::ProjectZ::InGame::Screens::IntroScreen::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->UpdatePixelGrid();
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::OceanPicture) ? ::Microsoft::Xna::Framework::Color::get_Black() : this->_islandOcean));
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(this->get_TransformMatrix())));
    this->DrawOcean(spriteBatch);
    this->DrawBeach(spriteBatch);
    spriteBatch->End();
    if ((this->_loadingTransparency > 0.0f))
    {
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
        this->_loadingAnimator->DrawBasic(spriteBatch, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((::ProjectZ::Game1::WindowWidth - (2 * this->_scale))), static_cast<float>((::ProjectZ::Game1::WindowHeight - (2 * this->_scale)))), (::Microsoft::Xna::Framework::Color::get_White() * this->_loadingTransparency), static_cast<float>(this->_scale));
        spriteBatch->End();
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::DrawRain(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Graphics::Texture2D* texture, ::Microsoft::Xna::Framework::Rectangle destBounds, ::Microsoft::Xna::Framework::Vector2 offset) -> void {
    int32_t texW = ::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(texture);
    int32_t texH = ::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(texture);
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, texW, texH);
    float offX = ::System::fmod_((::System::fmod_((offset).X, static_cast<float>(texW)) + static_cast<float>(texW)), static_cast<float>(texW));
    float offY = ::System::fmod_((::System::fmod_((offset).Y, static_cast<float>(texH)) + static_cast<float>(texH)), static_cast<float>(texH));
    {
        float y = (static_cast<float>((destBounds).get_Top()) - offY);
        for (; (y < static_cast<float>((destBounds).get_Bottom())); (y += static_cast<float>(texH)))
        {
            {
                float x = (static_cast<float>((destBounds).get_Left()) - offX);
                for (; (x < static_cast<float>((destBounds).get_Right())); (x += static_cast<float>(texW)))
                {
                    spriteBatch->Draw(texture, ::Microsoft::Xna::Framework::Vector2(x, y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::DrawOcean(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((((this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::OceanCamera) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::OceanPicture)) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::OceanThunder)))
    {
        return;
    }
    float camX = this->Snap((this->_cameraCenter).X);
    float camY = this->Snap((this->_cameraCenter).Y);
    int32_t screenLeft = (static_cast<int32_t>(::System::Math::Floor(static_cast<double>(camX))) - static_cast<int32_t>(::System::Math::Ceiling(((static_cast<double>(::ProjectZ::Game1::WindowWidth) / static_cast<double>(this->_scale)) / 2.0))));
    int32_t screenRight = (static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>(camX))) + static_cast<int32_t>(::System::Math::Ceiling(((static_cast<double>(::ProjectZ::Game1::WindowWidth) / static_cast<double>(this->_scale)) / 2.0))));
    int32_t screenTop = (static_cast<int32_t>(::System::Math::Floor(static_cast<double>(camY))) - static_cast<int32_t>(::System::Math::Ceiling(((static_cast<double>(::ProjectZ::Game1::WindowHeight) / static_cast<double>(this->_scale)) / 2.0))));
    int32_t screenBottom = (static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>(camY))) + static_cast<int32_t>(::System::Math::Ceiling(((static_cast<double>(::ProjectZ::Game1::WindowHeight) / static_cast<double>(this->_scale)) / 2.0))));
    int32_t width = ((screenRight - screenLeft) + 2);
    int32_t height = ((screenBottom - screenTop) + 2);
    float cloudOffset = this->ParallaxOffset((this->_cameraCenter).X, 0.05f, false);
    if (((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::OceanCamera) || (this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::OceanThunder)))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(screenLeft, screenTop, width, (-screenTop)), this->_raftSkyColor);
        int32_t cloudDestRectX = screenLeft;
        int32_t cloudDestRectY = 0;
        int32_t cloudDestRectW = width;
        int32_t cloudDestRectH = (this->_oceanCloudRectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle cloudDestRectangle = ::Microsoft::Xna::Framework::Rectangle(cloudDestRectX, cloudDestRectY, cloudDestRectW, cloudDestRectH);
        int32_t cloudSourceRectX = (((this->_oceanCloudRectangle).X + screenLeft) - static_cast<int32_t>(cloudOffset));
        int32_t cloudSourceRectY = ((this->_oceanCloudRectangle).Y + (this->_thunderIndex * ((this->_oceanCloudRectangle).Height + 16)));
        int32_t cloudSourceRectW = width;
        int32_t cloudSourceRectH = (this->_oceanCloudRectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle cloudSourceRectangle = ::Microsoft::Xna::Framework::Rectangle(cloudSourceRectX, cloudSourceRectY, cloudSourceRectW, cloudSourceRectH);
        spriteBatch->Draw(this->_sprOcean, cloudDestRectangle, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(cloudSourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2((1.0f - ::System::fmod_(cloudOffset, 1.0f)), 0.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        int32_t darkSkyRectX = screenLeft;
        int32_t darkSkyRectY = (this->_oceanCloudRectangle).Height;
        int32_t darkSkyRectW = width;
        int32_t darkSkyRectH = 64;
        ::Microsoft::Xna::Framework::Rectangle darkSkyRectangle = ::Microsoft::Xna::Framework::Rectangle(darkSkyRectX, darkSkyRectY, darkSkyRectW, darkSkyRectH);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, darkSkyRectangle, this->_raftOceanColor->at(this->_thunderIndex));
        int32_t oceanAnimationOffset = (this->_thunderIndex * 70);
        int32_t ocean0DestRectX = screenLeft;
        int32_t ocean0DestRectY = static_cast<int32_t>((this->_oceanPosition0).Y);
        int32_t ocean0DestRectW = width;
        int32_t ocean0DestRectH = (this->_ocean0Rectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle ocean0DestRectangle = ::Microsoft::Xna::Framework::Rectangle(ocean0DestRectX, ocean0DestRectY, ocean0DestRectW, ocean0DestRectH);
        int32_t ocean0SourceRectX = (((this->_ocean0Rectangle).X + screenLeft) - static_cast<int32_t>((this->_oceanPosition0).X));
        int32_t ocean0SourceRectY = ((this->_ocean0Rectangle).Y + oceanAnimationOffset);
        int32_t ocean0SourceRectW = width;
        int32_t ocean0SourceRectH = (this->_ocean0Rectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle ocean0SourceRectangle = ::Microsoft::Xna::Framework::Rectangle(ocean0SourceRectX, ocean0SourceRectY, ocean0SourceRectW, ocean0SourceRectH);
        spriteBatch->Draw(this->_sprOcean, ocean0DestRectangle, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(ocean0SourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2((1.0f - ::System::fmod_((this->_oceanPosition0).X, 1.0f)), 0.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        int32_t ocean1DestRectX = screenLeft;
        int32_t ocean1DestRectY = static_cast<int32_t>((this->_oceanPosition1).Y);
        int32_t ocean1DestRectW = width;
        int32_t ocean1DestRectH = (this->_ocean1Rectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle ocean1DestRectangle = ::Microsoft::Xna::Framework::Rectangle(ocean1DestRectX, ocean1DestRectY, ocean1DestRectW, ocean1DestRectH);
        int32_t ocean1SourceRectX = (((this->_ocean1Rectangle).X + screenLeft) - static_cast<int32_t>((this->_oceanPosition1).X));
        int32_t ocean1SourceRectY = ((this->_ocean1Rectangle).Y + oceanAnimationOffset);
        int32_t ocean1SourceRectW = width;
        int32_t ocean1SourceRectH = (this->_ocean1Rectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle ocean1SourceRectangle = ::Microsoft::Xna::Framework::Rectangle(ocean1SourceRectX, ocean1SourceRectY, ocean1SourceRectW, ocean1SourceRectH);
        spriteBatch->Draw(this->_sprOcean, ocean1DestRectangle, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(ocean1SourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2((1.0f - ::System::fmod_((this->_oceanPosition1).X, 1.0f)), 0.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteOceanBoat, this->_oceanBoatPosition, ::Microsoft::Xna::Framework::Color::get_White());
        int32_t ocean2DestRectX = screenLeft;
        int32_t ocean2DestRectY = static_cast<int32_t>((this->_oceanPosition2).Y);
        int32_t ocean2DestRectW = width;
        int32_t ocean2DestRectH = (this->_ocean2Rectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle ocean2DestRectangle = ::Microsoft::Xna::Framework::Rectangle(ocean2DestRectX, ocean2DestRectY, ocean2DestRectW, ocean2DestRectH);
        int32_t ocean2SourceRectX = (((this->_ocean2Rectangle).X + screenLeft) - static_cast<int32_t>((this->_oceanPosition2).X));
        int32_t ocean2SourceRectY = ((this->_ocean2Rectangle).Y + oceanAnimationOffset);
        int32_t ocean2SourceRectW = width;
        int32_t ocean2SourceRectH = (this->_ocean2Rectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle ocean2SourceRectangle = ::Microsoft::Xna::Framework::Rectangle(ocean2SourceRectX, ocean2SourceRectY, ocean2SourceRectW, ocean2SourceRectH);
        spriteBatch->Draw(this->_sprOcean, ocean2DestRectangle, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(ocean2SourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2((1.0f - ::System::fmod_((this->_oceanPosition2).X, 1.0f)), 0.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        int32_t ocean3DestRectX = screenLeft;
        int32_t ocean3DestRectY = (static_cast<int32_t>((this->_oceanPosition3).Y) + 16);
        int32_t ocean3DestRectW = width;
        int32_t ocean3DestRectH = (this->_oceanRectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle ocean3DestRectangle = ::Microsoft::Xna::Framework::Rectangle(ocean3DestRectX, ocean3DestRectY, ocean3DestRectW, ocean3DestRectH);
        int32_t ocean3SourceRectX = (((this->_oceanRectangle).X + screenLeft) - static_cast<int32_t>((this->_oceanPosition3).X));
        int32_t ocean3SourceRectY = ((this->_oceanRectangle).Y + (this->_thunderIndex * ((this->_oceanRectangle).Height + 16)));
        int32_t ocean3SourceRectW = width;
        int32_t ocean3SourceRectH = (this->_oceanRectangle).Height;
        ::Microsoft::Xna::Framework::Rectangle ocean3SourceRectangle = ::Microsoft::Xna::Framework::Rectangle(ocean3SourceRectX, ocean3SourceRectY, ocean3SourceRectW, ocean3SourceRectH);
        spriteBatch->Draw(this->_sprOcean, ocean3DestRectangle, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(ocean3SourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2((1.0f - ::System::fmod_((this->_oceanPosition3).X, 1.0f)), 0.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(screenLeft, (static_cast<int32_t>((this->_oceanPosition3).Y) + 48), width, (screenBottom - (static_cast<int32_t>((this->_oceanPosition3).Y) + 48))), this->_raftLowerColor);
    }
    if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::OceanPicture))
    {
        this->_linkBoatAnimator->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Color::get_White());
    }
    ::Microsoft::Xna::Framework::Rectangle destBounds = ::Microsoft::Xna::Framework::Rectangle(screenLeft, screenTop, width, height);
    ::Microsoft::Xna::Framework::Vector2 rainOffset = ::Microsoft::Xna::Framework::Vector2(this->SnapFree_f(static_cast<float>(((::ProjectZ::Game1::TotalTime / 2.5) + (::System::Math::Sin((::ProjectZ::Game1::TotalTime / 500.0)) * 5.0)))), this->SnapFree_f((static_cast<float>(::ProjectZ::Game1::TotalTime) / 2.3f)));
    ::ProjectZ::InGame::Screens::IntroScreen::DrawRain(spriteBatch, this->_sprRain, destBounds, (-rainOffset));
    if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::OceanCamera))
    {
        {
            int32_t i = 0;
            for (; (i < this->_thunder->get_Length()); (i++))
            {
                this->_thunder->at(i)->DrawBasic(spriteBatch, (this->_thunderPositions->at(i) + ::Microsoft::Xna::Framework::Vector2(cloudOffset, 0.0f)), ::Microsoft::Xna::Framework::Color::get_White(), 1.0f);
            }
        }
    }
    else
    {
        if ((this->_currentState == ::ProjectZ::InGame::Screens::IntroScreen_States::OceanThunder))
        {
            this->_thunder->at(0)->DrawBasic(spriteBatch, (this->_thunderPositions->at(0) + ::Microsoft::Xna::Framework::Vector2(cloudOffset, 0.0f)), ::Microsoft::Xna::Framework::Color::get_White(), 1.0f);
            if ((this->_thunderTransition > 0.0f))
            {
                float white = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_thunderTransition * 1.5f), 0.0f, 1.0f);
                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(screenLeft, screenTop, width, height), (::Microsoft::Xna::Framework::Color::get_White() * white));
                float boatWhite = ::Microsoft::Xna::Framework::MathHelper::Clamp((1.5f - (this->_thunderTransition * 1.5f)), 0.0f, 1.0f);
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteOceanBoat, this->_oceanBoatPosition, (::Microsoft::Xna::Framework::Color::get_White() * boatWhite));
            }
        }
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::DrawBeach(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((((((this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandFading) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandCamera)) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandMarin)) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandPanning)) && (this->_currentState != ::ProjectZ::InGame::Screens::IntroScreen_States::StrandLogo)))
    {
        return;
    }
    int32_t screenLeft = (static_cast<int32_t>(::System::Math::Floor(static_cast<double>((this->_cameraCenter).X))) - static_cast<int32_t>(::System::Math::Ceiling(((static_cast<double>(::ProjectZ::Game1::WindowWidth) / static_cast<double>(this->_scale)) / 2.0))));
    int32_t screenRight = (static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((this->_cameraCenter).X))) + static_cast<int32_t>(::System::Math::Ceiling(((static_cast<double>(::ProjectZ::Game1::WindowWidth) / static_cast<double>(this->_scale)) / 2.0))));
    int32_t screenTop = (static_cast<int32_t>(::System::Math::Floor(static_cast<double>((this->_cameraCenter).Y))) - static_cast<int32_t>(::System::Math::Ceiling(((static_cast<double>(::ProjectZ::Game1::WindowHeight) / static_cast<double>(this->_scale)) / 2.0))));
    int32_t screenBottom = (static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((this->_cameraCenter).Y))) + static_cast<int32_t>(::System::Math::Ceiling(((static_cast<double>(::ProjectZ::Game1::WindowHeight) / static_cast<double>(this->_scale)) / 2.0))));
    int32_t width = ((screenRight - screenLeft) + 2);
    int32_t height = ((screenBottom - screenTop) + 1);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(screenLeft, screenTop, width, ((-screenTop) + 47)), this->_titleScreenSky);
    ::Microsoft::Xna::Framework::Vector2 mountainOffset = ::Microsoft::Xna::Framework::Vector2(this->ParallaxOffset((this->_cameraCenter).X, 0.5f, true), 0.0f);
    int32_t cloudWidth = ::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(this->_sprCloud);
    int32_t cloudHeight = ::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(this->_sprCloud);
    int32_t cloudY = static_cast<int32_t>((this->_cloundLeftPosition).Y);
    float cloudOriginX = ::System::fmod_((-(mountainOffset).X), 1.0f);
    // 3DS port (hand edit): cloud.png is 80x32 (non-pow2 width), so hardware GPU_REPEAT falls back to clamp-to-edge
    // on 3DS and reads transparent padding past x=80. Tile the strip manually in <= cloudWidth chunks.
    auto drawCloudStrip = [&](int32_t dstX, int32_t srcX, int32_t spanW) {
        while (spanW > 0 && cloudWidth > 0) {
            int32_t sx = ((srcX % cloudWidth) + cloudWidth) % cloudWidth;
            int32_t chunk = std::min(spanW, cloudWidth - sx);
            spriteBatch->Draw(this->_sprCloud, ::Microsoft::Xna::Framework::Rectangle(dstX, cloudY, chunk, cloudHeight), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(sx, 0, chunk, cloudHeight))), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2(cloudOriginX, 0.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            dstX += chunk; srcX += chunk; spanW -= chunk;
        }
    };
    int32_t cloudLeft = ((-(this->_spriteBackground->ScaledRectangle).Width) / 2);
    if ((screenLeft < (cloudLeft + static_cast<int32_t>((mountainOffset).X))))
    {
        drawCloudStrip(screenLeft, (screenLeft - static_cast<int32_t>((mountainOffset).X)), ((cloudLeft + static_cast<int32_t>((mountainOffset).X)) - screenLeft));
    }
    int32_t cloudRight = ((this->_spriteBackground->ScaledRectangle).Width / 2);
    if (((cloudRight + static_cast<int32_t>((mountainOffset).X)) < screenRight))
    {
        drawCloudStrip((cloudRight + static_cast<int32_t>((mountainOffset).X)), 0, (screenRight - (cloudRight + static_cast<int32_t>((mountainOffset).X))));
    }
    spriteBatch->Draw(::ProjectZ::InGame::Screens::IntroScreen::get__sprIntro(), (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((-(this->_spriteBackground->ScaledRectangle).Width) / 2)), 0.0f) + mountainOffset), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteBackground->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->Draw(::ProjectZ::InGame::Screens::IntroScreen::get__sprIntro(), (this->_mountainLeftPosition + mountainOffset), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteMountain->SourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), 1.0f, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Screens::IntroScreen::get__sprIntro(), (this->_mountainRightPosition + mountainOffset), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteMountain->SourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    ::Microsoft::Xna::Framework::Vector2 treeOffset = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(this->ParallaxRatio((this->_cameraCenter).X, 3, 4), 0.0f) : ::Microsoft::Xna::Framework::Vector2(this->ParallaxOffset((this->_cameraCenter).X, 0.075f, false), 0.0f));
    spriteBatch->Draw(this->_sprWaves, ::Microsoft::Xna::Framework::Rectangle(screenLeft, static_cast<int32_t>((this->_treePosition).Y), width, (this->_treesRectangle).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((((this->_treesRectangle).X + screenLeft) - static_cast<int32_t>((treeOffset).X)), (this->_treesRectangle).Y, width, (this->_treesRectangle).Height))), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2((1.0f - ::System::fmod_((treeOffset).X, 1.0f)), 0.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    ::Microsoft::Xna::Framework::Vector2 strandOffset = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2::get_Zero() : ::Microsoft::Xna::Framework::Vector2(this->ParallaxOffset((this->_cameraCenter).X, -0.025f, false), 0.0f));
    spriteBatch->Draw(this->_sprWaves, ::Microsoft::Xna::Framework::Rectangle(screenLeft, (static_cast<int32_t>((this->_treePosition).Y) + (this->_treesRectangle).Height), width, (this->_sandRectangle).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((((this->_sandRectangle).X + screenLeft) - static_cast<int32_t>((strandOffset).X)), (this->_sandRectangle).Y, width, (this->_sandRectangle).Height))), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2((1.0f - ::System::fmod_((strandOffset).X, 1.0f)), 0.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->Draw(this->_sprWaves, ::Microsoft::Xna::Framework::Rectangle(screenLeft, static_cast<int32_t>((this->_wavePosition).Y), width, (this->_waveRectangle).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((((this->_waveRectangle).X + screenLeft) - static_cast<int32_t>((strandOffset).X)), ((this->_waveRectangle).Y + (this->_currentFrame * 32)), width, (this->_waveRectangle).Height))), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2((1.0f - ::System::fmod_((strandOffset).X, 1.0f)), 0.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    if ((this->_logoState != 1.0f))
    {
        this->_linkAnimator->DrawBasic(spriteBatch, this->SnapFree_Vector2(this->_linkPosition), ::Microsoft::Xna::Framework::Color::get_White(), 1.0f);
        this->_marinAnimator->DrawBasic(spriteBatch, this->SnapFree_Vector2(this->_marinPosition), ::Microsoft::Xna::Framework::Color::get_White(), 1.0f);
    }
    {
        int32_t logoHeight = static_cast<int32_t>((static_cast<float>((this->_spriteLogo0->SourceRectangle).Height) * ((::System::MathF::Sin(((this->_logoState * 3.1415927f) - 1.5707964f)) * 0.5f) + 0.5f)));
        (logoHeight += (logoHeight % 2));
        ::Microsoft::Xna::Framework::Rectangle logoAPosition = ([&]() -> ::Microsoft::Xna::Framework::Rectangle { auto __t1 = ::Microsoft::Xna::Framework::Rectangle{}; (__t1.X = (((-(this->_spriteBackground->SourceRectangle).Width) / 2) + 16)); (__t1.Y = ((3 + ((this->_spriteLogo0->SourceRectangle).Height / 2)) - (logoHeight / 2))); (__t1.Width = (this->_spriteLogo0->SourceRectangle).Width); (__t1.Height = logoHeight); return __t1; }());
        spriteBatch->Draw(this->_spriteLogo0->Texture, logoAPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteLogo0->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
        ::Microsoft::Xna::Framework::Rectangle logoBPosition = ([&]() -> ::Microsoft::Xna::Framework::Rectangle { auto __t2 = ::Microsoft::Xna::Framework::Rectangle{}; (__t2.X = (((-(this->_spriteBackground->SourceRectangle).Width) / 2) + 16)); (__t2.Y = ((3 + ((this->_spriteLogo1->SourceRectangle).Height / 2)) - (logoHeight / 2))); (__t2.Width = (this->_spriteLogo1->SourceRectangle).Width); (__t2.Height = logoHeight); return __t2; }());
        spriteBatch->Draw(this->_spriteLogo1->Texture, logoBPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteLogo1->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
        if ((this->_logoState == 1.0f))
        {
            ::Microsoft::Xna::Framework::Rectangle bigNPosition = ([&]() -> ::Microsoft::Xna::Framework::Rectangle { auto __t3 = ::Microsoft::Xna::Framework::Rectangle{}; (__t3.X = (((-(this->_spriteBackground->SourceRectangle).Width) / 2) + 25)); (__t3.Y = (((this->_spriteBackground->SourceRectangle).Height / 2) + 4)); (__t3.Width = (this->_spriteBigN->SourceRectangle).Width); (__t3.Height = (this->_spriteBigN->SourceRectangle).Height); return __t3; }());
            spriteBatch->Draw(this->_spriteBigN->Texture, bigNPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteBigN->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
            (this->_dxFadeInDelay += ::ProjectZ::Game1::DeltaTime);
            if ((this->_dxFadeInDelay > 1000.0f))
            {
                int32_t offsetX = -8;
                int32_t offsetY = 9;
                if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
                {
                    (offsetX = -6);
                    (offsetY = -12);
                }
                (this->_dxFadeInAlpha += ::Microsoft::Xna::Framework::MathHelper::Clamp((::ProjectZ::Game1::DeltaTime / 1200.0f), 0.0f, 1.0f));
                ::Microsoft::Xna::Framework::Rectangle dxPosition = ([&]() -> ::Microsoft::Xna::Framework::Rectangle { auto __t4 = ::Microsoft::Xna::Framework::Rectangle{}; (__t4.X = (((this->_spriteBackground->SourceRectangle).Width / 4) + offsetX)); (__t4.Y = (((this->_spriteBackground->SourceRectangle).Height / 4) + offsetY)); (__t4.Width = (this->_spriteDX->SourceRectangle).Width); (__t4.Height = (this->_spriteDX->SourceRectangle).Height); return __t4; }());
                spriteBatch->Draw(this->_spriteDX->Texture, dxPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteDX->ScaledRectangle)), (::Microsoft::Xna::Framework::Color::get_White() * this->_dxFadeInAlpha));
            }
        }
    }
    ::Microsoft::Xna::Framework::Vector2 lightPosition = (this->_logoPosition + this->_lightPosition);
    if (this->_lightAnimation->IsPlaying)
    {
        this->_lightAnimation->DrawBasic(spriteBatch, lightPosition, ::Microsoft::Xna::Framework::Color::get_White(), 1.0f);
    }
    if ((this->_strandFadeCount > 0.0f))
    {
        float white = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_strandFadeCount / this->StrandFadeTime), 0.0f, 1.0f);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(screenLeft, screenTop, width, height), (::Microsoft::Xna::Framework::Color::get_White() * white));
    }
}

auto ::ProjectZ::InGame::Screens::IntroScreen::get__sprIntro() -> ::Microsoft::Xna::Framework::Graphics::Texture2D* {
    // The parallax source rectangles are defined by the base atlas. The localized
    // title uses its own atlas entries and must not replace the background texture.
    return ::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_eng;
}

auto ::ProjectZ::InGame::Screens::IntroScreen::get_TransformMatrix() -> ::Microsoft::Xna::Framework::Matrix {
    return (((::Microsoft::Xna::Framework::Matrix::CreateTranslation(::Microsoft::Xna::Framework::Vector3((-this->Snap((this->_cameraCenter).X)), (-this->Snap((this->_cameraCenter).Y)), 0.0f)) * ::Microsoft::Xna::Framework::Matrix::CreateScale(static_cast<float>(this->_scale))) * ::Microsoft::Xna::Framework::Matrix::CreateTranslation(::Microsoft::Xna::Framework::Vector3(static_cast<float>(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowWidth) * 0.5f))), static_cast<float>(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowHeight) * 0.5f))), 0.0f))) * ::ProjectZ::Game1::get_GetMatrix());
}

