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
#include "FxLiteView.h"
#include "FxController.h"

//==============================================================================
FxLiteView::FxLiteView()
{	
	setOpaque(false);
	setSize(WIDTH, HEIGHT);

	endpoint_list_.setVisible(false);
	preset_list_.setSize(BACKGROUND_WIDTH - PADDING * 2, COMPACT_LIST_HEIGHT);
}

void FxLiteView::resized()
{
	preset_list_.setBounds(BACKGROUND_X + PADDING, BACKGROUND_Y + PADDING, BACKGROUND_WIDTH - PADDING * 2, COMPACT_LIST_HEIGHT);
	endpoint_list_.setVisible(false);
}

void FxLiteView::paint(Graphics& g)
{
	auto& theme = dynamic_cast<LookAndFeel_V4&>(getLookAndFeel());

	g.setFillType(FillType(theme.getCurrentColourScheme().getUIColour(LookAndFeel_V4::ColourScheme::windowBackground)));
	g.fillAll();

	g.setFillType(FillType(Colour(FXCOLOR(DefaultFill)).withAlpha(0.2f)));
	g.fillRoundedRectangle(BACKGROUND_X, BACKGROUND_Y, BACKGROUND_WIDTH, BACKGROUND_HEIGHT, 10);

    auto power_state = FxModel::getModel().getPowerState();
    preset_list_.setEnabled(power_state);
}