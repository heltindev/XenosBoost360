#ifndef XENOSBOOST360_MENU_PROBE_POLICY_H
#define XENOSBOOST360_MENU_PROBE_POLICY_H
namespace xenosboost360 {
enum { MenuPollMs=500, MenuMaxPolls=600, MenuResultPolls=120 };
class MenuProbeGate {
    unsigned long title;
    unsigned closed;
    bool sawGuide, fired;
public:
    MenuProbeGate():title(0),closed(0),sawGuide(false),fired(false){}
    bool observe(unsigned long current,bool ui,bool guide){
        if(fired)return false;
        if(!current || current!=title){title=current;closed=0;sawGuide=false;return false;}
        if(ui){
            if(guide && closed>=2)sawGuide=true;
            else if(!guide){sawGuide=false;closed=0;}
            return false;
        }
        if(closed<2)++closed;
        if(sawGuide){if(guide)return false;fired=true;return true;}
        return false;
    }
};
inline bool menuConfirmed(unsigned long rc,unsigned long index){return rc==0 && index==0;}
}
#endif
