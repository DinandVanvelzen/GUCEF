/*
 *  gucefINPUT: GUCEF module providing input device interaction
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

#ifndef GUCEFINPUT_H
#define GUCEFINPUT_H

#ifdef __cplusplus
namespace GUCEF {

/**
 *      This is the main include header for the gucefINPUT library.
 *      It is part of a framework called GUCEF.
 *      All classes in this library have to do with user input management and
 *      the interfacing with the hardware.
 */
namespace INPUT {} }
#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_ETYPES_H
#include "gucefINPUT_ETypes.h"
#define GUCEF_INPUT_ETYPES_H
#endif /* GUCEF_INPUT_ETYPES_H ? */

#ifndef GUCEF_INPUT_CONFIG_H
#include "gucefINPUT_config.h"
#define GUCEF_INPUT_CONFIG_H
#endif /* GUCEF_INPUT_CONFIG_H ? */

/*
 *      Library specific macros and generic macros
 */
#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

/*---------------------------------------------------------------------------/

        C++ includes

/---------------------------------------------------------------------------*/
#ifdef __cplusplus

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTEXT_H
#include "CInputContext.h"
#define GUCEF_INPUT_CINPUTCONTEXT_H
#endif /* GUCEF_INPUT_CINPUTCONTEXT_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONMAP_H
#include "CInputActionMap.h"
#define GUCEF_INPUT_CINPUTACTIONMAP_H
#endif /* GUCEF_INPUT_CINPUTACTIONMAP_H ? */

#ifndef GUCEF_INPUT_ACTIONEVENTDATA_H
#include "gucefINPUT_ActionEventData.h"
#define GUCEF_INPUT_ACTIONEVENTDATA_H
#endif /* GUCEF_INPUT_ACTIONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CTCONCRETEACTIONEVENTDATA_H
#include "gucefINPUT_CTConcreteActionEventData.h"
#define GUCEF_INPUT_CTCONCRETEACTIONEVENTDATA_H
#endif /* GUCEF_INPUT_CTCONCRETEACTIONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CACTIONEVENTDATA_H
#include "gucefINPUT_CActionEventData.h"
#define GUCEF_INPUT_CACTIONEVENTDATA_H
#endif /* GUCEF_INPUT_CACTIONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CINPUTDEVICE_H
#include "gucefINPUT_CInputDevice.h"
#define GUCEF_INPUT_CINPUTDEVICE_H
#endif /* GUCEF_INPUT_CINPUTDEVICE_H ? */

#ifndef GUCEF_INPUT_CINPUTDRIVER_H
#include "gucefINPUT_CInputDriver.h"
#define GUCEF_INPUT_CINPUTDRIVER_H
#endif /* GUCEF_INPUT_CINPUTDRIVER_H ? */

#ifndef GUCEF_INPUT_CVIRTUALINPUTDRIVER_H
#include "gucefINPUT_CVirtualInputDriver.h"
#define GUCEF_INPUT_CVIRTUALINPUTDRIVER_H
#endif /* GUCEF_INPUT_CVIRTUALINPUTDRIVER_H ? */

#ifndef GUCEF_INPUT_CINPUTOBSERVERSWITCH_H
#include "gucefINPUT_CInputObserverSwitch.h"
#define GUCEF_INPUT_CINPUTOBSERVERSWITCH_H
#endif /* GUCEF_INPUT_CINPUTOBSERVERSWITCH_H ? */

#ifndef GUCEF_INPUT_CKEYBOARD_H
#include "gucefINPUT_CKeyboard.h"
#define GUCEF_INPUT_CKEYBOARD_H
#endif /* GUCEF_INPUT_CKEYBOARD_H ? */

#ifndef GUCEF_INPUT_CKEYMODSTATECHANGEDEVENTDATA_H
#include "gucefINPUT_CKeyModStateChangedEventData.h"
#define GUCEF_INPUT_CKEYMODSTATECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CKEYMODSTATECHANGEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CKEYSTATECHANGEDEVENTDATA_H
#include "gucefINPUT_CKeyStateChangedEventData.h"
#define GUCEF_INPUT_CKEYSTATECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CKEYSTATECHANGEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CKEYBOARDTEXTEVENTDATA_H
#include "gucefINPUT_CKeyboardTextEventData.h"
#define GUCEF_INPUT_CKEYBOARDTEXTEVENTDATA_H
#endif /* GUCEF_INPUT_CKEYBOARDTEXTEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CMOUSE_H
#include "gucefINPUT_CMouse.h"
#define GUCEF_INPUT_CMOUSE_H
#endif /* GUCEF_INPUT_CMOUSE_H ? */

#ifndef GUCEF_INPUT_CMOUSEBUTTONEVENTDATA_H
#include "gucefINPUT_CMouseButtonEventData.h"
#define GUCEF_INPUT_CMOUSEBUTTONEVENTDATA_H
#endif /* GUCEF_INPUT_CMOUSEBUTTONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CMOUSEMOVEDEVENTDATA_H
#include "gucefINPUT_CMouseMovedEventData.h"
#define GUCEF_INPUT_CMOUSEMOVEDEVENTDATA_H
#endif /* GUCEF_INPUT_CMOUSEMOVEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CMOUSEVARIABLECHANGEDEVENTDATA_H
#include "gucefINPUT_CMouseVariableChangedEventData.h"
#define GUCEF_INPUT_CMOUSEVARIABLECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CMOUSEVARIABLECHANGEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CINPUTVALUE_H
#include "gucefINPUT_CInputValue.h"
#define GUCEF_INPUT_CINPUTVALUE_H
#endif /* GUCEF_INPUT_CINPUTVALUE_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLPATH_H
#include "gucefINPUT_CInputControlPath.h"
#define GUCEF_INPUT_CINPUTCONTROLPATH_H
#endif /* GUCEF_INPUT_CINPUTCONTROLPATH_H ? */

#ifndef GUCEF_INPUT_CGAMEPADLAYOUT_H
#include "gucefINPUT_CGamepadLayout.h"
#define GUCEF_INPUT_CGAMEPADLAYOUT_H
#endif /* GUCEF_INPUT_CGAMEPADLAYOUT_H ? */

#ifndef GUCEF_INPUT_CINPUTMODIFIERDEFINITION_H
#include "gucefINPUT_CInputModifierDefinition.h"
#define GUCEF_INPUT_CINPUTMODIFIERDEFINITION_H
#endif /* GUCEF_INPUT_CINPUTMODIFIERDEFINITION_H ? */

#ifndef GUCEF_INPUT_CINPUTTRIGGERDEFINITION_H
#include "gucefINPUT_CInputTriggerDefinition.h"
#define GUCEF_INPUT_CINPUTTRIGGERDEFINITION_H
#endif /* GUCEF_INPUT_CINPUTTRIGGERDEFINITION_H ? */

#ifndef GUCEF_INPUT_CIINPUTACTIONSTATEPROVIDER_H
#include "gucefINPUT_CIInputActionStateProvider.h"
#define GUCEF_INPUT_CIINPUTACTIONSTATEPROVIDER_H
#endif /* GUCEF_INPUT_CIINPUTACTIONSTATEPROVIDER_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONDEFINITION_H
#include "gucefINPUT_CInputActionDefinition.h"
#define GUCEF_INPUT_CINPUTACTIONDEFINITION_H
#endif /* GUCEF_INPUT_CINPUTACTIONDEFINITION_H ? */

#ifndef GUCEF_INPUT_CINPUTMAPPING_H
#include "gucefINPUT_CInputMapping.h"
#define GUCEF_INPUT_CINPUTMAPPING_H
#endif /* GUCEF_INPUT_CINPUTMAPPING_H ? */

#ifndef GUCEF_INPUT_CINPUTMAPPINGCONTEXT_H
#include "gucefINPUT_CInputMappingContext.h"
#define GUCEF_INPUT_CINPUTMAPPINGCONTEXT_H
#endif /* GUCEF_INPUT_CINPUTMAPPINGCONTEXT_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGSET_H
#include "gucefINPUT_CInputBindingSet.h"
#define GUCEF_INPUT_CINPUTBINDINGSET_H
#endif /* GUCEF_INPUT_CINPUTBINDINGSET_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONEVENTDATA_H
#include "gucefINPUT_CInputActionEventData.h"
#define GUCEF_INPUT_CINPUTACTIONEVENTDATA_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#include "gucefINPUT_CInputActionEvaluator.h"
#define GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVALUATOR_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#include "gucefINPUT_CInputControllerBridge.h"
#define GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H ? */

#ifndef GUCEF_INPUT_GAMEPADTYPES_H
#include "gucefINPUT_GamepadTypes.h"
#define GUCEF_INPUT_GAMEPADTYPES_H
#endif /* GUCEF_INPUT_GAMEPADTYPES_H ? */

#ifndef GUCEF_INPUT_TOUCHTYPES_H
#include "gucefINPUT_TouchTypes.h"
#define GUCEF_INPUT_TOUCHTYPES_H
#endif /* GUCEF_INPUT_TOUCHTYPES_H ? */

#ifndef GUCEF_INPUT_CIINPUTCLOCK_H
#include "gucefINPUT_CIInputClock.h"
#define GUCEF_INPUT_CIINPUTCLOCK_H
#endif /* GUCEF_INPUT_CIINPUTCLOCK_H ? */

#ifndef GUCEF_INPUT_CIINPUTCONTROLLISTENER_H
#include "gucefINPUT_CIInputControlListener.h"
#define GUCEF_INPUT_CIINPUTCONTROLLISTENER_H
#endif /* GUCEF_INPUT_CIINPUTCONTROLLISTENER_H ? */

#ifndef GUCEF_INPUT_CINPUTSYSTEMCLOCK_H
#include "gucefINPUT_CInputSystemClock.h"
#define GUCEF_INPUT_CINPUTSYSTEMCLOCK_H
#endif /* GUCEF_INPUT_CINPUTSYSTEMCLOCK_H ? */

#ifndef GUCEF_INPUT_CINPUTMANUALCLOCK_H
#include "gucefINPUT_CInputManualClock.h"
#define GUCEF_INPUT_CINPUTMANUALCLOCK_H
#endif /* GUCEF_INPUT_CINPUTMANUALCLOCK_H ? */

#ifndef GUCEF_INPUT_CGAMEPADDESCRIPTOR_H
#include "gucefINPUT_CGamepadDescriptor.h"
#define GUCEF_INPUT_CGAMEPADDESCRIPTOR_H
#endif /* GUCEF_INPUT_CGAMEPADDESCRIPTOR_H ? */

#ifndef GUCEF_INPUT_CGAMEPADSTATE_H
#include "gucefINPUT_CGamepadState.h"
#define GUCEF_INPUT_CGAMEPADSTATE_H
#endif /* GUCEF_INPUT_CGAMEPADSTATE_H ? */

#ifndef GUCEF_INPUT_CGAMEPAD_H
#include "gucefINPUT_CGamepad.h"
#define GUCEF_INPUT_CGAMEPAD_H
#endif /* GUCEF_INPUT_CGAMEPAD_H ? */

#ifndef GUCEF_INPUT_CGAMEPADBUTTONEVENTDATA_H
#include "gucefINPUT_CGamepadButtonEventData.h"
#define GUCEF_INPUT_CGAMEPADBUTTONEVENTDATA_H
#endif /* GUCEF_INPUT_CGAMEPADBUTTONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H
#include "gucefINPUT_CGamepadAxisEventData.h"
#define GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H
#endif /* GUCEF_INPUT_CGAMEPADAXISEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H
#include "gucefINPUT_CGamepadConnectionEventData.h"
#define GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H
#endif /* GUCEF_INPUT_CGAMEPADCONNECTIONEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGELEMENT_H
#include "gucefINPUT_CGamepadMappingElement.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGELEMENT_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGELEMENT_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPING_H
#include "gucefINPUT_CGamepadMapping.h"
#define GUCEF_INPUT_CGAMEPADMAPPING_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPING_H ? */

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#include "gucefINPUT_CGamepadMappingDatabase.h"
#define GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H ? */

#ifndef GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#include "gucefINPUT_CRawJoystickReporter.h"
#define GUCEF_INPUT_CRAWJOYSTICKREPORTER_H
#endif /* GUCEF_INPUT_CRAWJOYSTICKREPORTER_H ? */

#ifndef GUCEF_INPUT_CHAPTICEFFECT_H
#include "gucefINPUT_CHapticEffect.h"
#define GUCEF_INPUT_CHAPTICEFFECT_H
#endif /* GUCEF_INPUT_CHAPTICEFFECT_H ? */

#ifndef GUCEF_INPUT_CINPUTDEVICEBOOLSTATECHANGEDEVENTDATA_H
#include "gucefINPUT_CInputDeviceBoolStateChangedEventData.h"
#define GUCEF_INPUT_CINPUTDEVICEBOOLSTATECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CINPUTDEVICEBOOLSTATECHANGEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CINPUTDEVICEVARSTATECHANGEDEVENTDATA_H
#include "gucefINPUT_CInputDeviceVarStateChangedEventData.h"
#define GUCEF_INPUT_CINPUTDEVICEVARSTATECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CINPUTDEVICEVARSTATECHANGEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CSTICKRESPONSE_H
#include "gucefINPUT_CStickResponse.h"
#define GUCEF_INPUT_CSTICKRESPONSE_H
#endif /* GUCEF_INPUT_CSTICKRESPONSE_H ? */

#ifndef GUCEF_INPUT_CTRIGGERRESPONSE_H
#include "gucefINPUT_CTriggerResponse.h"
#define GUCEF_INPUT_CTRIGGERRESPONSE_H
#endif /* GUCEF_INPUT_CTRIGGERRESPONSE_H ? */

#ifndef GUCEF_INPUT_CSTICKDIRECTIONFILTER_H
#include "gucefINPUT_CStickDirectionFilter.h"
#define GUCEF_INPUT_CSTICKDIRECTIONFILTER_H
#endif /* GUCEF_INPUT_CSTICKDIRECTIONFILTER_H ? */

#ifndef GUCEF_INPUT_CTOUCHPOINT_H
#include "gucefINPUT_CTouchPoint.h"
#define GUCEF_INPUT_CTOUCHPOINT_H
#endif /* GUCEF_INPUT_CTOUCHPOINT_H ? */

#ifndef GUCEF_INPUT_CTOUCHFRAME_H
#include "gucefINPUT_CTouchFrame.h"
#define GUCEF_INPUT_CTOUCHFRAME_H
#endif /* GUCEF_INPUT_CTOUCHFRAME_H ? */

#ifndef GUCEF_INPUT_CTOUCHPOINTEVENTDATA_H
#include "gucefINPUT_CTouchPointEventData.h"
#define GUCEF_INPUT_CTOUCHPOINTEVENTDATA_H
#endif /* GUCEF_INPUT_CTOUCHPOINTEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CTOUCHSURFACE_H
#include "gucefINPUT_CTouchSurface.h"
#define GUCEF_INPUT_CTOUCHSURFACE_H
#endif /* GUCEF_INPUT_CTOUCHSURFACE_H ? */

#ifndef GUCEF_INPUT_CINPUTPLAYERSETTINGS_H
#include "gucefINPUT_CInputPlayerSettings.h"
#define GUCEF_INPUT_CINPUTPLAYERSETTINGS_H
#endif /* GUCEF_INPUT_CINPUTPLAYERSETTINGS_H ? */

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLE_H
#include "gucefINPUT_CInputAxisSample.h"
#define GUCEF_INPUT_CINPUTAXISSAMPLE_H
#endif /* GUCEF_INPUT_CINPUTAXISSAMPLE_H ? */

#ifndef GUCEF_INPUT_CINPUTAXISSAMPLEBUILDER_H
#include "gucefINPUT_CInputAxisSampleBuilder.h"
#define GUCEF_INPUT_CINPUTAXISSAMPLEBUILDER_H
#endif /* GUCEF_INPUT_CINPUTAXISSAMPLEBUILDER_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGOVERRIDE_H
#include "gucefINPUT_CInputBindingOverride.h"
#define GUCEF_INPUT_CINPUTBINDINGOVERRIDE_H
#endif /* GUCEF_INPUT_CINPUTBINDINGOVERRIDE_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGCONFLICT_H
#include "gucefINPUT_CInputBindingConflict.h"
#define GUCEF_INPUT_CINPUTBINDINGCONFLICT_H
#endif /* GUCEF_INPUT_CINPUTBINDINGCONFLICT_H ? */

#ifndef GUCEF_INPUT_CINPUTPLAYERPROFILE_H
#include "gucefINPUT_CInputPlayerProfile.h"
#define GUCEF_INPUT_CINPUTPLAYERPROFILE_H
#endif /* GUCEF_INPUT_CINPUTPLAYERPROFILE_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONMAPIMPORTER_H
#include "gucefINPUT_CInputActionMapImporter.h"
#define GUCEF_INPUT_CINPUTACTIONMAPIMPORTER_H
#endif /* GUCEF_INPUT_CINPUTACTIONMAPIMPORTER_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#ifndef GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#include "inputdriverpluginstructs.h"
#define GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H
#endif /* GUCEF_INPUT_INPUTDRIVERPLUGINSTRUCTS_H ? */

#endif /* __cplusplus ? */
/*--------------------------------------------------------------------------*/

#endif /* GUCEFINPUT_H ? */
