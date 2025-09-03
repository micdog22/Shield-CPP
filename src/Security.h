#pragma once
#include <string>

namespace Security {

bool DebuggerDetected();
bool SelfIntegrityOK();
std::string GetSelfPath();

}
