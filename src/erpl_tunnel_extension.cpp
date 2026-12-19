#define DUCKDB_EXTENSION_MAIN

#include "erpl_tunnel_extension.hpp"
#include "duckdb.hpp"

#include <stdexcept>

namespace duckdb {

// Kept as one string so the wording is asserted verbatim by scripts/smoke_test.py.
//
// The failure is a plain std::runtime_error on purpose. A duckdb::InvalidInputException would
// reference a DuckDB symbol that, on Windows, is imported as __imp_...; the linker only
// resolves that when another reference has already pulled the defining object out of
// duckdb_static.lib, which this dependency-free stub never does (LNK2019). The host catches
// std::exception and reports what() verbatim, so the user sees the same message.
static constexpr const char *REDIRECT_MESSAGE =
    "The erpl_tunnel extension has been renamed to quack_tunnel. "
    "Run: INSTALL quack_tunnel FROM community; LOAD quack_tunnel; "
    "(or INSTALL quack_tunnel FROM 'http://get.erpl.io';). "
    "All functions, secrets and settings are unchanged. "
    "See https://github.com/DataZooDE/quack-tunnel";

void ErplTunnelExtension::Load(ExtensionLoader &loader) {
	throw std::runtime_error(REDIRECT_MESSAGE);
}

std::string ErplTunnelExtension::Name() {
	return "erpl_tunnel";
}

std::string ErplTunnelExtension::Version() {
#ifdef EXT_VERSION_ERPL_TUNNEL
	return EXT_VERSION_ERPL_TUNNEL;
#else
	return "";
#endif
}

} // namespace duckdb

extern "C" {

DUCKDB_CPP_EXTENSION_ENTRY(erpl_tunnel, loader) {
	duckdb::ErplTunnelExtension::Load(loader);
}

}
