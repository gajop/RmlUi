#pragma once

#include "../../Include/RmlUi/Core/Types.h"

namespace Rml {

class Template;

/**
    Manages requests for loading templates, caching as it goes.
 */

class TemplateCache {
public:
	/// Initialisation and Shutdown
	static bool Initialise();
	static void Shutdown();

	/// Load the named template from the given path, if its already loaded get the cached copy
	static Template* LoadTemplate(const String& path);
	/// Get the template by id
	static Template* GetTemplate(const String& id);

	/// Clear the template cache.
	static void Clear();
	/// Clear the template cache of one domain (FileInterface::GetDomain).
	static void Clear(int domain);

private:
	TemplateCache();
	~TemplateCache();

	struct Domain {
		UnorderedMap<String, UniquePtr<Template>> templates; // by path
		UnorderedMap<String, Template*> template_ids;        // by name
	};
	// The templates read in each file domain, by path and by name. A document finds the ones of the
	// domain it is read or changed in.
	UnorderedMap<int, Domain> domains;
};

} // namespace Rml
