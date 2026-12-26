#pragma once

#include "../../Include/RmlUi/Core/ComputedValues.h"
#include "../../Include/RmlUi/Core/Element.h"
#include "../../Include/RmlUi/Core/ElementScroll.h"
#include "../../Include/RmlUi/Core/Traits.h"
#include "../../Include/RmlUi/Core/Types.h"
#include "ControlledLifetimeResource.h"
#include "ElementBackgroundBorder.h"
#include "ElementEffects.h"
#include "ElementStyle.h"
#include "EventDispatcher.h"
#include "Pool.h"

namespace Rml {

// How an absolutely positioned element was last formatted, to do so again without its ancestors.
struct PositionedFormat {
	bool valid = false;
	Vector2f containing_block;
	Vector2f static_offset; // The position of its margin corner in the flow, relative to its offset parent.
	// Its left and right, or top and bottom, decided its size, or left it at its place in the flow.
	bool insets_affect_x = false;
	bool insets_affect_y = false;
};

// Meta objects for element collected in a single struct to reduce memory allocations
struct ElementMeta {
	explicit ElementMeta(Element* el) : event_dispatcher(el), style(el), background_border(), effects(el), scroll(el), computed_values(el) {}
	SmallUnorderedMap<EventId, EventListener*> attribute_event_listeners;
	EventDispatcher event_dispatcher;
	ElementStyle style;
	ElementBackgroundBorder background_border;
	ElementEffects effects;
	ElementScroll scroll;
	Style::ComputedValues computed_values;
	PositionedFormat positioned_format;
	bool contains_positioned = false; // Its properties make it the containing block of absolutely positioned elements.
};

struct ElementMetaPool {
	Pool<ElementMeta> pool{50, true};

	static ControlledLifetimeResource<ElementMetaPool> element_meta_pool;
	static void Initialize();
	static void Shutdown();
};

} // namespace Rml
