/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CMuscleTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CMuscleTable::FormatName = "muscletable";
const char* const CMuscleTable::HumanoidId = "humanoid.muscles";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SBuiltInMuscle
{
    const char* name;
    const char* curve;          /**< empty when the curve has the name of the muscle */
    const char* role;
    CMuscleTable::TAxis axis;
    Float32 minDegrees;
    Float32 maxDegrees;
    Float32 sign;
    UInt32 dof;
    Float32 referenceDegrees;
    bool fixedAxes;
};

class CBuiltInBodyPart
{
    public:

    const char* role;
    const char* aimRole;        /**< empty for none */
    const char* massRole;       /**< empty for the joint itself */
    Float32 mass;
    Float32 position[ 3 ];
};

/*
 *  The muscles of a humanoid in muscle space: the 95 muscles of the humanoid representation of a common engine, with
 *  their default ranges. Axes, signs and reference angles are measured on clips that exist both in muscle space and as
 *  bone rotations of the same characters. Not covered by that: the eyes and the jaw, whose axes and signs follow the
 *  names of the muscles.
 */
const SBuiltInMuscle HumanoidMuscles[] =
{
    { "Spine Front-Back", "", "Spine", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2, 0.0f, false },
    { "Spine Left-Right", "", "Spine", CMuscleTable::AXIS_SIDE, -40.0f, 40.0f, -1.0f, 1, 0.0f, false },
    { "Spine Twist Left-Right", "", "Spine", CMuscleTable::AXIS_TWIST, -40.0f, 40.0f, -1.0f, 0, 0.0f, false },
    { "Chest Front-Back", "", "Chest", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2, 0.0f, false },
    { "Chest Left-Right", "", "Chest", CMuscleTable::AXIS_SIDE, -40.0f, 40.0f, -1.0f, 1, 0.0f, false },
    { "Chest Twist Left-Right", "", "Chest", CMuscleTable::AXIS_TWIST, -40.0f, 40.0f, -1.0f, 0, 0.0f, false },
    { "UpperChest Front-Back", "", "UpperChest", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, -1.0f, 2, 0.0f, false },
    { "UpperChest Left-Right", "", "UpperChest", CMuscleTable::AXIS_SIDE, -20.0f, 20.0f, -1.0f, 1, 0.0f, false },
    { "UpperChest Twist Left-Right", "", "UpperChest", CMuscleTable::AXIS_TWIST, -20.0f, 20.0f, -1.0f, 0, 0.0f, false },
    { "Neck Nod Down-Up", "", "Neck", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2, 0.0f, false },
    { "Neck Tilt Left-Right", "", "Neck", CMuscleTable::AXIS_SIDE, -40.0f, 40.0f, -1.0f, 1, 0.0f, false },
    { "Neck Turn Left-Right", "", "Neck", CMuscleTable::AXIS_TWIST, -40.0f, 40.0f, -1.0f, 0, 0.0f, false },
    { "Head Nod Down-Up", "", "Head", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2, 0.0f, false },
    { "Head Tilt Left-Right", "", "Head", CMuscleTable::AXIS_SIDE, -40.0f, 40.0f, -1.0f, 1, 0.0f, false },
    { "Head Turn Left-Right", "", "Head", CMuscleTable::AXIS_TWIST, -40.0f, 40.0f, -1.0f, 0, 0.0f, false },
    { "Left Eye Down-Up", "", "LeftEye", CMuscleTable::AXIS_FRONTBACK, -10.0f, 15.0f, 1.0f, 2, 0.0f, false },
    { "Left Eye In-Out", "", "LeftEye", CMuscleTable::AXIS_SIDE, -20.0f, 20.0f, -1.0f, 1, 0.0f, false },
    { "Right Eye Down-Up", "", "RightEye", CMuscleTable::AXIS_FRONTBACK, -10.0f, 15.0f, 1.0f, 2, 0.0f, false },
    { "Right Eye In-Out", "", "RightEye", CMuscleTable::AXIS_SIDE, -20.0f, 20.0f, 1.0f, 1, 0.0f, false },
    { "Jaw Close", "", "Jaw", CMuscleTable::AXIS_FRONTBACK, -10.0f, 10.0f, 1.0f, 2, 0.0f, false },
    { "Jaw Left-Right", "", "Jaw", CMuscleTable::AXIS_SIDE, -10.0f, 10.0f, 1.0f, 1, 0.0f, false },
    { "Left Upper Leg Front-Back", "", "LeftUpperLeg", CMuscleTable::AXIS_FRONTBACK, -90.0f, 50.0f, -1.0f, 2, 30.0f, false },
    { "Left Upper Leg In-Out", "", "LeftUpperLeg", CMuscleTable::AXIS_SIDE, -60.0f, 60.0f, -1.0f, 1, 0.0f, false },
    { "Left Upper Leg Twist In-Out", "", "LeftUpperLeg", CMuscleTable::AXIS_TWIST, -60.0f, 60.0f, -1.0f, 0, 0.0f, false },
    { "Left Lower Leg Stretch", "", "LeftLowerLeg", CMuscleTable::AXIS_FRONTBACK, -80.0f, 80.0f, 1.0f, 2, 80.0f, false },
    { "Left Lower Leg Twist In-Out", "", "LeftLowerLeg", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, -1.0f, 0, 0.0f, false },
    { "Left Foot Up-Down", "", "LeftFoot", CMuscleTable::AXIS_FRONTBACK, -50.0f, 50.0f, -1.0f, 2, 0.0f, true },
    { "Left Foot Twist In-Out", "", "LeftFoot", CMuscleTable::AXIS_TWIST, -30.0f, 30.0f, 1.0f, 0, 0.0f, true },
    { "Left Toes Up-Down", "", "LeftToes", CMuscleTable::AXIS_FRONTBACK, -50.0f, 50.0f, -1.0f, 2, 0.0f, false },
    { "Right Upper Leg Front-Back", "", "RightUpperLeg", CMuscleTable::AXIS_FRONTBACK, -90.0f, 50.0f, -1.0f, 2, 30.0f, false },
    { "Right Upper Leg In-Out", "", "RightUpperLeg", CMuscleTable::AXIS_SIDE, -60.0f, 60.0f, 1.0f, 1, 0.0f, false },
    { "Right Upper Leg Twist In-Out", "", "RightUpperLeg", CMuscleTable::AXIS_TWIST, -60.0f, 60.0f, 1.0f, 0, 0.0f, false },
    { "Right Lower Leg Stretch", "", "RightLowerLeg", CMuscleTable::AXIS_FRONTBACK, -80.0f, 80.0f, 1.0f, 2, 80.0f, false },
    { "Right Lower Leg Twist In-Out", "", "RightLowerLeg", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, 1.0f, 0, 0.0f, false },
    { "Right Foot Up-Down", "", "RightFoot", CMuscleTable::AXIS_FRONTBACK, -50.0f, 50.0f, -1.0f, 2, 0.0f, true },
    { "Right Foot Twist In-Out", "", "RightFoot", CMuscleTable::AXIS_TWIST, -30.0f, 30.0f, -1.0f, 0, 0.0f, true },
    { "Right Toes Up-Down", "", "RightToes", CMuscleTable::AXIS_FRONTBACK, -50.0f, 50.0f, -1.0f, 2, 0.0f, false },
    { "Left Shoulder Down-Up", "", "LeftShoulder", CMuscleTable::AXIS_SIDE, -15.0f, 30.0f, -1.0f, 1, 0.0f, false },
    { "Left Shoulder Front-Back", "", "LeftShoulder", CMuscleTable::AXIS_FRONTBACK, -15.0f, 15.0f, -1.0f, 2, 0.0f, false },
    { "Left Arm Down-Up", "", "LeftUpperArm", CMuscleTable::AXIS_SIDE, -60.0f, 100.0f, -1.0f, 1, 40.0f, false },
    { "Left Arm Front-Back", "", "LeftUpperArm", CMuscleTable::AXIS_FRONTBACK, -100.0f, 100.0f, -1.0f, 2, 30.0f, false },
    { "Left Arm Twist In-Out", "", "LeftUpperArm", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, -1.0f, 0, 0.0f, false },
    { "Left Forearm Stretch", "", "LeftLowerArm", CMuscleTable::AXIS_FRONTBACK, -80.0f, 80.0f, -1.0f, 2, 80.0f, false },
    { "Left Forearm Twist In-Out", "", "LeftLowerArm", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, -1.0f, 0, 0.0f, false },
    { "Left Hand Down-Up", "", "LeftHand", CMuscleTable::AXIS_SIDE, -80.0f, 80.0f, -1.0f, 1, 0.0f, false },
    { "Left Hand In-Out", "", "LeftHand", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2, 0.0f, false },
    { "Right Shoulder Down-Up", "", "RightShoulder", CMuscleTable::AXIS_SIDE, -15.0f, 30.0f, 1.0f, 1, 0.0f, false },
    { "Right Shoulder Front-Back", "", "RightShoulder", CMuscleTable::AXIS_FRONTBACK, -15.0f, 15.0f, -1.0f, 2, 0.0f, false },
    { "Right Arm Down-Up", "", "RightUpperArm", CMuscleTable::AXIS_SIDE, -60.0f, 100.0f, 1.0f, 1, 40.0f, false },
    { "Right Arm Front-Back", "", "RightUpperArm", CMuscleTable::AXIS_FRONTBACK, -100.0f, 100.0f, -1.0f, 2, 30.0f, false },
    { "Right Arm Twist In-Out", "", "RightUpperArm", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, 1.0f, 0, 0.0f, false },
    { "Right Forearm Stretch", "", "RightLowerArm", CMuscleTable::AXIS_FRONTBACK, -80.0f, 80.0f, -1.0f, 2, 80.0f, false },
    { "Right Forearm Twist In-Out", "", "RightLowerArm", CMuscleTable::AXIS_TWIST, -90.0f, 90.0f, 1.0f, 0, 0.0f, false },
    { "Right Hand Down-Up", "", "RightHand", CMuscleTable::AXIS_SIDE, -80.0f, 80.0f, 1.0f, 1, 0.0f, false },
    { "Right Hand In-Out", "", "RightHand", CMuscleTable::AXIS_FRONTBACK, -40.0f, 40.0f, -1.0f, 2, 0.0f, false },
    { "Left Thumb 1 Stretched", "LeftHand.Thumb.1 Stretched", "LeftThumbProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, 1.0f, 1, -19.5f, true },
    { "Left Thumb Spread", "LeftHand.Thumb.Spread", "LeftThumbProximal", CMuscleTable::AXIS_SIDE, -25.0f, 25.0f, -1.0f, 2, 12.0f, true },
    { "Left Thumb 2 Stretched", "LeftHand.Thumb.2 Stretched", "LeftThumbIntermediate", CMuscleTable::AXIS_FRONTBACK, -40.0f, 35.0f, 1.0f, 1, 22.75f, true },
    { "Left Thumb 3 Stretched", "LeftHand.Thumb.3 Stretched", "LeftThumbDistal", CMuscleTable::AXIS_FRONTBACK, -40.0f, 35.0f, 1.0f, 1, 22.5f, true },
    { "Left Index 1 Stretched", "LeftHand.Index.1 Stretched", "LeftIndexProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, -1.0f, 1, 33.4f, false },
    { "Left Index Spread", "LeftHand.Index.Spread", "LeftIndexProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, 1.0f, 2, -9.5f, false },
    { "Left Index 2 Stretched", "LeftHand.Index.2 Stretched", "LeftIndexIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1, 36.5f, false },
    { "Left Index 3 Stretched", "LeftHand.Index.3 Stretched", "LeftIndexDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1, 36.5f, false },
    { "Left Middle 1 Stretched", "LeftHand.Middle.1 Stretched", "LeftMiddleProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, -1.0f, 1, 33.4f, false },
    { "Left Middle Spread", "LeftHand.Middle.Spread", "LeftMiddleProximal", CMuscleTable::AXIS_FRONTBACK, -7.5f, 7.5f, 1.0f, 2, -4.75f, false },
    { "Left Middle 2 Stretched", "LeftHand.Middle.2 Stretched", "LeftMiddleIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1, 36.5f, false },
    { "Left Middle 3 Stretched", "LeftHand.Middle.3 Stretched", "LeftMiddleDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1, 36.5f, false },
    { "Left Ring 1 Stretched", "LeftHand.Ring.1 Stretched", "LeftRingProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, -1.0f, 1, 33.4f, false },
    { "Left Ring Spread", "LeftHand.Ring.Spread", "LeftRingProximal", CMuscleTable::AXIS_FRONTBACK, -7.5f, 7.5f, -1.0f, 2, -4.75f, false },
    { "Left Ring 2 Stretched", "LeftHand.Ring.2 Stretched", "LeftRingIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1, 36.5f, false },
    { "Left Ring 3 Stretched", "LeftHand.Ring.3 Stretched", "LeftRingDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1, 36.5f, false },
    { "Left Little 1 Stretched", "LeftHand.Little.1 Stretched", "LeftLittleProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, -1.0f, 1, 33.4f, false },
    { "Left Little Spread", "LeftHand.Little.Spread", "LeftLittleProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, -1.0f, 2, -9.0f, false },
    { "Left Little 2 Stretched", "LeftHand.Little.2 Stretched", "LeftLittleIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1, 36.5f, false },
    { "Left Little 3 Stretched", "LeftHand.Little.3 Stretched", "LeftLittleDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, -1.0f, 1, 36.5f, false },
    { "Right Thumb 1 Stretched", "RightHand.Thumb.1 Stretched", "RightThumbProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, 1.0f, 1, -19.5f, true },
    { "Right Thumb Spread", "RightHand.Thumb.Spread", "RightThumbProximal", CMuscleTable::AXIS_SIDE, -25.0f, 25.0f, 1.0f, 2, 12.0f, true },
    { "Right Thumb 2 Stretched", "RightHand.Thumb.2 Stretched", "RightThumbIntermediate", CMuscleTable::AXIS_FRONTBACK, -40.0f, 35.0f, 1.0f, 1, 22.75f, true },
    { "Right Thumb 3 Stretched", "RightHand.Thumb.3 Stretched", "RightThumbDistal", CMuscleTable::AXIS_FRONTBACK, -40.0f, 35.0f, 1.0f, 1, 22.5f, true },
    { "Right Index 1 Stretched", "RightHand.Index.1 Stretched", "RightIndexProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, 1.0f, 1, 33.4f, false },
    { "Right Index Spread", "RightHand.Index.Spread", "RightIndexProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, 1.0f, 2, -9.5f, false },
    { "Right Index 2 Stretched", "RightHand.Index.2 Stretched", "RightIndexIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1, 36.5f, false },
    { "Right Index 3 Stretched", "RightHand.Index.3 Stretched", "RightIndexDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1, 36.5f, false },
    { "Right Middle 1 Stretched", "RightHand.Middle.1 Stretched", "RightMiddleProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, 1.0f, 1, 33.4f, false },
    { "Right Middle Spread", "RightHand.Middle.Spread", "RightMiddleProximal", CMuscleTable::AXIS_FRONTBACK, -7.5f, 7.5f, 1.0f, 2, -4.75f, false },
    { "Right Middle 2 Stretched", "RightHand.Middle.2 Stretched", "RightMiddleIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1, 36.5f, false },
    { "Right Middle 3 Stretched", "RightHand.Middle.3 Stretched", "RightMiddleDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1, 36.5f, false },
    { "Right Ring 1 Stretched", "RightHand.Ring.1 Stretched", "RightRingProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, 1.0f, 1, 33.4f, false },
    { "Right Ring Spread", "RightHand.Ring.Spread", "RightRingProximal", CMuscleTable::AXIS_FRONTBACK, -7.5f, 7.5f, -1.0f, 2, -4.75f, false },
    { "Right Ring 2 Stretched", "RightHand.Ring.2 Stretched", "RightRingIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1, 36.5f, false },
    { "Right Ring 3 Stretched", "RightHand.Ring.3 Stretched", "RightRingDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1, 36.5f, false },
    { "Right Little 1 Stretched", "RightHand.Little.1 Stretched", "RightLittleProximal", CMuscleTable::AXIS_SIDE, -50.0f, 50.0f, 1.0f, 1, 33.4f, false },
    { "Right Little Spread", "RightHand.Little.Spread", "RightLittleProximal", CMuscleTable::AXIS_FRONTBACK, -20.0f, 20.0f, -1.0f, 2, -9.0f, false },
    { "Right Little 2 Stretched", "RightHand.Little.2 Stretched", "RightLittleIntermediate", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1, 36.5f, false },
    { "Right Little 3 Stretched", "RightHand.Little.3 Stretched", "RightLittleDistal", CMuscleTable::AXIS_SIDE, -45.0f, 45.0f, 1.0f, 1, 36.5f, false },
};

/*
 *  The body of the same representation: a figure of common proportions in the T-pose. The masses are those with which
 *  the centre of mass of measured clips keeps its place against the hips of their bone animation.
 */
const CBuiltInBodyPart HumanoidBody[] =
{
    { "Hips", "", "", 12.0f, { 0.0f, 0.95f, 0.0f } },
    { "Spine", "Chest", "Chest", 2.5f, { 0.0f, 1.05f, 0.0f } },
    { "Chest", "UpperChest", "Neck", 24.0f, { 0.0f, 1.17f, 0.0f } },
    { "UpperChest", "Neck", "", 0.0f, { 0.0f, 1.3f, 0.0f } },
    { "Neck", "Head", "Head", 1.0f, { 0.0f, 1.48f, 0.0f } },
    { "Head", "", "", 4.0f, { 0.0f, 1.58f, 0.0f } },
    { "LeftShoulder", "LeftUpperArm", "LeftUpperArm", 0.5f, { 0.04f, 1.44f, 0.0f } },
    { "LeftUpperArm", "LeftLowerArm", "LeftLowerArm", 2.0f, { 0.18f, 1.44f, 0.0f } },
    { "LeftLowerArm", "LeftHand", "LeftHand", 1.5f, { 0.46f, 1.44f, 0.0f } },
    { "LeftHand", "", "", 0.5f, { 0.72f, 1.44f, 0.0f } },
    { "LeftUpperLeg", "LeftLowerLeg", "LeftLowerLeg", 10.0f, { 0.09f, 0.91f, 0.0f } },
    { "LeftLowerLeg", "LeftFoot", "LeftFoot", 4.0f, { 0.09f, 0.5f, 0.0f } },
    { "LeftFoot", "LeftToes", "LeftToes", 0.8f, { 0.09f, 0.09f, 0.0f } },
    { "LeftToes", "", "", 0.2f, { 0.09f, 0.02f, 0.13f } },
    { "RightShoulder", "RightUpperArm", "RightUpperArm", 0.5f, { -0.04f, 1.44f, 0.0f } },
    { "RightUpperArm", "RightLowerArm", "RightLowerArm", 2.0f, { -0.18f, 1.44f, 0.0f } },
    { "RightLowerArm", "RightHand", "RightHand", 1.5f, { -0.46f, 1.44f, 0.0f } },
    { "RightHand", "", "", 0.5f, { -0.72f, 1.44f, 0.0f } },
    { "RightUpperLeg", "RightLowerLeg", "RightLowerLeg", 10.0f, { -0.09f, 0.91f, 0.0f } },
    { "RightLowerLeg", "RightFoot", "RightFoot", 4.0f, { -0.09f, 0.5f, 0.0f } },
    { "RightFoot", "RightToes", "RightToes", 0.8f, { -0.09f, 0.09f, 0.0f } },
    { "RightToes", "", "", 0.2f, { -0.09f, 0.02f, 0.13f } },
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMuscleTable::SMuscle::SMuscle( void )
    : name()
    , curveName()
    , role()
    , axis( AXIS_TWIST )
    , minDegrees( 0.0f )
    , maxDegrees( 0.0f )
    , centerDegrees( 0.0f )
    , sign( 1.0f )
    , dof( 0 )
    , referenceDegrees( 0.0f )
    , fixedAxes( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CMuscleTable::SMuscle::GetAngle( Float32 value ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return centerDegrees + ( value < 0.0f ? -value * minDegrees : value * maxDegrees );
}

/*-------------------------------------------------------------------------*/

CMuscleTable::CMuscleTable( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_profileId()
    , m_muscles()
    , m_index()
    , m_bodyParts()
    , m_rootPositionCurve( "RootT" )
    , m_rootRotationCurve( "RootQ" )
    , m_referenceRootPosition( 0.0f, 1.0f, 0.0f )
    , m_mirrorX( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMuscleTable::~CMuscleTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::Clear( void )
{GUCEF_TRACE;

    *this = CMuscleTable();
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetId( const CORE::CString& id )
{GUCEF_TRACE;

    m_id = id;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetProfileId( const CORE::CString& profileId )
{GUCEF_TRACE;

    m_profileId = profileId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetProfileId( void ) const
{GUCEF_TRACE;

    return m_profileId;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::AddMuscle( const SMuscle& muscle )
{GUCEF_TRACE;

    if ( muscle.name.IsNULLOrEmpty() || muscle.role.IsNULLOrEmpty() || muscle.axis >= AXIS_COUNT || muscle.dof > 2 ||
         !( 1.0f == muscle.sign || -1.0f == muscle.sign ) )
        return false;
    if ( m_index.find( muscle.name ) != m_index.end() )
        return false;
    if ( !muscle.curveName.IsNULLOrEmpty() && muscle.curveName != muscle.name && m_index.find( muscle.curveName ) != m_index.end() )
        return false;
    const UInt32 index = (UInt32) m_muscles.size();
    m_muscles.push_back( muscle );
    m_index[ muscle.name ] = index;
    if ( !muscle.curveName.IsNULLOrEmpty() )
        m_index[ muscle.curveName ] = index;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMuscleTable::GetMuscleCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_muscles.size();
}

/*-------------------------------------------------------------------------*/

const CMuscleTable::SMuscle&
CMuscleTable::GetMuscle( UInt32 index ) const
{GUCEF_TRACE;

    return m_muscles[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::SetLimits( UInt32 index, Float32 minDegrees, Float32 maxDegrees, Float32 centerDegrees )
{GUCEF_TRACE;

    if ( index >= m_muscles.size() )
        return false;
    m_muscles[ index ].minDegrees = minDegrees;
    m_muscles[ index ].maxDegrees = maxDegrees;
    m_muscles[ index ].centerDegrees = centerDegrees;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::AddBodyPart( const CMuscleBodyPart& part )
{GUCEF_TRACE;

    if ( part.GetRole().IsNULLOrEmpty() || !( part.GetMass() >= 0.0f ) )
        return false;
    for ( size_t i=0; i<m_bodyParts.size(); ++i )
        if ( m_bodyParts[ i ].GetRole() == part.GetRole() )
            return false;
    m_bodyParts.push_back( part );
    return true;
}

/*-------------------------------------------------------------------------*/

const CMuscleTable::TBodyPartVector&
CMuscleTable::GetBodyParts( void ) const
{GUCEF_TRACE;

    return m_bodyParts;
}

/*-------------------------------------------------------------------------*/

Int32
CMuscleTable::FindMuscle( const CORE::CString& name ) const
{GUCEF_TRACE;

    TIndexMap::const_iterator i = m_index.find( name );
    return i != m_index.end() ? (Int32) (*i).second : -1;
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetRootCurves( const CORE::CString& positionCurve, const CORE::CString& rotationCurve )
{GUCEF_TRACE;

    m_rootPositionCurve = positionCurve;
    m_rootRotationCurve = rotationCurve;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetRootPositionCurve( void ) const
{GUCEF_TRACE;

    return m_rootPositionCurve;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetRootRotationCurve( void ) const
{GUCEF_TRACE;

    return m_rootRotationCurve;
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetReferenceRootPosition( const MATH::TFloat32Vector3D& position )
{GUCEF_TRACE;

    m_referenceRootPosition = position;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CMuscleTable::GetReferenceRootPosition( void ) const
{GUCEF_TRACE;

    return m_referenceRootPosition;
}

/*-------------------------------------------------------------------------*/

void
CMuscleTable::SetMirrorX( bool mirrorX )
{GUCEF_TRACE;

    m_mirrorX = mirrorX;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::GetMirrorX( void ) const
{GUCEF_TRACE;

    return m_mirrorX;
}

/*-------------------------------------------------------------------------*/

const char*
CMuscleTable::AxisToString( TAxis axis )
{GUCEF_TRACE;

    switch ( axis )
    {
        case AXIS_FRONTBACK: return "frontBack";
        case AXIS_SIDE: return "side";
        default: return "twist";
    }
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::StringToAxis( const CORE::CString& text, TAxis& axis )
{GUCEF_TRACE;

    if ( "twist" == text )
        axis = AXIS_TWIST;
    else
    if ( "frontBack" == text )
        axis = AXIS_FRONTBACK;
    else
    if ( "side" == text )
        axis = AXIS_SIDE;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::CreateBuiltIn( const CORE::CString& id, CMuscleTable& table )
{GUCEF_TRACE;

    table.Clear();
    if ( HumanoidId != id )
        return false;
    table.m_id = HumanoidId;
    table.m_profileId = "humanoid";
    table.m_mirrorX = true;
    for ( size_t i=0; i<sizeof( HumanoidMuscles ) / sizeof( HumanoidMuscles[ 0 ] ); ++i )
    {
        const SBuiltInMuscle& entry = HumanoidMuscles[ i ];
        SMuscle muscle;
        muscle.name = entry.name;
        muscle.curveName = entry.curve;
        muscle.role = entry.role;
        muscle.axis = entry.axis;
        muscle.minDegrees = entry.minDegrees;
        muscle.maxDegrees = entry.maxDegrees;
        muscle.sign = entry.sign;
        muscle.dof = entry.dof;
        muscle.referenceDegrees = entry.referenceDegrees;
        muscle.fixedAxes = entry.fixedAxes;
        if ( !table.AddMuscle( muscle ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MuscleTable: The compiled-in muscle \"" << muscle.name << "\" is refused" );
            table.Clear();
            return false;
        }
    }
    for ( size_t i=0; i<sizeof( HumanoidBody ) / sizeof( HumanoidBody[ 0 ] ); ++i )
    {
        const CBuiltInBodyPart& entry = HumanoidBody[ i ];
        CMuscleBodyPart part;
        part.SetRole( entry.role );
        part.SetAimRole( entry.aimRole );
        part.SetMassRole( entry.massRole );
        part.SetMass( entry.mass );
        part.SetPosition( MATH::TFloat32Vector3D( entry.position[ 0 ], entry.position[ 1 ], entry.position[ 2 ] ) );
        if ( !table.AddBodyPart( part ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MuscleTable: The compiled-in body part \"" << part.GetRole() << "\" is refused" );
            table.Clear();
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::Serialize( CORE::CDataNode& domRootNode                            ,
                         const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               ||
         !domRootNode.SetAttribute( "id", m_id )                             ||
         !domRootNode.SetAttribute( "profile", m_profileId )                 ||
         !domRootNode.SetAttribute( "mirrorX", m_mirrorX ) )
        return false;
    CORE::CDataNode* root = domRootNode.AddChild( "root", GUCEF_DATATYPE_OBJECT );
    const Float32 reference[ 3 ] = { m_referenceRootPosition.x, m_referenceRootPosition.y, m_referenceRootPosition.z };
    if ( GUCEF_NULL == root                                             ||
         !root->SetAttribute( "position", m_rootPositionCurve )         ||
         !root->SetAttribute( "rotation", m_rootRotationCurve )         ||
         !WriteFloat32ArrayMember( *root, "referencePosition", reference, 3 ) )
        return false;
    CORE::CDataNode* muscles = domRootNode.AddChild( "muscles", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == muscles )
        return false;
    for ( size_t i=0; i<m_muscles.size(); ++i )
    {
        const SMuscle& muscle = m_muscles[ i ];
        CORE::CDataNode* node = muscles->AddChild( "muscle", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !node->SetAttribute( "name", muscle.name ) )
            return false;
        if ( !muscle.curveName.IsNULLOrEmpty() && muscle.curveName != muscle.name && !node->SetAttribute( "curve", muscle.curveName ) )
            return false;
        if ( !node->SetAttribute( "role", muscle.role )                                  ||
             !node->SetAttribute( "axis", CORE::CString( AxisToString( muscle.axis ) ) ) ||
             !node->SetAttribute( "min", muscle.minDegrees )                             ||
             !node->SetAttribute( "max", muscle.maxDegrees ) )
            return false;
        if ( 0.0f != muscle.centerDegrees && !node->SetAttribute( "center", muscle.centerDegrees ) )
            return false;
        if ( !node->SetAttribute( "sign", muscle.sign ) || !node->SetAttribute( "dof", muscle.dof ) )
            return false;
        if ( 0.0f != muscle.referenceDegrees && !node->SetAttribute( "reference", muscle.referenceDegrees ) )
            return false;
        if ( muscle.fixedAxes && !node->SetAttribute( "fixedAxes", true ) )
            return false;
    }
    if ( m_bodyParts.empty() )
        return true;
    CORE::CDataNode* body = domRootNode.AddChild( "body", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == body )
        return false;
    for ( size_t i=0; i<m_bodyParts.size(); ++i )
    {
        const CMuscleBodyPart& part = m_bodyParts[ i ];
        const Float32 position[ 3 ] = { part.GetPosition().x, part.GetPosition().y, part.GetPosition().z };
        CORE::CDataNode* node = body->AddChild( "part", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !node->SetAttribute( "role", part.GetRole() ) || !node->SetAttribute( "mass", part.GetMass() ) )
            return false;
        if ( !part.GetAimRole().IsNULLOrEmpty() && !node->SetAttribute( "aim", part.GetAimRole() ) )
            return false;
        if ( !part.GetMassRole().IsNULLOrEmpty() && !node->SetAttribute( "massTo", part.GetMassRole() ) )
            return false;
        if ( !WriteFloat32ArrayMember( *node, "position", position, 3 ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMuscleTable::Deserialize( const CORE::CDataNode& domRootNode                      ,
                           const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;
    CMuscleTable parsed;
    parsed.m_id = ReadStringMember( domRootNode, "id" );
    parsed.m_profileId = ReadStringMember( domRootNode, "profile" );
    parsed.m_mirrorX = domRootNode.GetAttributeValueOrChildValueByName( "mirrorX" ).AsBool( false, true );
    if ( parsed.m_id.IsNULLOrEmpty() || parsed.m_profileId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleTable: The table has no id or names no profile" );
        return false;
    }
    const CORE::CDataNode* root = domRootNode.FindChild( "root" );
    if ( GUCEF_NULL != root )
    {
        const CORE::CString position = ReadStringMember( *root, "position" );
        const CORE::CString rotation = ReadStringMember( *root, "rotation" );
        if ( !position.IsNULLOrEmpty() )
            parsed.m_rootPositionCurve = position;
        if ( !rotation.IsNULLOrEmpty() )
            parsed.m_rootRotationCurve = rotation;
        const CORE::CDataNode* reference = root->FindChild( "referencePosition" );
        Float32 values[ 3 ] = { 0.0f, 1.0f, 0.0f };
        if ( GUCEF_NULL != reference && !ReadFloat32Array( *reference, values, 3 ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleTable: \"" << parsed.m_id << "\": the reference position is not three numbers" );
            return false;
        }
        parsed.m_referenceRootPosition = MATH::TFloat32Vector3D( values[ 0 ], values[ 1 ], values[ 2 ] );
    }
    const CORE::CDataNode* muscles = domRootNode.FindChild( "muscles" );
    if ( GUCEF_NULL != muscles )
    {
        CORE::CDataNode::const_iterator i = muscles->ConstBegin();
        while ( i != muscles->ConstEnd() )
        {
            const CORE::CDataNode& node = *(*i);
            SMuscle muscle;
            muscle.name = ReadStringMember( node, "name" );
            muscle.curveName = ReadStringMember( node, "curve" );
            muscle.role = ReadStringMember( node, "role" );
            const bool axisKnown = StringToAxis( ReadStringMember( node, "axis" ), muscle.axis );
            muscle.minDegrees = node.GetAttributeValueOrChildValueByName( "min" ).AsFloat32( 0.0f, true );
            muscle.maxDegrees = node.GetAttributeValueOrChildValueByName( "max" ).AsFloat32( 0.0f, true );
            muscle.centerDegrees = node.GetAttributeValueOrChildValueByName( "center" ).AsFloat32( 0.0f, true );
            muscle.sign = node.GetAttributeValueOrChildValueByName( "sign" ).AsFloat32( 1.0f, true );
            muscle.dof = node.GetAttributeValueOrChildValueByName( "dof" ).AsUInt32( 0, true );
            muscle.referenceDegrees = node.GetAttributeValueOrChildValueByName( "reference" ).AsFloat32( 0.0f, true );
            muscle.fixedAxes = node.GetAttributeValueOrChildValueByName( "fixedAxes" ).AsBool( false, true );
            if ( !axisKnown || !parsed.AddMuscle( muscle ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleTable: \"" << parsed.m_id << "\": the muscle \"" << muscle.name << "\" is malformed or a duplicate" );
                return false;
            }
            ++i;
        }
    }
    const CORE::CDataNode* body = domRootNode.FindChild( "body" );
    if ( GUCEF_NULL != body )
    {
        for ( CORE::CDataNode::const_iterator i = body->ConstBegin(); i != body->ConstEnd(); ++i )
        {
            const CORE::CDataNode& node = *(*i);
            CMuscleBodyPart part;
            part.SetRole( ReadStringMember( node, "role" ) );
            part.SetAimRole( ReadStringMember( node, "aim" ) );
            part.SetMassRole( ReadStringMember( node, "massTo" ) );
            part.SetMass( node.GetAttributeValueOrChildValueByName( "mass" ).AsFloat32( 0.0f, true ) );
            const CORE::CDataNode* position = node.FindChild( "position" );
            Float32 values[ 3 ] = { 0.0f, 0.0f, 0.0f };
            const bool placed = GUCEF_NULL != position && ReadFloat32Array( *position, values, 3 );
            part.SetPosition( MATH::TFloat32Vector3D( values[ 0 ], values[ 1 ], values[ 2 ] ) );
            if ( !placed || !parsed.AddBodyPart( part ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MuscleTable: \"" << parsed.m_id << "\": the body part \"" << part.GetRole() << "\" is malformed or a duplicate" );
                return false;
            }
        }
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CMuscleTable::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CMuscleTable( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMuscleTable::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CMuscleTable";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
