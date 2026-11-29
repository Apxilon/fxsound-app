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

#pragma once

#include <JuceHeader.h>
#include "FxView.h"

//==============================================================================
/*
*/
class FxLiteView : public FxView
{
public:
    FxLiteView();
    ~FxLiteView() = default;

    void resized() override;
	void paint(Graphics& g) override;

private:
	// Compact layout: one sound profile list in a small card. The output device is shown and
	// switched from the window header.
	static constexpr int WIDTH = 400;
	static constexpr int MARGIN = 16;
	static constexpr int PADDING = 12;
	static constexpr int COMPACT_LIST_HEIGHT = 44;
	static constexpr int BACKGROUND_X = MARGIN;
	static constexpr int BACKGROUND_Y = 12;
	static constexpr int BACKGROUND_WIDTH = WIDTH - MARGIN * 2;
	static constexpr int BACKGROUND_HEIGHT = COMPACT_LIST_HEIGHT + PADDING * 2;
	// The window adds its own padding below the content, so no bottom margin here.
	static constexpr int HEIGHT = BACKGROUND_Y + BACKGROUND_HEIGHT;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FxLiteView)
};
