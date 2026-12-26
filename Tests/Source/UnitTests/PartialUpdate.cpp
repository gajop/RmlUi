#include "../Common/TestsInterface.h"
#include "../Common/TestsShell.h"
#include <RmlUi/Core/ComputedValues.h>
#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/Core.h>
#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/ElementDocument.h>
#include <doctest.h>
#include <random>

using namespace Rml;

// Context::Update skips elements that nothing changed on, and lays out only the absolutely positioned elements whose contents changed. These tests
// compare every element after such an update with the same document after an update and layout of everything.

static const String document_partial_rml = R"(
<rml>
<head>
	<link type="text/rcss" href="/assets/rml.rcss"/>
	<style>
		body { width: 800px; height: 600px; font-family: LatoLatin; font-size: 14px; }
		.panel { position: absolute; left: 10%; top: 20px; padding: 5px; border: 1px #fff; }
		#shrink { left: auto; right: 5px; }
		#stretch { left: 5px; right: 40%; top: auto; bottom: 3%; min-height: 20px; display: flex; gap: 4px; }
		#static { left: auto; top: auto; width: 100px; margin-left: 7%; }
		#flow { width: 50%; }
		#pushed { position: absolute; left: 10px; bottom: 20px; width: 100px; height: 30px; margin-left: auto; margin-top: auto; }
		.child { position: absolute; right: 2px; bottom: 10%; height: 50%; width: 30%; }
		.item { flex: 1 1 auto; min-width: 0; }
		.scroll { height: 30px; overflow-y: auto; }
		.hidden { display: none; }
		.relative { position: relative; left: 3px; }
		.big { font-size: 20px; padding: 2em; }
		.wide .item { width: 60px; }
		.wide #stretch .item { width: 90px; }
		.red { color: red; }
		.grow { transition: height 0.1s; }
		.grow.big { height: 70px; }
		.tag:nth-child(2) { margin-top: 3px; }
	</style>
</head>
<body>
	<div id="flow"><span id="flow-text" class="tag">In the flow</span><div id="static" class="tag"><span id="static-text">Static</span></div><p class="tag">After</p></div>
	<div id="shrink" class="panel"><span id="shrink-text">Text</span><div id="shrink-child" class="child"><span id="shrink-child-text">c</span></div></div>
	<div id="stretch" class="panel"><div id="item-0" class="item"><span id="item-0-text">One</span></div><div id="item-1" class="item scroll"><span id="item-1-text">Two</span></div><div id="item-2" class="item relative"><div id="deep" class="child"><span id="deep-text">Deep</span></div></div></div>
	<div id="outer" class="panel"><div id="inner" class="panel"><span id="inner-text">Inner</span></div></div>
	<div id="pushed"><span id="pushed-text">Pushed</span></div>
</body>
</rml>
)";

static void Describe(Element* element, String& out)
{
	out += element->GetAddress(true, false);
	if (element->IsVisible(true))
	{
		const Vector2f offset = element->GetAbsoluteOffset(BoxArea::Border);
		const Vector2f size = element->GetBox().GetSize(BoxArea::Border);
		const Vector2f content = element->GetBox().GetSize(BoxArea::Content);
		const Colourb color = element->GetComputedValues().color();
		out += CreateString(" %a,%a %a,%a %a,%a %a,%a %d %d,%d,%d %g", offset.x, offset.y, size.x, size.y, content.x, content.y,
			element->GetScrollWidth(), element->GetScrollHeight(), element->GetNumBoxes(), color.red, color.green, color.blue,
			element->GetComputedValues().font_size());
	}
	out += "\n";
	for (int i = 0; i < element->GetNumChildren(true); i++)
		Describe(element->GetChild(i), out);
}

static String Describe(Element* element)
{
	String result;
	Describe(element, result);
	return result;
}

// Has every element updated, and the whole document laid out.
static void UpdateAll(Context* context, ElementDocument* document)
{
	document->SetClass("everything", !document->IsClassSet("everything"));
	document->SetProperty("clear", document->IsClassSet("everything") ? "both" : "left");
	context->Update();
}

TEST_CASE("partial_update.same_as_everything")
{
	Context* context = TestsShell::GetContext();
	REQUIRE(context);
	ElementDocument* document = context->LoadDocumentFromMemory(document_partial_rml);
	REQUIRE(document);
	document->Show();
	UpdateAll(context, document);

	const StringList ids = {"flow", "static", "shrink", "shrink-child", "stretch", "item-0", "item-1", "item-2", "deep", "outer", "inner", "pushed"};
	const StringList classes = {"hidden", "relative", "panel", "child", "big", "red", "wide", "scroll", "item", "tag"};
	const StringList properties = {"left", "right", "top", "bottom", "width", "height", "margin-left", "padding", "font-size", "position", "display",
		"float", "transform", "overflow"};
	const StringList lengths = {"auto", "0px", "13px", "25%", "2em"};
	const StringList positions = {"static", "relative", "absolute", "fixed"};
	const StringList displays = {"block", "none", "flex", "inline-block", "inline"};

	std::mt19937 random(7);
	const auto pick = [&](const StringList& list) -> String { return list[random() % list.size()]; };

	for (int i = 0; i < 6000; i++)
	{
		const int num_changes = 1 + int(random() % 3);
		String changes;
		for (int j = 0; j < num_changes; j++)
		{
			const String id = pick(ids);
			Element* element = document->GetElementById(id);
			REQUIRE(element);
			switch (random() % 6)
			{
			case 0:
			{
				Element* text = document->GetElementById(id + "-text");
				if (!text)
					break;
				text->SetInnerRML(String(random() % 40, 'x') + " " + String(random() % 9, 'y'));
				changes += "text " + id + "; ";
				break;
			}
			case 1:
			case 2:
			{
				const String name = pick(classes);
				element->SetClass(name, !element->IsClassSet(name));
				changes += "class " + id + " " + name + "; ";
				break;
			}
			case 3:
			{
				const String name = pick(properties);
				const String value = (name == "position" ? pick(positions)
						: name == "display"               ? pick(displays)
						: name == "float"                 ? pick({"none", "left"})
						: name == "overflow"              ? pick({"visible", "hidden", "auto"})
						: name == "transform"             ? pick({"none", "translateX(5px)"})
														  : pick(lengths));
				if (value == "auto" && (name == "padding" || name == "font-size"))
					break;
				element->SetProperty(name, value);
				changes += name + " " + id + " " + value + "; ";
				break;
			}
			case 4:
			{
				const String name = pick(properties);
				element->RemoveProperty(name);
				changes += "remove " + name + " " + id + "; ";
				break;
			}
			case 5:
			{
				Element* added = element->AppendChild(document->CreateElement("p"));
				added->SetInnerRML("added");
				added->SetClassNames(random() % 2 ? "added child" : "added");
				for (int k = 0; k < element->GetNumChildren() && element->GetNumChildren() > 5; k++)
				{
					if (element->GetChild(k)->GetTagName() == "p" && element->GetChild(k)->GetId().empty())
						element->RemoveChild(element->GetChild(k));
				}
				changes += "add " + id + "; ";
				break;
			}
			}
		}

		context->Update();
		context->Render();
		const String partial = Describe(document);
		UpdateAll(context, document);
		INFO("step ", i, ": ", changes);
		String everything = Describe(document);
		everything = StringUtilities::Replace(everything, ".everything", "");
		REQUIRE(StringUtilities::Replace(partial, ".everything", "") == everything);
	}

	document->Close();
	TestsShell::ShutdownShell();
}

TEST_CASE("partial_update.animate")
{
	TestsSystemInterface* system_interface = TestsShell::GetTestsSystemInterface();
	Context* context = TestsShell::GetContext();
	REQUIRE(context);
	ElementDocument* document = context->LoadDocumentFromMemory(document_partial_rml);
	REQUIRE(document);
	document->Show();

	double t = 0.0;
	system_interface->SetManualTime(t);
	Element* element = document->GetElementById("outer");
	element->SetProperty("height", "10px");
	for (int i = 0; i < 3; i++)
		context->Update();
	CHECK(element->GetBox().GetSize().y == 10.f);

	// Started on an element that nothing else changes on.
	element->Animate("height", Property(100.f, Unit::PX), 0.5f);
	for (int i = 0; i < 10; i++)
	{
		t += 0.1;
		system_interface->SetManualTime(t);
		context->Update();
	}
	CHECK(element->GetBox().GetSize().y == 100.f);

	system_interface->Reset();
	document->Close();
	TestsShell::ShutdownShell();
}
