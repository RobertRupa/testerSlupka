#include "System/AppState.h"

namespace AppState {

    Data &instance()
    {
        static Data data;
        return data;
    }

    void reset()
    {
        Data &state = instance();
        state = Data();
    }
}
