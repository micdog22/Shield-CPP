#pragma once
#include <string>

namespace KeyAdmin {
struct Response { int status=0; std::string body; };
Response Validate(const std::string& baseUrl,
                  const std::string& cliente_hash,
                  const std::string& software_id,
                  const std::string& key);
}
