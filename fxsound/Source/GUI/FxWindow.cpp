/*
FxSound
Copyright (C) 2025  FxSound LLC

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include <JuceHeader.h>
#include "FxWindow.h"
#include "FxController.h"

//==============================================================================
FxWindow::FxWindow(String name) : title_bar_(name), content_(nullptr)
{
    setLookAndFeel(&LookAndFeel::getDefaultLookAndFeel());

	setSize(64, 64);

	title_bar_.setSize(64, FxTheme::TITLE_BAR_HEIGHT - 1);
	addAndMakeVisible(title_bar_);

    draw_shadow_ = true;
    shadow_width_ = SHADOW_WIDTH;
}

FxWindow::~FxWindow()
{
	setLookAndFeel(nullptr);
}

#if FX_JUCE_HAS_CREATE_DESKTOP_WINDOW
void FxWindow::createDesktopWindow(const DesktopWindowOptions& options)
{
	Component::createDesktopWindow(options);

	// The peer only exists once the window is on the desktop
	FxController::getInstance().setRenderingEngine(*this);
}
#else
void FxWindow::addToDesktop(int window_style_flags, void* native_window_to_attach_to)
{
	Component::addToDesktop(window_style_flags, native_window_to_attach_to);

	// The peer only exists once the window is on the desktop
	FxController::getInstance().setRenderingEngine(*this);
}
#endif

void FxWindow::setContent(Component* content)
{
	int x = -1;
	int y = -1;

	if (content_ != nullptr && content_ != content)
	{
		if (content->getWidth() > content_->getWidth())
		{
			x = getX() - (content->getWidth() - content_->getWidth()) / 2;
		}
		else
		{
			x = getX() + (content_->getWidth() - content->getWidth()) / 2;
		}

		if (content->getHeight() > content_->getHeight())
		{
			y = getY() - (content->getHeight() - content_->getHeight()) / 2;
		}
		else
		{
			y = getY() + (content_->getHeight() - content->getHeight()) / 2;
		}
	}

	if (content != content_)
	{
		removeChildComponent(content_);
		content_ = content;
		addAndMakeVisible(content);
	}

	content_->setBounds(shadow_width_, title_bar_.getBottom() + 1, content_->getWidth(), content_->getHeight());
	if (x >= 0 && y >= 0)
	{
		setBounds(x-shadow_width_, y-shadow_width_, content_->getWidth() + shadow_width_*2, content_->getHeight() + title_bar_.getHeight() + FxTheme::WINDOW_CORNER_RADIUS + shadow_width_*2);
	}
	else
	{
		setSize(content_->getWidth() + shadow_width_*2, content_->getHeight() + title_bar_.getHeight() + FxTheme::WINDOW_CORNER_RADIUS + shadow_width_*2);
	}
}

void FxWindow::startLogoAnimation()
{
	title_bar_.startLogoAnimation();
}

void FxWindow::stopLogoAnimation()
{
	title_bar_.stopLogoAnimation();
}

void FxWindow::addToolbarButton(Button* toolbarButton, bool right_aligned)
{
	title_bar_.addToolbarButton(toolbarButton, right_aligned);
}

void FxWindow::setSubtitle(const String& text, const String& tooltip, std::function<void()> on_click)
{
	title_bar_.setSubtitle(text, tooltip, on_click);
}

void FxWindow::enableShadow(bool enable)
{
    draw_shadow_ = enable;
    if (enable)
    {
        shadow_width_ = SHADOW_WIDTH;
    }
    else
    {
        shadow_width_ = 0;
    }
}

bool FxWindow::isShadowEnabled()
{
    return draw_shadow_;
}

void FxWindow::paint(Graphics& g)
{
	auto& theme = dynamic_cast<FxTheme&>(getLookAndFeel());

    if (draw_shadow_ && shadow_width_ != 0)
    {
        DropShadow shadow;
        Path path;
        path.addRoundedRectangle(juce::Rectangle<int>(shadow_width_, shadow_width_, getWidth() - shadow_width_ * 2, getHeight() - shadow_width_ * 2), (float)FxTheme::WINDOW_CORNER_RADIUS);
        shadow.radius = shadow_width_;
        shadow.drawForPath(g, path);
    }
    
	g.setFillType(FillType(theme.getCurrentColourScheme().getUIColour(LookAndFeel_V4::ColourScheme::windowBackground)));
    if (isOpaque())
    {       
        g.fillRect((float)shadow_width_, (float)shadow_width_, (float)getWidth() - shadow_width_*2, (float)getHeight() - shadow_width_*2);
    }
    else
    {
        g.fillRoundedRectangle((float)shadow_width_, (float)shadow_width_, (float)getWidth() - shadow_width_ * 2, (float)getHeight() - shadow_width_ * 2, (float)FxTheme::WINDOW_CORNER_RADIUS);        
    }

	g.setColour(Colour(FXCOLOR(ControlBackground)).withAlpha(1.0f));
	g.drawLine((float)shadow_width_, (float)title_bar_.getBottom(), (float)getWidth() - shadow_width_*2, (float)title_bar_.getBottom());
}

void FxWindow::resized()
{
	title_bar_.setBounds(FxTheme::WINDOW_CORNER_RADIUS + shadow_width_, shadow_width_, getWidth() - FxTheme::WINDOW_CORNER_RADIUS*2 - shadow_width_*2, title_bar_.getHeight());
	if (content_ != nullptr)
	{
		content_->setBounds(shadow_width_, title_bar_.getBottom() + 1, content_->getWidth(), content_->getHeight());
	}
}

void FxWindow::CloseButton::paintButton(Graphics& g, bool, bool)
{
	auto& theme = dynamic_cast<LookAndFeel_V4&>(getLookAndFeel());
	g.fillAll(theme.getCurrentColourScheme().getUIColour(LookAndFeel_V4::ColourScheme::windowBackground));

	auto rect = Justification(Justification::centred)
		.appliedToRectangle(juce::Rectangle<int>(getHeight(), getHeight()), getLocalBounds())
		.toFloat();

	Path shape;
	shape.addLineSegment({ 0.0f, 0.0f, 1.0f, 1.0f }, 0.08f);
	shape.addLineSegment({ 1.0f, 0.0f, 0.0f, 1.0f }, 0.08f);

	g.setColour(Colour(FXCOLOR(ImageButton)).withAlpha(1.0f));
	g.fillPath(shape, shape.getTransformToScaleToFit(rect, true));
}

FxWindow::TitleBar::TitleBar(String name)
{
	name_ = name;
	dragging_ = false;

	addChildComponent(title_);

	addChildComponent(brand_);
	brand_.setJustificationType(Justification::centredLeft);
	brand_.setInterceptsMouseClicks(false, false);

	addChildComponent(subtitle_);
	subtitle_.setJustificationType(Justification::centredLeft);
	subtitle_.setMinimumHorizontalScale(1.0f);
	subtitle_.addMouseListener(this, false);

	updateLogo();
	if (animation_icon_.get() != nullptr)
	{
		animation_icon_->setAlpha(0.0f);
	}

	setFocusContainerType(FocusContainerType::keyboardFocusContainer);

	close_button_.setMouseCursor(MouseCursor::PointingHandCursor);
	close_button_.setSize(CLOSE_BUTTON_WIDTH, CLOSE_BUTTON_WIDTH);
	addAndMakeVisible(close_button_);
	close_button_.addListener(this);
}

void FxWindow::TitleBar::startLogoAnimation()
{
	if (animation_icon_.get() != nullptr)
	{
		Desktop::getInstance().getAnimator().fadeOut(icon_.get(), 600);
		Desktop::getInstance().getAnimator().fadeIn(animation_icon_.get(), 600);
	}
}
void FxWindow::TitleBar::stopLogoAnimation()
{
	if (animation_icon_.get() != nullptr)
	{
		Desktop::getInstance().getAnimator().fadeOut(animation_icon_.get(), 600);
		Desktop::getInstance().getAnimator().fadeIn(icon_.get(), 600);
	}
}

void FxWindow::TitleBar::addToolbarButton(Button* toolbarButton, bool right_aligned)
{
	if (toolbarButton != nullptr)
	{
		// If translated text is added to the text button in the toolbar, it doesn't change on language change
		// So, the text button is added to the toolbar with button name in English and then button text is translated from button name
		// On repaint, the translated button text is updated
		if (TextButton* text_button = dynamic_cast<TextButton*>(toolbarButton))
		{
			if (const auto& text = text_button->getName() ; text.isNotEmpty())
			{
				text_button->setButtonText(TRANS(text));
			}
		}

		if (!getWantsKeyboardFocus())
		{
			setWantsKeyboardFocus(true);
		}

		toolbar_buttons_.push_back({ toolbarButton, right_aligned });
		addAndMakeVisible(toolbarButton);
	}
}

void FxWindow::TitleBar::paint(Graphics& g)
{
	auto& theme = dynamic_cast<FxTheme&>(getLookAndFeel());
	g.fillAll(theme.getCurrentColourScheme().getUIColour(LookAndFeel_V4::ColourScheme::windowBackground));

	if (!chevron_bounds_.isEmpty() && subtitle_.isVisible())
	{
		// Down arrow after the subtitle: it opens a list (eg. of output devices).
		Path chevron;
		chevron.startNewSubPath(chevron_bounds_.getX(), chevron_bounds_.getY());
		chevron.lineTo(chevron_bounds_.getCentreX(), chevron_bounds_.getBottom());
		chevron.lineTo(chevron_bounds_.getRight(), chevron_bounds_.getY());
		g.setColour(subtitle_.findColour(Label::ColourIds::textColourId));
		g.strokePath(chevron, PathStrokeType(1.5f, PathStrokeType::curved, PathStrokeType::rounded));
	}

    title_.setText(TRANS(name_), NotificationType::dontSendNotification);
    auto font = theme.getNormalFont();
    title_.setFont(font);
#if JUCE_MAJOR_VERSION >= 8
    title_.setSize(static_cast<int>(GlyphArrangement::getStringWidth(font, TRANS(name_)) * 2), static_cast<int>(font.getHeight()));
#else
    title_.setSize(font.getStringWidth(TRANS(name_)) * 2, (int)font.getHeight());
#endif

	for (auto& item : toolbar_buttons_)
	{
		Button* button = item.first;

		if (TextButton* text_button = dynamic_cast<TextButton*>(button))
		{
			if (const auto& text = text_button->getName() ; text.isNotEmpty())
			{
				text_button->setButtonText(TRANS(text));
			}
		}
	}
}

void FxWindow::TitleBar::resized()
{
	RectanglePlacement right_placement = { RectanglePlacement::xRight | RectanglePlacement::yMid | RectanglePlacement::doNotResize };
	close_button_.setBounds(right_placement.appliedTo(close_button_.getLocalBounds(), getLocalBounds()));
	RectanglePlacement left_placement = { RectanglePlacement::xLeft | RectanglePlacement::yMid | RectanglePlacement::doNotResize };
	
	if (!title_.isVisible())
	{
		auto bounds = juce::Rectangle<int>(0, 0, BRAND_ICON_SIZE, BRAND_ICON_SIZE);
		RectanglePlacement icon_placement = { RectanglePlacement::xLeft | RectanglePlacement::yTop | RectanglePlacement::doNotResize };

		icon_->setBounds(icon_placement.appliedTo(bounds, getLocalBounds()));
		if (animation_icon_.get() != nullptr)
		{
			animation_icon_->setBounds(icon_placement.appliedTo(bounds, getLocalBounds()));
		}
	}
	else
	{
		auto width = (ICON_HEIGHT - 1)*icon_->getWidth() / icon_->getHeight();
		auto bounds = juce::Rectangle<int>(0, 0, width, ICON_HEIGHT - 1);
		icon_->setBounds(bounds);
		title_.setBounds(left_placement.appliedTo(title_.getLocalBounds(), getLocalBounds()).withX(width + 2));
	}

	int right_buttons_x = close_button_.getX();

	if (!toolbar_buttons_.empty())
	{
		int x_right = close_button_.getWidth() + BUTTON_GAP;
		int x_left = icon_->getWidth() + 15;

		for (auto& item : toolbar_buttons_)
		{
			auto* button = item.first;
			auto right_aligned = item.second;

			if (right_aligned)
			{
				auto destBounds = getLocalBounds().reduced(x_right, 0);
				button->setBounds(right_placement.appliedTo(button->getLocalBounds(), destBounds));
				x_right += button->getWidth() + BUTTON_GAP;
				right_buttons_x = jmin(right_buttons_x, button->getX());
			}
			else
			{
				auto destBounds = getLocalBounds().reduced(x_left, 0);
				button->setBounds(left_placement.appliedTo(button->getLocalBounds(), destBounds));
				x_left += button->getWidth() + 20;
			}
		}
	}

	if (brand_.isVisible())
	{
		// Name and subtitle stacked beside the icon, centred together.
		auto text_width = jmax(0, right_buttons_x - 12 - BRAND_TEXT_X);
		auto block_height = BRAND_TEXT_HEIGHT + (subtitle_.isVisible() ? SUBTITLE_HEIGHT : 0);
		auto y = (FxTheme::TITLE_BAR_HEIGHT - block_height) / 2;
		auto border = brand_.getBorderSize().getLeft();
		brand_.setBounds(BRAND_TEXT_X - border, y, text_width + border, BRAND_TEXT_HEIGHT);

		chevron_bounds_ = {};
		if (subtitle_.isVisible())
		{
			// Size the subtitle to its text so the chevron sits right after it.
			auto chevron_space = on_subtitle_click_ ? CHEVRON_WIDTH + 6 : 0;
#if JUCE_MAJOR_VERSION >= 8
			auto string_width = static_cast<int>(std::ceil(GlyphArrangement::getStringWidth(subtitle_.getFont(), subtitle_.getText())));
#else
			auto string_width = subtitle_.getFont().getStringWidth(subtitle_.getText());
#endif
			auto label_border = subtitle_.getBorderSize().getLeftAndRight();
			auto width = jmin(string_width + label_border, text_width + label_border - chevron_space);
			subtitle_.setBounds(BRAND_TEXT_X - subtitle_.getBorderSize().getLeft(), y + BRAND_TEXT_HEIGHT, jmax(0, width), SUBTITLE_HEIGHT);

			if (on_subtitle_click_)
			{
				auto chevron_x = (float)(subtitle_.getRight() - subtitle_.getBorderSize().getRight() + 6);
				chevron_bounds_ = { chevron_x, (float)subtitle_.getY() + (SUBTITLE_HEIGHT - 5) / 2.0f, (float)CHEVRON_WIDTH, 5.0f };
			}
		}
		repaint();
	}
}

void FxWindow::TitleBar::setSubtitle(const String& text, const String& tooltip, std::function<void()> on_click)
{
	auto shown_changed = subtitle_.getText().isEmpty() != text.isEmpty();

	subtitle_.setText(text, NotificationType::dontSendNotification);
	subtitle_.setTooltip(tooltip);
	on_subtitle_click_ = on_click;
	subtitle_.setMouseCursor(on_click ? MouseCursor::PointingHandCursor : MouseCursor::NormalCursor);
	subtitle_.setVisible(text.isNotEmpty());

	auto& theme = dynamic_cast<FxTheme&>(LookAndFeel::getDefaultLookAndFeel());
	subtitle_.setFont(theme.getNormalFont().withHeight(12.0f));
	subtitle_.setColour(Label::ColourIds::textColourId, Colour(FXCOLOR(DefaultText)).withAlpha(1.0f));

	ignoreUnused(shown_changed);
	resized();
}

void FxWindow::TitleBar::lookAndFeelChanged()
{
	auto icon_alpha = icon_->getAlpha();
	float animation_icon_alpha = 0.0f;
	if (animation_icon_.get() != nullptr)
	{
		animation_icon_alpha = animation_icon_->getAlpha();
	}

	updateLogo();

	icon_->setAlpha(icon_alpha);
	if (animation_icon_.get() != nullptr)
	{
		animation_icon_->setAlpha(animation_icon_alpha);
	}

	subtitle_.setColour(Label::ColourIds::textColourId, Colour(FXCOLOR(DefaultText)).withAlpha(1.0f));
	repaint();
}

void FxWindow::TitleBar::buttonClicked(Button* button)
{
	if (button == &close_button_)
	{
		auto parent = dynamic_cast<FxWindow*>(getParentComponent());
		parent->closeButtonPressed();
	}
}

void FxWindow::TitleBar::mouseDown(const MouseEvent& e)
{
	if (e.eventComponent == &subtitle_ && on_subtitle_click_)
	{
		on_subtitle_click_();
		return;
	}

	dragging_ = true;
	auto parent = dynamic_cast<FxWindow*>(getParentComponent());
	dragger_.startDraggingComponent(parent, e);
}

void FxWindow::TitleBar::mouseDrag(const MouseEvent& e)
{
	if (dragging_)
	{
		auto parent = dynamic_cast<FxWindow*>(getParentComponent());
		dragger_.dragComponent(parent, e, nullptr);
	}
}

void FxWindow::TitleBar::mouseUp(const MouseEvent&)
{
	dragging_ = false;
}

void FxWindow::TitleBar::updateLogo()
{
	if (name_.isEmpty())
	{
		// The app icon at full colour (no dimmed "off" variant), with the name drawn as text.
		auto icon_y = (float)(FxTheme::TITLE_BAR_HEIGHT - BRAND_ICON_SIZE) / 2;
		icon_.reset(Drawable::createFromImageData(FXIMAGE(IconLogo), FXIMAGESIZE(IconLogo)));
		icon_->setTransformToFit(juce::Rectangle<float>(0, icon_y, (float)BRAND_ICON_SIZE, (float)BRAND_ICON_SIZE),
			{ RectanglePlacement::xLeft | RectanglePlacement::yMid });
		animation_icon_.reset();

		auto& theme = dynamic_cast<FxTheme&>(LookAndFeel::getDefaultLookAndFeel());
		brand_.setText("LiftOak Sound", NotificationType::dontSendNotification);
		brand_.setFont(theme.getTitleFont().withHeight(17.0f));
		brand_.setColour(Label::ColourIds::textColourId, theme.getCurrentColourScheme().getUIColour(LookAndFeel_V4::ColourScheme::highlightedText).withAlpha(1.0f));
		brand_.setVisible(true);
	}
	else
	{
		icon_.reset(Drawable::createFromImageData(FXIMAGE(IconLogo), FXIMAGESIZE(IconLogo)));
		auto width = (ICON_HEIGHT - 1) * icon_->getWidth() / icon_->getHeight();
		icon_->setTransformToFit(juce::Rectangle<float>(0, (float)(FxTheme::TITLE_BAR_HEIGHT - ICON_HEIGHT - 1) / 2, (float)width, (float)ICON_HEIGHT - 1),
			{ RectanglePlacement::xLeft | RectanglePlacement::yMid });

		auto& theme = dynamic_cast<FxTheme&>(LookAndFeel::getDefaultLookAndFeel());
		auto font = theme.getNormalFont();

		title_.setText(name_, NotificationType::dontSendNotification);
		title_.setColour(Label::ColourIds::textColourId, theme.getCurrentColourScheme().getUIColour(LookAndFeel_V4::ColourScheme::highlightedText));
		title_.setFont(font);
		title_.setJustificationType(Justification::centredLeft);
#if JUCE_MAJOR_VERSION >= 8
		title_.setSize(static_cast<int>(GlyphArrangement::getStringWidth(font, name_) * 2), static_cast<int>(font.getHeight()));
#else
		title_.setSize(font.getStringWidth(name_) * 2, (int)font.getHeight());
#endif
		title_.setVisible(true);
	}

	addAndMakeVisible(icon_.get());
	if (animation_icon_.get() != nullptr)
	{
		addAndMakeVisible(animation_icon_.get());
	}
}