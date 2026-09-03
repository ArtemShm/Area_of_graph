#include "object_data.h"

namespace graph_game {

const ObjectDefinitions kAllObjects = {
            {"Wall_Top",
             {{{20, 14}, {"9", "Wall"}},
              {{21, 14}, {"9", "Wall"}},
              {{22, 14}, {"9", "Wall"}},
              {{23, 14}, {"9", "Wall"}},
              {{24, 14}, {"9", "Wall"}},
              {{25, 14}, {"9", "Wall"}},
              {{26, 14}, {"9", "Wall"}},
              {{27, 14}, {"9", "Wall"}},
              {{28, 14}, {"9", "Wall"}},
              {{29, 14}, {"9", "Wall"}},
              {{30, 14}, {"9", "Wall"}},
              {{31, 14}, {"9", "Wall"}},
              {{32, 14}, {"9", "Wall"}},
              {{33, 14}, {"9", "Wall"}}}},

            {"Wall_Left",
             {{{20, 14}, {"9", "Wall"}},
              {{20, 15}, {"9", "Wall"}},
              {{20, 16}, {"9", "Wall"}},
              {{20, 17}, {"9", "Wall"}},
              {{20, 18}, {"9", "Wall"}},
              {{20, 19}, {"9", "Wall"}},
              {{20, 20}, {"9", "Wall"}},
              {{20, 21}, {"9", "Wall"}},
              {{20, 22}, {"9", "Wall"}},
              {{20, 23}, {"9", "Wall"}},
              {{20, 24}, {"9", "Wall"}},
              {{20, 25}, {"9", "Wall"}},
              {{20, 26}, {"9", "Wall"}},
              {{20, 27}, {"9", "Wall"}}}},

            {"Wall_Right",
             {{{33, 14}, {"9", "Wall"}},
              {{33, 15}, {"9", "Wall"}},
              {{33, 16}, {"9", "Wall"}},
              {{33, 17}, {"9", "Wall"}},
              {{33, 18}, {"9", "Wall"}},
              {{33, 19}, {"9", "Wall"}},
              {{33, 20}, {"9", "Wall"}},
              {{33, 21}, {"9", "Wall"}},
              {{33, 22}, {"9", "Wall"}},
              {{33, 23}, {"9", "Wall"}},
              {{33, 24}, {"9", "Wall"}},
              {{33, 25}, {"9", "Wall"}},
              {{33, 26}, {"9", "Wall"}},
              {{33, 27}, {"9", "Wall"}}}},

            {"Wall_Bottom",
             {{{20, 27}, {"9", "Wall"}},
              {{21, 27}, {"9", "Wall"}},
              {{22, 27}, {"9", "Wall"}},
              {{23, 27}, {"9", "Wall"}},
              {{24, 27}, {"9", "Wall"}},
              {{25, 27}, {"9", "Wall"}},
              {{26, 27}, {"9", "Wall"}},
              {{27, 27}, {"9", "Wall"}},
              {{28, 27}, {"9", "Wall"}},
              {{29, 27}, {"9", "Wall"}},
              {{30, 27}, {"9", "Wall"}},
              {{31, 27}, {"9", "Wall"}},
              {{32, 27}, {"9", "Wall"}},
              {{33, 27}, {"9", "Wall"}}}},

            {"Gate_Left_Next",
             {{{20, 20}, {"#", "Gate_Next"}},
              {{20, 21}, {"#", "Gate_Next"}}}},

            {"Gate_Right_Next",
             {{{33, 20}, {"#", "Gate_Next"}},
              {{33, 21}, {"#", "Gate_Next"}}}},

            {"Gate_Top_Next",
             {{{26, 14}, {"#", "Gate_Next"}},
              {{27, 14}, {"#", "Gate_Next"}}}},

            {"Gate_Bottom_Next",
             {{{26, 27}, {"#", "Gate_Next"}},
              {{27, 27}, {"#", "Gate_Next"}}}},

            {"Gate_Top_Right_Next",
             {{{32, 14}, {"#", "Gate_Next"}},
              {{33, 14}, {"#", "Gate_Next"}},
              {{33, 15}, {"#", "Gate_Next"}}}},

            {"Gate_Top_Left_Next",
             {{{20, 14}, {"#", "Gate_Next"}},
              {{21, 14}, {"#", "Gate_Next"}},
              {{20, 15}, {"#", "Gate_Next"}}}},

            {"Gate_Bottom_Right_Next",
             {{{32, 27}, {"#", "Gate_Next"}},
              {{33, 27}, {"#", "Gate_Next"}},
              {{33, 26}, {"#", "Gate_Next"}}}},

            {"Gate_Bottom_Left_Next",
             {{{20, 27}, {"#", "Gate_Next"}},
              {{21, 27}, {"#", "Gate_Next"}},
              {{20, 26}, {"#", "Gate_Next"}}}},

            {"Gate_Left_Prev",
             {{{20, 20}, {"#", "Gate_Prev"}},
              {{20, 21}, {"#", "Gate_Prev"}}}},

            {"Gate_Right_Prev",
             {{{33, 20}, {"#", "Gate_Prev"}},
              {{33, 21}, {"#", "Gate_Prev"}}}},

            {"Gate_Top_Prev",
             {{{26, 14}, {"#", "Gate_Prev"}},
              {{27, 14}, {"#", "Gate_Prev"}}}},

            {"Gate_Bottom_Prev",
             {{{26, 27}, {"#", "Gate_Prev"}},
              {{27, 27}, {"#", "Gate_Prev"}}}},

            {"Gate_Top_Right_Prev",
             {{{32, 14}, {"#", "Gate_Prev"}},
              {{33, 14}, {"#", "Gate_Prev"}},
              {{33, 15}, {"#", "Gate_Prev"}}}},

            {"Gate_Top_Left_Prev",
             {{{20, 14}, {"#", "Gate_Prev"}},
              {{21, 14}, {"#", "Gate_Prev"}},
              {{20, 15}, {"#", "Gate_Prev"}}}},

            {"Gate_Bottom_Right_Prev",
             {{{32, 27}, {"#", "Gate_Prev"}},
              {{33, 27}, {"#", "Gate_Prev"}},
              {{33, 26}, {"#", "Gate_Prev"}}}},

            {"Gate_Bottom_Left_Prev",
             {{{20, 27}, {"#", "Gate_Prev"}},
              {{21, 27}, {"#", "Gate_Prev"}},
              {{20, 26}, {"#", "Gate_Prev"}}}},

            {"formula_Left",
             {{{21, 20}, {"?", "formula"}},
              {{21, 21}, {"?", "formula"}}}},

            {"formula_Right",
             {{{32, 20}, {"?", "formula"}},
              {{32, 21}, {"?", "formula"}}}},

            {"formula_Top",
             {{{26, 15}, {"?", "formula"}},
              {{27, 15}, {"?", "formula"}}}},

            {"formula_Bottom",
             {{{26, 26}, {"?", "formula"}},
              {{27, 26}, {"?", "formula"}}}},

            {"formula_Top_Right",
             {{{32, 15}, {"?", "formula"}}}},

            {"formula_Top_Left",
             {{{21, 15}, {"?", "formula"}}}},

            {"formula_Bottom_Right",
             {{{32, 26}, {"?", "formula"}}}},

            {"formula_Bottom_Left",
             {{{21, 26}, {"?", "formula"}}}},

            {"barrier_Left",
             {{{21, 19}, {"!", "barrier"}},
              {{22, 20}, {"!", "barrier"}},
              {{22, 21}, {"!", "barrier"}},
              {{21, 22}, {"!", "barrier"}}}},

            {"barrier_Right",
             {{{32, 19}, {"!", "barrier"}},
              {{31, 20}, {"!", "barrier"}},
              {{31, 21}, {"!", "barrier"}},
              {{32, 22}, {"!", "barrier"}}}},

            {"barrier_Top",
             {{{25, 15}, {"!", "barrier"}},
              {{26, 16}, {"!", "barrier"}},
              {{27, 16}, {"!", "barrier"}},
              {{28, 15}, {"!", "barrier"}}}},

            {"barrier_Bottom",
             {{{25, 26}, {"!", "barrier"}},
              {{26, 25}, {"!", "barrier"}},
              {{27, 25}, {"!", "barrier"}},
              {{28, 26}, {"!", "barrier"}}}},

            {"barrier_Top_Right",
             {{{31, 15}, {"!", "barrier"}},
              {{32, 16}, {"!", "barrier"}}}},

            {"barrier_Top_Left",
             {{{21, 16}, {"!", "barrier"}},
              {{22, 15}, {"!", "barrier"}}}},

            {"barrier_Bottom_Right",
             {{{31, 26}, {"!", "barrier"}},
              {{32, 25}, {"!", "barrier"}}}},

            {"barrier_Bottom_Left",
             {{{21, 25}, {"!", "barrier"}},
              {{22, 26}, {"!", "barrier"}}}},

            {"finish_point",
             {{{26, 20}, {"F", "finish"}},
              {{27, 21}, {"F", "finish"}},
              {{26, 21}, {"F", "finish"}},
              {{27, 20}, {"F", "finish"}}}} };

}  // namespace graph_game
