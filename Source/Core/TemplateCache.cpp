#include "TemplateCache.h"
#include "../../Include/RmlUi/Core/Core.h"
#include "../../Include/RmlUi/Core/FileInterface.h"
#include "../../Include/RmlUi/Core/Log.h"
#include "StreamFile.h"
#include "Template.h"

namespace Rml {

static TemplateCache* instance = nullptr;

TemplateCache::TemplateCache()
{
	RMLUI_ASSERT(instance == nullptr);
	instance = this;
}

TemplateCache::~TemplateCache()
{
	instance = nullptr;
}

bool TemplateCache::Initialise()
{
	new TemplateCache();

	return true;
}

void TemplateCache::Shutdown()
{
	delete instance;
}

Template* TemplateCache::LoadTemplate(const String& name)
{
	// Check if the template is already loaded in the files' domain
	const int domain = GetFileInterface()->GetDomain();
	{
		const Domain& cached = instance->domains[domain];
		auto itr = cached.templates.find(name);
		if (itr != cached.templates.end())
			return itr->second.get();
	}

	// Nope, we better load it
	UniquePtr<Template> new_template;
	auto stream = MakeUnique<StreamFile>();
	if (stream->Open(name))
	{
		new_template = MakeUnique<Template>();
		if (!new_template->Load(stream.get()))
		{
			Log::Message(Log::LT_ERROR, "Failed to load template %s.", name.c_str());
			new_template.reset();
		}
		else if (new_template->GetName().empty())
		{
			Log::Message(Log::LT_ERROR, "Failed to load template %s, template is missing its name.", name.c_str());
			new_template.reset();
		}
		else
		{
			Domain& cache = instance->domains[domain];
			cache.template_ids[new_template->GetName()] = new_template.get();
			return (cache.templates[name] = std::move(new_template)).get();
		}
	}
	else
	{
		Log::Message(Log::LT_ERROR, "Failed to open template file %s.", name.c_str());
	}

	return nullptr;
}

Template* TemplateCache::GetTemplate(const String& name)
{
	// Check if the template is already loaded in the files' domain
	const auto domain = instance->domains.find(GetFileInterface()->GetDomain());
	if (domain == instance->domains.end())
		return nullptr;
	auto itr = domain->second.template_ids.find(name);
	if (itr != domain->second.template_ids.end())
		return itr->second;

	return nullptr;
}

void TemplateCache::Clear()
{
	instance->domains.clear();
}

void TemplateCache::Clear(int domain)
{
	instance->domains.erase(domain);
}

} // namespace Rml
