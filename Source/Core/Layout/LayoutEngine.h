#pragma once

#include "../../../Include/RmlUi/Core/Types.h"

namespace Rml {

/**
    See the CSS glossary for terms used in the layout engine:
    https://www.w3.org/TR/css-display-3/#glossary
 */
class LayoutEngine {
public:
	/// Formats the contents for a root-level element, usually a document, or a replaced element with custom formatting.
	/// @param[in] element The element to lay out.
	/// @param[in] containing_block The size of the containing block.
	static void FormatElement(Element* element, Vector2f containing_block);

	/// Returns true if the element is absolutely positioned and was laid out as such before, so that it can be formatted on its own.
	static bool CanFormatPositionedElement(const Element* element);
	/// Formats an absolutely positioned element and its contents again, with the containing block and place in the flow of its last format.
	/// Gives the same result as formatting the whole document when nothing outside the element has changed.
	static void FormatPositionedElement(Element* element);
};

} // namespace Rml
