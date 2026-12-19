#pragma once

#include "duckdb.hpp"

namespace duckdb {

class ErplTunnelExtension {
public:
	static void Load(ExtensionLoader &loader);
	static std::string Name();
	static std::string Version();
};

} // namespace duckdb
