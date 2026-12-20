/*
 *  assetpluginGODOT_TestApp: Test application for the Godot plugin of the asset converter (assetpluginGODOT)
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEFBEHAVETREE_H
#include "gucefBEHAVETREE.h"
#define GUCEFBEHAVETREE_H
#endif /* GUCEFBEHAVETREE_H ? */

#include "TestGodotBehavior.h"
#include "TestGodotProject.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef GUCEF::map< CORE::CString, CORE::CString > TPartMap;

/** A LimboAI tree of a file */
const char* const TaskTree =
    "[gd_resource type=\"BehaviorTree\" load_steps=9 format=3 uid=\"uid://b0000000000001\"]\n"
    "\n"
    "[ext_resource type=\"Script\" path=\"res://tasks/walk.gd\" id=\"1_walk\"]\n"
    "[ext_resource type=\"Script\" path=\"res://tasks/is_near.gd\" id=\"2_near\"]\n"
    "[ext_resource type=\"BehaviorTree\" path=\"res://small.tres\" id=\"3_tree\"]\n"
    "\n"
    "[sub_resource type=\"BlackboardPlan\" id=\"BlackboardPlan_0\"]\n"
    "var/speed/name = &\"speed\"\n"
    "var/speed/type = 3\n"
    "var/speed/value = 400.0\n"
    "var/speed/hint = 1\n"
    "var/alarm/name = &\"alarm\"\n"
    "var/alarm/type = 1\n"
    "var/alarm/value = false\n"
    "var/count/name = &\"count\"\n"
    "var/count/type = 2\n"
    "var/count/value = 1\n"
    "var/pause/name = &\"pause\"\n"
    "var/pause/type = 3\n"
    "var/pause/value = 0.5\n"
    "var/goal/name = &\"goal\"\n"
    "var/goal/type = 5\n"
    "var/goal/value = Vector2(3, 4)\n"
    "\n"
    "[sub_resource type=\"BBVariant\" id=\"BBVariant_1\"]\n"
    "type = 3\n"
    "saved_value = 50.0\n"
    "\n"
    "[sub_resource type=\"BBVariant\" id=\"BBVariant_2\"]\n"
    "value_source = 1\n"
    "variable = &\"speed\"\n"
    "type = 3\n"
    "\n"
    "[sub_resource type=\"BBNode\" id=\"BBNode_3\"]\n"
    "saved_value = NodePath(\"Arm/Hand\")\n"
    "resource_name = \"Hand\"\n"
    "\n"
    "[sub_resource type=\"BBVariant\" id=\"BBVariant_4\"]\n"
    "type = 2\n"
    "saved_value = 2\n"
    "\n"
    "[sub_resource type=\"BTComment\" id=\"BTComment_5\"]\n"
    "custom_name = \"First look, then walk\"\n"
    "\n"
    "[sub_resource type=\"BTWait\" id=\"BTWait_6\"]\n"
    "duration = 0.25\n"
    "\n"
    "[sub_resource type=\"BTSetVar\" id=\"BTSetVar_7\"]\n"
    "variable = &\"speed\"\n"
    "value = SubResource(\"BBVariant_1\")\n"
    "\n"
    "[sub_resource type=\"BTSetVar\" id=\"BTSetVar_8\"]\n"
    "variable = &\"count\"\n"
    "operation = 2\n"
    "value = SubResource(\"BBVariant_4\")\n"
    "\n"
    "[sub_resource type=\"BTCheckVar\" id=\"BTCheckVar_9\"]\n"
    "variable = &\"speed\"\n"
    "check_type = 3\n"
    "value = SubResource(\"BBVariant_1\")\n"
    "\n"
    "[sub_resource type=\"BTCheckTrigger\" id=\"BTCheckTrigger_10\"]\n"
    "variable = &\"alarm\"\n"
    "\n"
    "[sub_resource type=\"BTAction\" id=\"BTAction_11\"]\n"
    "script = ExtResource(\"1_walk\")\n"
    "target_var = &\"goal\"\n"
    "speed = SubResource(\"BBVariant_2\")\n"
    "hand = SubResource(\"BBNode_3\")\n"
    "side = 4\n"
    "\n"
    "[sub_resource type=\"BTCondition\" id=\"BTCondition_12\"]\n"
    "script = ExtResource(\"2_near\")\n"
    "distance = 20.0\n"
    "\n"
    "[sub_resource type=\"BTPlayAnimation\" id=\"BTPlayAnimation_13\"]\n"
    "animation_name = &\"wave\"\n"
    "\n"
    "[sub_resource type=\"BTCooldown\" id=\"BTCooldown_14\"]\n"
    "duration = 6.0\n"
    "trigger_on_failure = true\n"
    "start_cooled = true\n"
    "children = Array[BTTask]([SubResource(\"BTPlayAnimation_13\")])\n"
    "metadata/_weight_ = 2.0\n"
    "\n"
    "[sub_resource type=\"BTTimeLimit\" id=\"BTTimeLimit_15\"]\n"
    "time_limit = 3.0\n"
    "children = Array[BTTask]([SubResource(\"BTAction_11\")])\n"
    "metadata/_weight_ = 4.0\n"
    "\n"
    "[sub_resource type=\"BTProbabilitySelector\" id=\"BTProbabilitySelector_16\"]\n"
    "children = Array[BTTask]([SubResource(\"BTCooldown_14\"), SubResource(\"BTTimeLimit_15\")])\n"
    "abort_on_failure = true\n"
    "\n"
    "[sub_resource type=\"BTFail\" id=\"BTFail_17\"]\n"
    "\n"
    "[sub_resource type=\"BTInvert\" id=\"BTInvert_18\"]\n"
    "children = Array[BTTask]([SubResource(\"BTFail_17\")])\n"
    "\n"
    "[sub_resource type=\"BTRepeat\" id=\"BTRepeat_19\"]\n"
    "times = 3\n"
    "abort_on_failure = true\n"
    "children = Array[BTTask]([SubResource(\"BTInvert_18\")])\n"
    "\n"
    "[sub_resource type=\"BTRandomWait\" id=\"BTRandomWait_20\"]\n"
    "min_duration = 1.0\n"
    "max_duration = 3.0\n"
    "\n"
    "[sub_resource type=\"BTProbability\" id=\"BTProbability_21\"]\n"
    "run_chance = 0.3\n"
    "children = Array[BTTask]([SubResource(\"BTRandomWait_20\")])\n"
    "\n"
    "[sub_resource type=\"BTRepeatUntilSuccess\" id=\"BTRepeatUntilSuccess_22\"]\n"
    "children = Array[BTTask]([SubResource(\"BTProbability_21\")])\n"
    "\n"
    "[sub_resource type=\"BTRunLimit\" id=\"BTRunLimit_23\"]\n"
    "run_limit = 2\n"
    "count_policy = 2\n"
    "children = Array[BTTask]([SubResource(\"BTRepeatUntilSuccess_22\")])\n"
    "\n"
    "[sub_resource type=\"BTParallel\" id=\"BTParallel_24\"]\n"
    "num_successes_required = 2\n"
    "num_failures_required = 1\n"
    "repeat = true\n"
    "children = Array[BTTask]([SubResource(\"BTRepeat_19\"), SubResource(\"BTRunLimit_23\")])\n"
    "\n"
    "[sub_resource type=\"BTSubtree\" id=\"BTSubtree_25\"]\n"
    "subtree = ExtResource(\"3_tree\")\n"
    "\n"
    "[sub_resource type=\"BTDynamicSelector\" id=\"BTDynamicSelector_26\"]\n"
    "children = Array[BTTask]([SubResource(\"BTCondition_12\"), SubResource(\"BTSubtree_25\")])\n"
    "\n"
    "[sub_resource type=\"BTConsolePrint\" id=\"BTConsolePrint_27\"]\n"
    "text = \"ready\"\n"
    "\n"
    "[sub_resource type=\"BTDelay\" id=\"BTDelay_28\"]\n"
    "seconds = 0.5\n"
    "children = Array[BTTask]([SubResource(\"BTConsolePrint_27\")])\n"
    "\n"
    "[sub_resource type=\"BTAwaitAnimation\" id=\"BTAwaitAnimation_29\"]\n"
    "max_time = 1.0\n"
    "\n"
    "[sub_resource type=\"BTAlwaysFail\" id=\"BTAlwaysFail_30\"]\n"
    "children = Array[BTTask]([SubResource(\"BTAwaitAnimation_29\")])\n"
    "\n"
    "[sub_resource type=\"BTRandomSequence\" id=\"BTRandomSequence_31\"]\n"
    "children = Array[BTTask]([SubResource(\"BTDelay_28\"), SubResource(\"BTAlwaysFail_30\")])\n"
    "\n"
    "[sub_resource type=\"BTWaitTicks\" id=\"BTWaitTicks_32\"]\n"
    "num_ticks = 4\n"
    "\n"
    "[sub_resource type=\"BTNewScope\" id=\"BTNewScope_33\"]\n"
    "children = Array[BTTask]([SubResource(\"BTWaitTicks_32\")])\n"
    "\n"
    "[sub_resource type=\"BTAlwaysSucceed\" id=\"BTAlwaysSucceed_34\"]\n"
    "children = Array[BTTask]([SubResource(\"BTNewScope_33\")])\n"
    "\n"
    "[sub_resource type=\"BTForEach\" id=\"BTForEach_35\"]\n"
    "array_var = &\"list\"\n"
    "save_var = &\"item\"\n"
    "children = Array[BTTask]([SubResource(\"BTAlwaysSucceed_34\")])\n"
    "\n"
    "[sub_resource type=\"BTSequence\" id=\"BTSequence_36\"]\n"
    "custom_name = \"Main loop\"\n"
    "children = Array[BTTask]([SubResource(\"BTComment_5\"), SubResource(\"BTWait_6\"), SubResource(\"BTSetVar_7\"), SubResource(\"BTSetVar_8\"), SubResour"
    "ce(\"BTCheckVar_9\"), SubResource(\"BTCheckTrigger_10\"), SubResource(\"BTProbabilitySelector_16\"), SubResource(\"BTParallel_24\"), SubResource(\"BTD"
    "ynamicSelector_26\"), SubResource(\"BTRandomSequence_31\"), SubResource(\"BTForEach_35\")])\n"
    "\n"
    "[resource]\n"
    "description = \"Walks and waits\"\n"
    "blackboard_plan = SubResource(\"BlackboardPlan_0\")\n"
    "root_task = SubResource(\"BTSequence_36\")\n";

/** A LimboAI tree that counts to five */
const char* const SmallTree =
    "[gd_resource type=\"BehaviorTree\" load_steps=6 format=3 uid=\"uid://b0000000000002\"]\n"
    "\n"
    "[sub_resource type=\"BlackboardPlan\" id=\"Plan_1\"]\n"
    "var/count/name = &\"count\"\n"
    "var/count/type = 2\n"
    "var/count/value = 1\n"
    "\n"
    "[sub_resource type=\"BBVariant\" id=\"BBVariant_1\"]\n"
    "type = 2\n"
    "saved_value = 2\n"
    "\n"
    "[sub_resource type=\"BBVariant\" id=\"BBVariant_2\"]\n"
    "type = 2\n"
    "saved_value = 5\n"
    "\n"
    "[sub_resource type=\"BTSetVar\" id=\"BTSetVar_1\"]\n"
    "variable = &\"count\"\n"
    "operation = 1\n"
    "value = SubResource(\"BBVariant_1\")\n"
    "\n"
    "[sub_resource type=\"BTCheckVar\" id=\"BTCheckVar_1\"]\n"
    "variable = &\"count\"\n"
    "check_type = 4\n"
    "value = SubResource(\"BBVariant_2\")\n"
    "\n"
    "[sub_resource type=\"BTWait\" id=\"BTWait_1\"]\n"
    "duration = 1.0\n"
    "\n"
    "[sub_resource type=\"BTSequence\" id=\"BTSequence_1\"]\n"
    "children = [SubResource(\"BTSetVar_1\"), SubResource(\"BTCheckVar_1\"), SubResource(\"BTWait_1\")]\n"
    "\n"
    "[resource]\n"
    "blackboard_plan = SubResource(\"Plan_1\")\n"
    "root_task = SubResource(\"BTSequence_1\")\n";

/** A scene with a tree inside it and a player of a tree of a file */
const char* const PlayerScene =
    "[gd_scene load_steps=5 format=3 uid=\"uid://b0000000000003\"]\n"
    "\n"
    "[ext_resource type=\"BehaviorTree\" path=\"res://small.tres\" id=\"1_tree\"]\n"
    "\n"
    "[sub_resource type=\"BTWait\" id=\"BTWait_1\"]\n"
    "duration = 2.0\n"
    "\n"
    "[sub_resource type=\"BehaviorTree\" id=\"BehaviorTree_1\"]\n"
    "root_task = SubResource(\"BTWait_1\")\n"
    "\n"
    "[sub_resource type=\"BlackboardPlan\" id=\"BlackboardPlan_1\"]\n"
    "var/count/name = &\"count\"\n"
    "var/count/type = 2\n"
    "var/count/value = 9\n"
    "\n"
    "[node name=\"Agent\" type=\"Node3D\"]\n"
    "\n"
    "[node name=\"Brain\" type=\"BTPlayer\" parent=\".\"]\n"
    "behavior_tree = SubResource(\"BehaviorTree_1\")\n"
    "\n"
    "[node name=\"Shared\" type=\"BTPlayer\" parent=\".\"]\n"
    "behavior_tree = ExtResource(\"1_tree\")\n"
    "blackboard_plan = SubResource(\"BlackboardPlan_1\")\n";

/** A task of a project */
const char* const WalkScript =
    "@tool\n"
    "extends BTAction\n"
    "## Walks to the goal of the agent.\n"
    "\n"
    "enum Side { LEFT, RIGHT = 4 }\n"
    "\n"
    "const TOLERANCE := 30.0\n"
    "\n"
    "## The variable that holds the goal\n"
    "@export var target_var: StringName = &\"goal\"\n"
    "## Metres per second\n"
    "@export_range(0.5, 10.0, 0.5) var pace: float = 1.5\n"
    "@export var side: Side = Side.RIGHT\n"
    "@export_enum(\"Slow\", \"Fast:5\") var gait: int = 5\n"
    "var _hidden := 3\n"
    "\n"
    "func _tick(_delta: float) -> Status:\n"
    "\treturn SUCCESS\n";

/** A condition of a project */
const char* const NearScript =
    "class_name IsNear\n"
    "extends BTCondition\n"
    "\n"
    "@export var distance := 10.0\n";

/** A Beehave tree */
const char* const NodeScene =
    "[gd_scene load_steps=19 format=3 uid=\"uid://b0000000000004\"]\n"
    "\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/beehave_tree.gd\" id=\"s0\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/composites/sequence.gd\" id=\"s1\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/composites/selector_random.gd\" id=\"s2\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/composites/simple_parallel.gd\" id=\"s3\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/decorators/repeater.gd\" id=\"s4\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/decorators/cooldown.gd\" id=\"s5\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/decorators/limiter.gd\" id=\"s6\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/leaves/blackboard_compare.gd\" id=\"s7\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/leaves/blackboard_set.gd\" id=\"s8\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/composites/selector_reactive.gd\" id=\"s9\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/decorators/until_fail.gd\" id=\"s10\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/decorators/time_limiter.gd\" id=\"s11\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/leaves/blackboard_has.gd\" id=\"s12\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/composites/sequence_star.gd\" id=\"s13\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/decorators/inverter.gd\" id=\"s14\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/blackboard.gd\" id=\"bb\"]\n"
    "[ext_resource type=\"Script\" path=\"res://leaves/act.gd\" id=\"act\"]\n"
    "[ext_resource type=\"Script\" path=\"res://leaves/ask.gd\" id=\"ask\"]\n"
    "[ext_resource type=\"PackedScene\" path=\"res://branch.tscn\" id=\"branch\"]\n"
    "\n"
    "[node name=\"Pawn\" type=\"Node3D\"]\n"
    "\n"
    "[node name=\"Memory\" type=\"Node\" parent=\".\"]\n"
    "script = ExtResource(\"bb\")\n"
    "blackboard = {\n"
    "\"alarm\": false,\n"
    "\"energy\": 40.0\n"
    "}\n"
    "\n"
    "[node name=\"Brain\" type=\"Node\" parent=\".\"]\n"
    "script = ExtResource(\"s0\")\n"
    "tick_rate = 3\n"
    "blackboard = NodePath(\"../Memory\")\n"
    "\n"
    "[node name=\"Main\" type=\"Node\" parent=\"Brain\"]\n"
    "script = ExtResource(\"s9\")\n"
    "editor_description = \"Danger first\"\n"
    "\n"
    "[node name=\"Late\" type=\"Node\" parent=\"Brain/Main\"]\n"
    "script = ExtResource(\"s1\")\n"
    "\n"
    "[node name=\"Compare\" type=\"Node\" parent=\"Brain/Main/Late\"]\n"
    "script = ExtResource(\"s7\")\n"
    "left_operand = \"get_value(\\\"energy\\\")\"\n"
    "operator = 5\n"
    "right_operand = \"20\"\n"
    "\n"
    "[node name=\"Set\" type=\"Node\" parent=\"Brain/Main/Late\"]\n"
    "script = ExtResource(\"s8\")\n"
    "key = \"\\\"alarm\\\"\"\n"
    "value = \"true\"\n"
    "\n"
    "[node name=\"Ask\" type=\"Node\" parent=\"Brain/Main/Late\"]\n"
    "script = ExtResource(\"ask\")\n"
    "limit = 7\n"
    "\n"
    "[node name=\"Early\" type=\"Node\" parent=\"Brain/Main\" index=\"0\"]\n"
    "script = ExtResource(\"s5\")\n"
    "wait_time = 2.5\n"
    "\n"
    "[node name=\"Twice\" type=\"Node\" parent=\"Brain/Main/Early\"]\n"
    "script = ExtResource(\"s4\")\n"
    "repetitions = 2\n"
    "\n"
    "[node name=\"Act\" type=\"Node\" parent=\"Brain/Main/Early/Twice\"]\n"
    "script = ExtResource(\"act\")\n"
    "power = 2.0\n"
    "\n"
    "[node name=\"Dice\" type=\"Node\" parent=\"Brain/Main\"]\n"
    "script = ExtResource(\"s2\")\n"
    "use_weights = true\n"
    "Weights/One = 3\n"
    "Weights/Two = 1\n"
    "random_seed = 12\n"
    "\n"
    "[node name=\"One\" type=\"Node\" parent=\"Brain/Main/Dice\"]\n"
    "script = ExtResource(\"act\")\n"
    "power = 1.0\n"
    "\n"
    "[node name=\"Two\" type=\"Node\" parent=\"Brain/Main/Dice\"]\n"
    "script = ExtResource(\"s6\")\n"
    "max_count = 5\n"
    "\n"
    "[node name=\"Act\" type=\"Node\" parent=\"Brain/Main/Dice/Two\"]\n"
    "script = ExtResource(\"act\")\n"
    "\n"
    "[node name=\"Both\" type=\"Node\" parent=\"Brain/Main\"]\n"
    "script = ExtResource(\"s3\")\n"
    "secondary_node_repeat_count = 2\n"
    "delay_mode = true\n"
    "\n"
    "[node name=\"Has\" type=\"Node\" parent=\"Brain/Main/Both\"]\n"
    "script = ExtResource(\"s14\")\n"
    "\n"
    "[node name=\"HasAlarm\" type=\"Node\" parent=\"Brain/Main/Both/Has\"]\n"
    "script = ExtResource(\"s12\")\n"
    "key = \"\\\"alarm\\\"\"\n"
    "\n"
    "[node name=\"Limit\" type=\"Node\" parent=\"Brain/Main/Both\"]\n"
    "script = ExtResource(\"s11\")\n"
    "wait_time = 4.0\n"
    "\n"
    "[node name=\"Act\" type=\"Node\" parent=\"Brain/Main/Both/Limit\"]\n"
    "script = ExtResource(\"act\")\n"
    "\n"
    "[node name=\"Branch\" parent=\"Brain/Main\" instance=ExtResource(\"branch\")]\n"
    "\n"
    "[node name=\"Leaf\" parent=\"Brain/Main/Branch\" index=\"0\"]\n"
    "power = 9.0\n";

/** A branch that the Beehave tree instances */
const char* const BranchScene =
    "[gd_scene load_steps=3 format=3 uid=\"uid://b0000000000005\"]\n"
    "\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/composites/sequence_star.gd\" id=\"1\"]\n"
    "[ext_resource type=\"Script\" path=\"res://addons/beehave/nodes/decorators/until_fail.gd\" id=\"2\"]\n"
    "[ext_resource type=\"Script\" path=\"res://leaves/act.gd\" id=\"3\"]\n"
    "\n"
    "[node name=\"Steps\" type=\"Node\"]\n"
    "script = ExtResource(\"1\")\n"
    "\n"
    "[node name=\"Leaf\" type=\"Node\" parent=\".\"]\n"
    "script = ExtResource(\"3\")\n"
    "power = 5.0\n"
    "\n"
    "[node name=\"Until\" type=\"Node\" parent=\".\"]\n"
    "script = ExtResource(\"2\")\n"
    "\n"
    "[node name=\"Last\" type=\"Node\" parent=\"Until\"]\n"
    "script = ExtResource(\"3\")\n";

/** An action of a project */
const char* const ActScript =
    "@tool\n"
    "class_name Act\n"
    "extends ActionLeaf\n"
    "\n"
    "## How strong it is\n"
    "@export var power: float = 1.0\n";

/** A question of a project */
const char* const AskScript =
    "extends ConditionLeaf\n"
    "\n"
    "@export var limit: int = 3\n";

/*-------------------------------------------------------------------------*/

/** Puts the texts of the map behind each other */
CORE::CString
JoinParts( const TPartMap& parts )
{GUCEF_TRACE;

    CORE::CString text;
    for ( TPartMap::const_iterator i = parts.begin(); i != parts.end(); ++i )
        text += ( text.IsNULLOrEmpty() ? "" : " " ) + (*i).first + "=" + (*i).second;
    return text;
}

/*-------------------------------------------------------------------------*/

/** The attributes and members of a node on one line, sorted by name: "a=1 list=(x=1; x=2) member=(b=2)" */
CORE::CString
ToLine( const CORE::CDataNode& node, const CORE::CString& skippedMember )
{GUCEF_TRACE;

    TPartMap parts;
    for ( UInt32 a=0; a<node.GetAttCount(); ++a )
    {
        const CORE::CVariant& value = node.GetAttribute( a )->second;
        parts[ node.GetAttribute( a )->first ] = value.IsFloat() ? CORE::FloatToString( value.AsFloat32() ) : value.AsString();
    }
    for ( const CORE::CDataNode* member = node.GetFirstChild(); GUCEF_NULL != member; member = member->GetNext() )
    {
        if ( member->GetName() == skippedMember )
            continue;
        CORE::CString text;
        if ( GUCEF_DATATYPE_ARRAY != member->GetNodeType() )
            text = ToLine( *member, CORE::CString::Empty );
        else
            for ( const CORE::CDataNode* item = member->GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
                text += ( text.IsNULLOrEmpty() ? "" : "; " ) + ( 0 == item->GetAttCount() && !item->HasChildren() ? item->GetValue().AsString() : ToLine( *item, CORE::CString::Empty ) );
        parts[ member->GetName() ] = "(" + text + ")";
    }
    return JoinParts( parts );
}

/*-------------------------------------------------------------------------*/

/** A line for each node of a tree, the children in their order below their parent with two spaces more */
void
AddOutline( const CORE::CDataNode& node, const CORE::CString& indent, CORE::CString& text )
{GUCEF_TRACE;

    text += indent + ToLine( node, "children" ) + "\n";
    const CORE::CDataNode* children = node.FindChild( "children" );
    for ( const CORE::CDataNode* child = GUCEF_NULL == children ? GUCEF_NULL : children->GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
        AddOutline( *child, indent + "  ", text );
}

/*-------------------------------------------------------------------------*/

/** The objects of the scene as text: a tree as an outline, every other document as one line. A tree has to load and to be valid */
CORE::CString
Describe( const CAssetScene& scene )
{GUCEF_TRACE;

    CORE::CString text;
    for ( size_t o=0; o<scene.dataObjects.size(); ++o )
    {
        const CAssetDataObject& object = scene.dataObjects[ o ];
        text += object.kind + " " + object.name + "\n";
        if ( CAssetDataObject::KindBehaviorTree != object.kind )
        {
            text += ToLine( object.payload, CORE::CString::Empty ) + "\n";
            continue;
        }
        BEHAVETREE::CBehaviorTreeDefinition tree;
        CORE::CString problem;
        if ( !tree.LoadConfig( object.payload ) || !tree.Validate( problem ) )
            text += "the tree is not valid: " + problem + "\n";
        const CORE::CDataNode* root = object.payload.FindChild( "root" );
        if ( GUCEF_NULL != root )
            AddOutline( *root, "", text );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
IsSame( const CORE::CString& actual, const CORE::CString& expected )
{GUCEF_TRACE;

    if ( actual == expected )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The import differs, it gave:\n" << actual );
    return false;
}

/*-------------------------------------------------------------------------*/

/** An object that never moves: the trees that run here do not ask for it */
class CStandingAgent : public BEHAVETREE::CIBehaveAgent
{
    public:

    virtual bool MoveTo( const BEHAVETREE::CBehaveMoveRequest& request, BEHAVETREE::CBehaveMoveHandle& handle ) GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual BEHAVETREE::TBehaveMoveStatus GetMoveStatus( const BEHAVETREE::CBehaveMoveHandle& handle ) const GUCEF_VIRTUAL_OVERRIDE { return BEHAVETREE::BEHAVEMOVESTATUS_IDLE; }

    virtual void AbortMove( const BEHAVETREE::CBehaveMoveHandle& handle ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual bool GetLocation( MATH::TFloat32Vector3D& location ) const GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual bool GetLocationOf( const UInt64 objectId, MATH::TFloat32Vector3D& location ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
};

/*-------------------------------------------------------------------------*/

/** Imports one file of the project of the tests */
bool
ImportFile( const CORE::CString& path, const bool isBehaviorRead, CAssetScene& scene, CConversionReport& report )
{GUCEF_TRACE;

    MakeWorkFolder( "behavior" );
    bool isWritten = WriteWorkText( "behavior/project.godot", "config_version=5\n" );
    isWritten = WriteWorkText( "behavior/main.tres", TaskTree ) && isWritten;
    isWritten = WriteWorkText( "behavior/small.tres", SmallTree ) && isWritten;
    isWritten = WriteWorkText( "behavior/agent.tscn", PlayerScene ) && isWritten;
    isWritten = WriteWorkText( "behavior/tasks/walk.gd", WalkScript ) && isWritten;
    isWritten = WriteWorkText( "behavior/tasks/is_near.gd", NearScript ) && isWritten;
    isWritten = WriteWorkText( "behavior/pawn.tscn", NodeScene ) && isWritten;
    isWritten = WriteWorkText( "behavior/branch.tscn", BranchScene ) && isWritten;
    isWritten = WriteWorkText( "behavior/leaves/act.gd", ActScript ) && isWritten;
    isWritten = WriteWorkText( "behavior/leaves/ask.gd", AskScript ) && isWritten;
    scene.settings = CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT );
    scene.settings.AddChild( "godot" )->SetAttribute( "importBehaviorTrees", isBehaviorRead );
    report.SelectAsset( path );
    return isWritten && ImportGodot( "work/behavior", path, scene, report );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGodotBehaviorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginGODOT.Behavior" );

    GUCEF_TESTFW_TESTCASE( "LimboAI: composites, decorators, weights, variables, a tree of another file, comments and the properties of the scripts" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "main.tres", true, scene, report ) );
        ASSERT_TRUE( IsSame( Describe( scene ),
            "behaviorTree main\n"
            "name=Main loop type=sequence\n"
            "  name=Wait parameters=(waitTime=0.250000) type=wait\n"
            "  class=gucef.setValue name=SetVar parameters=(key=speed value=50.000000) type=external\n"
            "  class=gucef.addToNumber name=SetVar parameters=(amount=-2.000000 key=count) type=external\n"
            "  class=gucef.finish decorators=(name=CheckVar parameters=(floatValue=50.000000 key=speed operation=greater) type=blackboard) name=CheckVar parameters"
            "=(result=succeeded) type=external\n"
            "  class=gucef.setValue decorators=(name=CheckTrigger parameters=(intValue=1 key=alarm operation=equal) type=blackboard) name=CheckTrigger parameters=("
            "key=alarm value=false) type=external\n"
            "  name=ProbabilitySelector parameters=(attempts=1 childOrder=weighted) type=selector\n"
            "    class=BTPlayAnimation decorators=(name=Cooldown parameters=(onSuccessOnly=false seconds=6.000000 startCooled=true startOnAbort=false) type=cooldow"
            "n) name=PlayAnimation parameters=(animation_name=wave) type=external weight=2.000000\n"
            "    class=walk decorators=(name=TimeLimit parameters=(seconds=3.000000) type=timeLimit) name=walk parameters=(baseType=BTAction hand=Arm/Hand script=t"
            "asks/walk.gd side=4 speedKey=speed target_var=goal) type=external weight=4.000000\n"
            "  name=Parallel parameters=(failureCount=1 repeat=true successCount=2) type=parallel\n"
            "    class=gucef.finish decorators=(name=Repeat parameters=(count=3 stopOnFailure=true) type=repeat; name=Invert type=invert) name=Fail parameters=(res"
            "ult=failed) type=external\n"
            "    decorators=(name=RunLimit parameters=(count=2.000000 counts=all) type=runLimit; name=RepeatUntilSuccess parameters=(count=0 stopOnSuccess=true) ty"
            "pe=repeat) name=RandomWait type=sequence\n"
            "      decorators=(name=Probability parameters=(probability=0.300000) type=chance) name=RandomWait parameters=(randomDeviation=1.000000 waitTime=2.0000"
            "00) type=wait\n"
            "  name=DynamicSelector parameters=(reactive=true) type=selector\n"
            "    class=gucef.finish decorators=(class=IsNear name=IsNear parameters=(baseType=BTCondition distance=20.000000 script=tasks/is_near.gd) type=external"
            ") name=IsNear parameters=(result=succeeded) type=external\n"
            "    name=Subtree parameters=(tree=small) type=runBehavior\n"
            "  name=RandomSequence parameters=(childOrder=random) type=sequence\n"
            "    name=Delay type=sequence\n"
            "      name=Delay wait parameters=(waitTime=0.500000) type=wait\n"
            "      class=gucef.log name=ConsolePrint parameters=(text=ready) type=external\n"
            "    class=BTAwaitAnimation decorators=(name=AlwaysFail parameters=(result=failed) type=forceResult) name=AwaitAnimation parameters=(max_time=1.000000)"
            " type=external\n"
            "  class=BTForEach name=ForEach parameters=(array_var=list save_var=item) type=externalComposite\n"
            "    class=BTWaitTicks decorators=(name=AlwaysSucceed parameters=(result=succeeded) type=forceResult) name=WaitTicks parameters=(num_ticks=4) type=exte"
            "rnal\n"
            "blackboard main\n"
            "format=gupbb keys=(initialValue=400.000000 name=speed type=float; initialValue=false name=alarm type=bool; initialValue=1 name=count type=int; initial"
            "Value=0.500000 name=pause type=float; initialValue=3.000000,4.000000,0 name=goal type=vector) name=main version=1\n"
            "behaviorTreeView main\n"
            "format=gupbtview notes=(text=Walks and waits; name=Main loop path=0 text=First look, then walk type=sequence) placement=default tree=main version=1\n"
            "behaviorTypes main\n"
            "format=gupbtypes name=main types=(class=IsNear origin=tasks/is_near.gd properties=(default=10.0 name=distance sourceType=float type=float) role=decora"
            "tor title=IsNear type=external; class=walk help=Walks to the goal of the agent. origin=tasks/walk.gd properties=(default=goal help=The variable that h"
            "olds the goal name=target_var sourceType=StringName type=key; default=1.5 help=Metres per second maximum=10.0 minimum=0.5 name=pace sourceType=float t"
            "ype=float; choiceValues=(0; 4) choices=(LEFT; RIGHT) default=4 name=side sourceType=Side type=choice; choiceValues=(0; 5) choices=(Slow; Fast) default"
            "=5 name=gait sourceType=int type=choice) role=task title=walk type=external) version=1\n" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "Class walk: 1 objects" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "Class BTForEach: 1 objects" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LimboAI: a tree inside a scene, and the variables that a player sets for a tree of a file" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "agent.tscn", true, scene, report ) );
        ASSERT_TRUE( IsSame( Describe( scene ),
            "behaviorTree agent.Brain\n"
            "name=Wait parameters=(waitTime=2.000000) type=wait\n"
            "blackboard agent.Shared\n"
            "format=gupbb keys=(initialValue=9 name=count type=int) name=agent.Shared version=1\n" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "runs the behavior tree res://small.tres" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LimboAI: an imported tree runs with the built-in tasks, its variables start with their values" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "small.tres", true, scene, report ) );
        ASSERT_TRUE( 2 == scene.dataObjects.size() );
        if ( 2 == scene.dataObjects.size() )
        {
            BEHAVETREE::TBehaviorTreeDefinitionNoLockPtr tree( GUCEF_NEW BEHAVETREE::CBehaviorTreeDefinition() );
            BEHAVETREE::CBlackboardDefinition keys;
            ASSERT_TRUE( tree->LoadConfig( scene.dataObjects[ 0 ].payload ) );
            ASSERT_TRUE( keys.LoadConfig( scene.dataObjects[ 1 ].payload ) );
            BEHAVETREE::CBlackboard blackboard( keys );
            BEHAVETREE::CBehaveTaskRegistry tasks;
            CStandingAgent agent;
            BEHAVETREE::CBehaviorTreeInstance instance( tree, blackboard, agent, tasks, GUCEF_NULL, 1 );
            Int32 count = 0;
            ASSERT_TRUE( blackboard.GetInt( "count", count ) && 1 == count );
            // 1 + 2 is less than five: the sequence stops before it waits
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_FAILED == instance.Update( 0.1f ) );
            ASSERT_TRUE( blackboard.GetInt( "count", count ) && 3 == count );
            // five reaches the limit: it waits a second
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.1f ) );
            ASSERT_TRUE( blackboard.GetInt( "count", count ) && 5 == count );
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_RUNNING == instance.Update( 0.5f ) );
            ASSERT_TRUE( BEHAVETREE::BEHAVENODESTATUS_SUCCEEDED == instance.Update( 0.6f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Beehave: the order of the nodes with an index, an instanced branch with a changed value, expressions, weights, a simple parallel and the blackboard node" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "pawn.tscn", true, scene, report ) );
        ASSERT_TRUE( IsSame( Describe( scene ),
            "behaviorTree pawn.Brain\n"
            "name=Main parameters=(reactive=true) type=selector\n"
            "  class=Act decorators=(name=Early parameters=(seconds=2.500000 startOnAbort=false) type=cooldown; name=Twice parameters=(count=2 stopOnFailure=true) "
            "type=repeat) name=Act parameters=(baseType=ActionLeaf power=2.000000 script=leaves/act.gd) type=external\n"
            "  name=Late type=sequence\n"
            "    class=gucef.finish decorators=(name=Compare parameters=(floatValue=20.000000 key=energy operation=lessOrEqual) type=blackboard) name=Compare param"
            "eters=(result=succeeded) type=external\n"
            "    class=gucef.setValue name=Set parameters=(key=alarm value=true) type=external\n"
            "    class=gucef.finish decorators=(class=ask name=Ask parameters=(baseType=ConditionLeaf limit=7 script=leaves/ask.gd) type=external) name=Ask paramet"
            "ers=(result=succeeded) type=external\n"
            "  name=Dice parameters=(childOrder=weighted) type=selector\n"
            "    class=Act name=One parameters=(baseType=ActionLeaf power=1.000000 script=leaves/act.gd) type=external weight=3.000000\n"
            "    class=LimiterDecorator name=Two parameters=(max_count=5) type=externalComposite\n"
            "      class=Act name=Act parameters=(baseType=ActionLeaf script=leaves/act.gd) type=external\n"
            "  name=Both parameters=(backgroundRuns=2 finishMode=delayed) type=simpleParallel\n"
            "    decorators=(name=Has type=invert) name=HasAlarm type=sequence\n"
            "      class=gucef.finish decorators=(name=HasAlarm parameters=(key=alarm operation=set) type=blackboard) name=HasAlarm parameters=(result=succeeded) t"
            "ype=external\n"
            "    class=Act decorators=(name=Limit parameters=(seconds=4.000000) type=timeLimit) name=Act parameters=(baseType=ActionLeaf script=leaves/act.gd) type"
            "=external\n"
            "  name=Branch parameters=(resume=true) type=sequence\n"
            "    class=Act name=Leaf parameters=(baseType=ActionLeaf power=9.000000 script=leaves/act.gd) type=external\n"
            "    class=Act decorators=(parameters=(result=succeeded) type=forceResult; name=Until parameters=(count=0 stopOnFailure=true) type=repeat) name=Last pa"
            "rameters=(baseType=ActionLeaf script=leaves/act.gd) type=external\n"
            "blackboard pawn.Brain\n"
            "format=gupbb keys=(initialValue=false name=alarm type=bool; initialValue=40.000000 name=energy type=float) name=pawn.Brain version=1\n"
            "behaviorTreeView pawn.Brain\n"
            "format=gupbtview notes=(name=Main path=0 text=Danger first type=selector) placement=default tree=pawn.Brain version=1\n"
            "behaviorTypes pawn.Brain\n"
            "format=gupbtypes name=pawn.Brain types=(class=Act origin=leaves/act.gd properties=(default=1.0 help=How strong it is name=power sourceType=float type="
            "float) role=task title=Act type=external; class=ask origin=leaves/ask.gd properties=(default=3 name=limit sourceType=int type=int) role=decorator titl"
            "e=ask type=external) version=1\n" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "Class Act: 6 objects" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "Class LimiterDecorator: 1 objects" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: without behavior trees the scenes have none" )
    try
    {
        CAssetScene scene, player;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "pawn.tscn", false, scene, report ) );
        ASSERT_TRUE( scene.dataObjects.empty() );
        ASSERT_TRUE( ImportFile( "agent.tscn", false, player, report ) );
        ASSERT_TRUE( player.dataObjects.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
