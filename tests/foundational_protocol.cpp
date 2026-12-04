#include "protocol.h"
#include "common.h"
#include <iostream>
#include <stdexcept>
using protocol::Bytes;
void require(bool ok) { if (!ok) throw std::runtime_error("foundational protocol assertion"); }
void reject(const Bytes& b) {
    try { protocol::decode(b); } catch (const std::runtime_error&) { return; }
    throw std::runtime_error("invalid foundational frame accepted");
}
int main() {
    std::vector<Bytes> corpus{
        {MSG_SELECT_BATTLECMD,0,0,1,1,0,0,0,0,4,0,1,1,1},
        {MSG_SELECT_TRIBUTE,0,1,2,2,2,1,0,0,0,0,4,0,1,2,0,0,0,0,4,1,1},
        {MSG_SELECT_CARD,0,2,1,1,1,1,0,0,0,1,4,0,1},
        {MSG_SELECT_POSITION,0,1,0,0,0,5},
        {MSG_SHUFFLE_DECK,1},
    };
    for (auto spec : std::vector<std::pair<uint8_t,size_t>>{
        {MSG_POS_CHANGE,9},{MSG_SPSUMMONING,8},{MSG_FLIPSUMMONING,8},
        {MSG_ATTACK,8},{MSG_BATTLE,26},{MSG_CARD_HINT,9},
        {MSG_SPSUMMONED,0},{MSG_FLIPSUMMONED,0},{MSG_DAMAGE_STEP_START,0},
        {MSG_DAMAGE_STEP_END,0}}) {
        Bytes frame(spec.second+1,0); frame[0]=spec.first; corpus.push_back(frame);
    }
    size_t truncated=0;
    for (const auto& frame : corpus) {
        const auto decoded=protocol::decode(frame);
        require(decoded.size()==1 && decoded[0].end==frame.size());
        for (size_t n=1;n<frame.size();++n) { reject(Bytes(frame.begin(),frame.begin()+n)); ++truncated; }
        auto combined=frame; combined.push_back(MSG_WIN);combined.push_back(0);combined.push_back(1);
        require(protocol::decode(combined).size()==2);
    }
    auto battle=protocol::decode(corpus[0])[0];
    require(battle.value==3 && battle.choices[1][0].parameter==1);
    auto tribute=protocol::decode(corpus[1])[0];
    require(tribute.minimum==2 && tribute.choices[0].size()==2 && tribute.choices[0][1].parameter==1);
    require(protocol::decode(corpus[2])[0].cancelable);
    auto bad=corpus[0]; bad[1]=2; reject(bad);
    bad=corpus[0];bad[11]=2;reject(bad); // direct attack flag
    bad=corpus[0];bad.back()=2;reject(bad);
    bad=corpus[1];bad[2]=2;reject(bad); // tribute cancellation is boolean
    bad=corpus[2];bad[2]=3;reject(bad);
    bad=corpus[2];bad[10]=2;reject(bad); // candidate controller
    reject({0xff});
    std::cout << "foundational protocol: " << corpus.size() << " layouts, " << truncated
              << " truncated prefixes and invalid flags/seats passed\n";
}
