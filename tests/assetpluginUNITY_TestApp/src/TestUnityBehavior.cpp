/*
 *  assetpluginUNITY_TestApp: Test application for the Unity plugin of the asset converter (assetpluginUNITY)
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

#include "assetpluginUNITY_CUnityImporter.h"
#include "TestUnityBehavior.h"
#include "TestUnitySupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNITY;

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

/** A graph of the Unity Behavior package with a second graph and its authoring data */
const char* const GraphAsset =
    "%YAML 1.1\n"
    "%TAG !u! tag:unity3d.com,2011:\n"
    "--- !u!114 &11400000\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: 5c02bb70996b49eba31d0c206e28da24, type: 3}\n"
    "  m_Name: Patrol\n"
    "  m_EditorClassIdentifier: Unity.Behavior::Unity.Behavior.BehaviorGraph\n"
    "  Graphs:\n"
    "  - rid: 101\n"
    "  - rid: 100\n"
    "  RootGraph:\n"
    "    rid: 100\n"
    "  references:\n"
    "    version: 2\n"
    "    RefIds:\n"
    "    - rid: 100\n"
    "      type: {class: BehaviorGraphModule, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        Root:\n"
    "          rid: 1\n"
    "        BlackboardReference:\n"
    "          rid: 90\n"
    "        BlackboardGroupReferences: []\n"
    "    - rid: 101\n"
    "      type: {class: BehaviorGraphModule, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        Root:\n"
    "          rid: 60\n"
    "        BlackboardReference:\n"
    "          rid: -2\n"
    "        BlackboardGroupReferences: []\n"
    "    - rid: 90\n"
    "      type: {class: BlackboardReference, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        m_Blackboard:\n"
    "          rid: 91\n"
    "    - rid: 91\n"
    "      type: {class: Blackboard, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        m_Variables:\n"
    "        - rid: 92\n"
    "        - rid: 93\n"
    "        - rid: 94\n"
    "        - rid: 95\n"
    "    - rid: 92\n"
    "      type: {class: 'BlackboardVariable`1[[UnityEngine.GameObject, UnityEngine.CoreModule]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 1\n"
    "          m_Value1: 1\n"
    "        Name: Self\n"
    "        m_Value: {fileID: 0}\n"
    "    - rid: 93\n"
    "      type: {class: 'BlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 2\n"
    "          m_Value1: 2\n"
    "        Name: Health\n"
    "        m_Value: 80\n"
    "    - rid: 94\n"
    "      type: {class: 'SharedBlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 3\n"
    "          m_Value1: 3\n"
    "        Name: Pause\n"
    "        m_Value: 1.5\n"
    "    - rid: 95\n"
    "      type: {class: 'BlackboardVariable`1[[UnityEngine.Vector3, UnityEngine.CoreModule]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 4\n"
    "          m_Value1: 4\n"
    "        Name: Home\n"
    "        m_Value: {x: 1, y: 2, z: 3}\n"
    "    - rid: 1\n"
    "      type: {class: Start, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 1\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Child:\n"
    "          rid: 2\n"
    "        Repeat: 1\n"
    "        AllowMultipleRepeatsPerTick: 0\n"
    "    - rid: 2\n"
    "      type: {class: SequenceComposite, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 2\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Children:\n"
    "        - rid: 3\n"
    "        - rid: 5\n"
    "        - rid: 12\n"
    "        - rid: 18\n"
    "        - rid: 20\n"
    "        - rid: 24\n"
    "        - rid: 28\n"
    "    - rid: 3\n"
    "      type: {class: CooldownModifier, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 3\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Child:\n"
    "          rid: 4\n"
    "        Duration:\n"
    "          rid: 70\n"
    "    - rid: 4\n"
    "      type: {class: WaitAction, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 4\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        SecondsToWait:\n"
    "          rid: 94\n"
    "    - rid: 5\n"
    "      type: {class: TimeOutModifier, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 5\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Child:\n"
    "          rid: 6\n"
    "        Duration:\n"
    "          rid: 71\n"
    "    - rid: 6\n"
    "      type: {class: SelectorComposite, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 6\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Children:\n"
    "        - rid: 7\n"
    "        - rid: 9\n"
    "    - rid: 7\n"
    "      type: {class: ConditionalGuardAction, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 7\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Conditions:\n"
    "        - rid: 8\n"
    "        m_RequiresAllConditions: 1\n"
    "    - rid: 8\n"
    "      type: {class: VariableComparisonCondition, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 8\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Variable:\n"
    "          rid: 93\n"
    "        Operator:\n"
    "          rid: 72\n"
    "        ComparisonValue:\n"
    "          rid: 73\n"
    "    - rid: 9\n"
    "      type: {class: HideAction, ns: \"\", asm: Assembly-CSharp}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 9\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Agent:\n"
    "          rid: 92\n"
    "        Speed:\n"
    "          rid: 74\n"
    "        Place:\n"
    "          rid: 95\n"
    "    - rid: 12\n"
    "      type: {class: BranchingConditionComposite, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 12\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Children:\n"
    "        - rid: 14\n"
    "        - rid: 13\n"
    "        m_Conditions:\n"
    "        - rid: 15\n"
    "        m_RequiresAllConditions: 0\n"
    "        True:\n"
    "          rid: 13\n"
    "        False:\n"
    "          rid: 14\n"
    "    - rid: 13\n"
    "      type: {class: LogMessageToConsoleAction, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 13\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Message:\n"
    "          rid: 75\n"
    "    - rid: 14\n"
    "      type: {class: RunSubgraph, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 14\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Subgraph:\n"
    "          rid: 101\n"
    "    - rid: 15\n"
    "      type: {class: IsAlarmedCondition, ns: Sample.Tests, asm: Assembly-CSharp}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 15\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "    - rid: 18\n"
    "      type: {class: SetVariableValueAction, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 18\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Variable:\n"
    "          rid: 93\n"
    "        Value:\n"
    "          rid: 76\n"
    "    - rid: 20\n"
    "      type: {class: ParallelAnyComposite, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 20\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Children:\n"
    "        - rid: 21\n"
    "        - rid: 22\n"
    "    - rid: 21\n"
    "      type: {class: WaitRangeAction, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 21\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Min:\n"
    "          rid: 77\n"
    "        Max:\n"
    "          rid: 78\n"
    "    - rid: 22\n"
    "      type: {class: RepeatUntilFailModifier, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 22\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Child:\n"
    "          rid: 23\n"
    "        m_AllowMultipleRepeatsPerTick: 0\n"
    "    - rid: 23\n"
    "      type: {class: NavigateToLocationAction, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 23\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Agent:\n"
    "          rid: 92\n"
    "        Location:\n"
    "          rid: 95\n"
    "        DistanceThreshold:\n"
    "          rid: 79\n"
    "    - rid: 24\n"
    "      type: {class: RandomComposite, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 24\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Children:\n"
    "        - rid: 25\n"
    "        - rid: 26\n"
    "    - rid: 25\n"
    "      type: {class: InverterModifier, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 25\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Child:\n"
    "          rid: 27\n"
    "    - rid: 26\n"
    "      type: {class: WaitForThreeComposite, ns: Sample.Tests, asm: Assembly-CSharp}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 26\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Quorum: 2\n"
    "        m_Children:\n"
    "        - rid: 29\n"
    "        - rid: 30\n"
    "    - rid: 27\n"
    "      type: {class: HideAction, ns: \"\", asm: Assembly-CSharp}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 27\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Speed:\n"
    "          rid: 74\n"
    "    - rid: 28\n"
    "      type: {class: AbortModifier, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 28\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Child:\n"
    "          rid: 31\n"
    "        m_Conditions:\n"
    "        - rid: 32\n"
    "        m_RequiresAllConditions: 1\n"
    "    - rid: 29\n"
    "      type: {class: WaitAction, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 29\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        SecondsToWait:\n"
    "          rid: 77\n"
    "    - rid: 30\n"
    "      type: {class: WaitAction, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 30\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        SecondsToWait:\n"
    "          rid: 78\n"
    "    - rid: 31\n"
    "      type: {class: HideAction, ns: \"\", asm: Assembly-CSharp}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 31\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Speed:\n"
    "          rid: 74\n"
    "    - rid: 32\n"
    "      type: {class: IsAlarmedCondition, ns: Sample.Tests, asm: Assembly-CSharp}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 32\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 100\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "    - rid: 60\n"
    "      type: {class: Start, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 60\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 101\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Child:\n"
    "          rid: 61\n"
    "        Repeat: 0\n"
    "    - rid: 61\n"
    "      type: {class: SucceederModifier, ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 61\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 101\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        m_Child:\n"
    "          rid: 62\n"
    "    - rid: 62\n"
    "      type: {class: HideAction, ns: \"\", asm: Assembly-CSharp}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 62\n"
    "          m_Value1: 7\n"
    "        Graph:\n"
    "          rid: 101\n"
    "        m_Parent:\n"
    "          rid: -2\n"
    "        Speed:\n"
    "          rid: 74\n"
    "    - rid: 70\n"
    "      type: {class: 'BlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Value\n"
    "        m_Value: 2.5\n"
    "    - rid: 71\n"
    "      type: {class: 'BlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Value\n"
    "        m_Value: 3\n"
    "    - rid: 73\n"
    "      type: {class: 'BlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Value\n"
    "        m_Value: 20\n"
    "    - rid: 74\n"
    "      type: {class: 'BlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Value\n"
    "        m_Value: 4\n"
    "    - rid: 76\n"
    "      type: {class: 'BlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Value\n"
    "        m_Value: 50\n"
    "    - rid: 77\n"
    "      type: {class: 'BlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Value\n"
    "        m_Value: 1\n"
    "    - rid: 78\n"
    "      type: {class: 'BlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Value\n"
    "        m_Value: 2\n"
    "    - rid: 79\n"
    "      type: {class: 'BlackboardVariable`1[[System.Single, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Value\n"
    "        m_Value: 0.5\n"
    "    - rid: 72\n"
    "      type: {class: 'BlackboardVariable`1[[Unity.Behavior.ConditionOperator, Unity.Behavior]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Operator\n"
    "        m_Value: 3\n"
    "    - rid: 75\n"
    "      type: {class: 'BlackboardVariable`1[[System.String, mscorlib]]', ns: Unity.Behavior, asm: Unity.Behavior}\n"
    "      data:\n"
    "        GUID:\n"
    "          m_Value0: 0\n"
    "          m_Value1: 0\n"
    "        Name: Message\n"
    "        m_Value: All clear\n"
    "--- !u!114 &5\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: bad8f2220607dac4db5082ff333fafb8, type: 3}\n"
    "  m_Name: Patrol\n"
    "  m_EditorClassIdentifier: Unity.Behavior.Authoring::Unity.Behavior.BehaviorAuthoringGraph\n"
    "  m_NodeModelsInfo:\n"
    "  - Name: Hide\n"
    "    Story: The agent hides at a place\n"
    "    RuntimeTypeString: HideAction, Assembly-CSharp\n"
    "    Variables:\n"
    "    - Name: Speed\n"
    "      Type:\n"
    "        m_SerializableType: Unity.Behavior.BlackboardVariable`1[[System.Single, mscorlib]], Unity.Behavior\n"
    "      Tooltip: Metres per second\n"
    "  m_Nodes:\n"
    "  - rid: 200\n"
    "  - rid: 201\n"
    "  - rid: 202\n"
    "  references:\n"
    "    version: 2\n"
    "    RefIds:\n"
    "    - rid: 200\n"
    "      type: {class: CompositeNodeModel, ns: Unity.Behavior.GraphFramework, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 2\n"
    "          m_Value1: 7\n"
    "        Position: {x: 10, y: 120}\n"
    "    - rid: 201\n"
    "      type: {class: ActionNodeModel, ns: Unity.Behavior.GraphFramework, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 9\n"
    "          m_Value1: 7\n"
    "        Position: {x: -300, y: 480}\n"
    "    - rid: 202\n"
    "      type: {class: StickyNoteModel, ns: Unity.Behavior.GraphFramework, asm: Unity.Behavior}\n"
    "      data:\n"
    "        ID:\n"
    "          m_Value0: 300\n"
    "          m_Value1: 7\n"
    "        Position: {x: 500, y: 20}\n"
    "        Text: Keep it calm\n";

/** A Behavior Designer tree in the JSON form */
const char* const TaskAsset =
    "%YAML 1.1\n"
    "%TAG !u! tag:unity3d.com,2011:\n"
    "--- !u!114 &11400000\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: 72ebf4a7b2cb3bd4b9a5fae33ab6a2a5, type: 3}\n"
    "  m_Name: Guard\n"
    "  m_EditorClassIdentifier: \n"
    "  mBehaviorSource:\n"
    "    behaviorName: Behavior\n"
    "    behaviorDescription: A guard\n"
    "    mTaskData:\n"
    "      types: []\n"
    "      parentIndex: \n"
    "      startIndex: \n"
    "      variableStartIndex: \n"
    "      JSONSerialization: '{\"EntryTask\":{\"Type\":\"BehaviorDesigner.Runtime.Tasks.EntryTask\",\"NodeData\":{\"Offset\":\"(400,100)\"},\"ID\":0,\"Nam"
    "e\":\"Entry\",\"Instant\":true},\"RootTask\":{\"Type\":\"BehaviorDesigner.Runtime.Tasks.Selector\",\"NodeData\":{\"Offset\":\"(0,100)\",\"Comment\":"
    "\"Fight before patrol\"},\"ID\":1,\"Name\":\"Choose\",\"Instant\":true,\"AbortTypeabortType\":\"None\",\"Children\":[{\"Type\":\"BehaviorDesigner.Runt"
    "ime.Tasks.Sequence\",\"NodeData\":{\"Offset\":\"(-100,100)\"},\"ID\":2,\"Name\":\"Fight\",\"AbortTypeabortType\":\"LowerPriority\",\"Children\":[{\"Ty"
    "pe\":\"EnemyNear\",\"NodeData\":{\"Offset\":\"(-50,100)\"},\"ID\":3,\"Name\":\"Enemy near\",\"SharedFloatrange\":{\"Type\":\"BehaviorDesigner.Runtime."
    "SharedFloat\",\"Name\":null,\"SinglemValue\":12.5},\"SharedGameObjectfound\":{\"Type\":\"BehaviorDesigner.Runtime.SharedGameObject\",\"Name\":\"Enemy"
    "\",\"IsShared\":true,\"GameObjectmValue\":null}},{\"Type\":\"BehaviorDesigner.Runtime.Tasks.FloatComparison\",\"NodeData\":{\"Offset\":\"(50,100)\"},"
    "\"ID\":4,\"Name\":\"Fit\",\"Operationoperation\":\"GreaterThan\",\"SharedFloatfloat1\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":\"H"
    "ealth\",\"IsShared\":true,\"SinglemValue\":0},\"SharedFloatfloat2\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":null,\"SinglemValue\":"
    "10}},{\"Type\":\"Sample.Strike\",\"NodeData\":{\"Offset\":\"(90,100)\"},\"ID\":5,\"Name\":\"Strike\",\"Int32power\":3}]},{\"Type\":\"BehaviorDesigner."
    "Runtime.Tasks.Repeater\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":6,\"Name\":\"Again\",\"SharedIntcount\":{\"Type\":\"BehaviorDesigner.Runtime.Sha"
    "redInt\",\"Name\":null,\"Int32mValue\":2},\"SharedBoolrepeatForever\":{\"Type\":\"BehaviorDesigner.Runtime.SharedBool\",\"Name\":null,\"BooleanmValue"
    "\":false},\"SharedBoolendOnFailure\":{\"Type\":\"BehaviorDesigner.Runtime.SharedBool\",\"Name\":null,\"BooleanmValue\":true},\"Children\":[{\"Type\":"
    "\"BehaviorDesigner.Runtime.Tasks.RandomSequence\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":7,\"Name\":\"Mixed\",\"AbortTypeabortType\":\"None\","
    "\"Int32seed\":0,\"BooleanuseSeed\":false,\"Children\":[{\"Type\":\"BehaviorDesigner.Runtime.Tasks.Wait\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":"
    "8,\"Name\":\"Rest\",\"SharedFloatwaitTime\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":null,\"SinglemValue\":1},\"SharedBoolrandomWai"
    "t\":{\"Type\":\"BehaviorDesigner.Runtime.SharedBool\",\"Name\":null,\"BooleanmValue\":true},\"SharedFloatrandomWaitMin\":{\"Type\":\"BehaviorDesigner."
    "Runtime.SharedFloat\",\"Name\":null,\"SinglemValue\":1},\"SharedFloatrandomWaitMax\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":null,"
    "\"SinglemValue\":3}},{\"Type\":\"BehaviorDesigner.Runtime.Tasks.Log\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":9,\"Name\":\"Say\",\"SharedStringte"
    "xt\":{\"Type\":\"BehaviorDesigner.Runtime.SharedString\",\"Name\":null,\"StringmValue\":\"on patrol\"},\"SharedBoollogError\":{\"Type\":\"BehaviorDesi"
    "gner.Runtime.SharedBool\",\"Name\":null,\"BooleanmValue\":false}}]}]},{\"Type\":\"BehaviorDesigner.Runtime.Tasks.Wait\",\"NodeData\":{\"Offset\":\"(12"
    "0,100)\"},\"ID\":12,\"Name\":\"Off\",\"Disabled\":true,\"SharedFloatwaitTime\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":null,\"Sing"
    "lemValue\":9}},{\"Type\":\"Sample.Quorum\",\"NodeData\":{\"Offset\":\"(100,100)\"},\"ID\":10,\"Name\":\"Together\",\"Int32needed\":2,\"Children\":[{"
    "\"Type\":\"BehaviorDesigner.Runtime.Tasks.Idle\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":11,\"Name\":\"Stand\"}]}]},\"DetachedTasks\":[{\"Type\":"
    "\"BehaviorDesigner.Runtime.Tasks.Wait\",\"NodeData\":{\"Offset\":\"(900,50)\"},\"ID\":13,\"Name\":\"Spare\",\"SharedFloatwaitTime\":{\"Type\":\"Behavi"
    "orDesigner.Runtime.SharedFloat\",\"Name\":null,\"SinglemValue\":4}}],\"Variables\":[{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":\"Heal"
    "th\",\"IsShared\":true,\"SinglemValue\":75},{\"Type\":\"BehaviorDesigner.Runtime.SharedGameObject\",\"Name\":\"Enemy\",\"IsShared\":true,\"GameObjectm"
    "Value\":0}]}'\n"
    "      fieldSerializationData:\n"
    "        typeName: []\n"
    "        fieldNameHash: \n"
    "        startIndex: \n"
    "        dataPosition: \n"
    "        unityObjects: []\n"
    "        byteData: \n"
    "        byteDataArray: \n"
    "      Version: 1.6.8\n";

/** A Behavior Designer tree in the binary form, the names of the properties as digests */
const char* const BinaryAsset =
    "%YAML 1.1\n"
    "%TAG !u! tag:unity3d.com,2011:\n"
    "--- !u!114 &11400000\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: 72ebf4a7b2cb3bd4b9a5fae33ab6a2a5, type: 3}\n"
    "  m_Name: Bin\n"
    "  m_EditorClassIdentifier: \n"
    "  mBehaviorSource:\n"
    "    behaviorName: Behavior\n"
    "    behaviorDescription: \n"
    "    mTaskData:\n"
    "      types:\n"
    "      - BehaviorDesigner.Runtime.Tasks.EntryTask\n"
    "      - BehaviorDesigner.Runtime.Tasks.Sequence\n"
    "      - BehaviorDesigner.Runtime.Tasks.Wait\n"
    "      - Strike\n"
    "      parentIndex: ffffffff000000000100000001000000\n"
    "      startIndex: 04000000070000000b00000016000000\n"
    "      variableStartIndex: 00000000\n"
    "      JSONSerialization: \n"
    "      fieldSerializationData:\n"
    "        typeName: []\n"
    "        fieldNameHash: 7ae1b0d0ad905f9c72aeef982346e3117d6ed74f587d82e1e0f0d2677d6ed74f587d82e1e0f0d2670a1684897d6ed74f587d82e1e0f0d267f7e957d271cb08a"
    "3a47ab76e1a303be46820bdc7e2016e9815b11c6465c40ee17d6ed74f587d82e1e0f0d267a9e92c9c664210b3\n"
    "        startIndex: 000000000100000002000000030000000400000005000000060000000700000008000000090000000a0000000b0000000c0000000d0000000e0000000f00000010"
    "0000001100000012000000130000001400000015000000160000001700000018000000190000001a000000\n"
    "        dataPosition: 00000000240000002a0000002b0000002f00000033000000380000004000000044000000480000005000000054000000580000005c0000006400000068000000"
    "8c0000008c0000009000000094000000b7000000b7000000b8000000bc000000c2000000ca000000ce000000\n"
    "        unityObjects: []\n"
    "        byteData: \n"
    "        byteDataArray: 4265686176696f7244657369676e65722e52756e74696d652e536861726564466c6f61744865616c7468010000044200000000456e747279000000000000000"
    "0010000004d61696e000000000000c842000000000200000052657374000048c20000c842000000004265686176696f7244657369676e65722e52756e74696d652e536861726564466c6f6"
    "17400002040000000004265686176696f7244657369676e65722e52756e74696d652e536861726564426f6f6c0003000000537472696b65000048420000c84207000000000000000000f03"
    "f\n"
    "      Version: 1.7\n";

/** The same with the older numbers for the names */
const char* const OlderBinaryAsset =
    "%YAML 1.1\n"
    "%TAG !u! tag:unity3d.com,2011:\n"
    "--- !u!114 &11400000\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: 72ebf4a7b2cb3bd4b9a5fae33ab6a2a5, type: 3}\n"
    "  m_Name: Bin\n"
    "  m_EditorClassIdentifier: \n"
    "  mBehaviorSource:\n"
    "    behaviorName: Behavior\n"
    "    behaviorDescription: \n"
    "    mTaskData:\n"
    "      types:\n"
    "      - BehaviorDesigner.Runtime.Tasks.EntryTask\n"
    "      - BehaviorDesigner.Runtime.Tasks.Sequence\n"
    "      - BehaviorDesigner.Runtime.Tasks.Wait\n"
    "      - Strike\n"
    "      parentIndex: ffffffff000000000100000001000000\n"
    "      startIndex: 04000000070000000b00000016000000\n"
    "      variableStartIndex: 00000000\n"
    "      JSONSerialization: \n"
    "      fieldSerializationData:\n"
    "        typeName: []\n"
    "        fieldNameHash: 8b4f6294dc3a5f945706405d6c4d875289773804272a8eb9ce73ae2e89773804272a8eb9ce73ae2ef43c82cd89773804272a8eb9ce73ae2eb9ba5690440ab92"
    "495f5b5242508dee2e74d5513729db7a7c388b4a7f32e533989773804272a8eb9ce73ae2e73f7960aa1b65744\n"
    "        startIndex: 000000000100000002000000030000000400000005000000060000000700000008000000090000000a0000000b0000000c0000000d0000000e0000000f00000010"
    "0000001100000012000000130000001400000015000000160000001700000018000000190000001a000000\n"
    "        dataPosition: 00000000240000002a0000002b0000002f00000033000000380000004000000044000000480000005000000054000000580000005c0000006400000068000000"
    "8c0000008c0000009000000094000000b7000000b7000000b8000000bc000000c2000000ca000000ce000000\n"
    "        unityObjects: []\n"
    "        byteData: \n"
    "        byteDataArray: 4265686176696f7244657369676e65722e52756e74696d652e536861726564466c6f61744865616c7468010000044200000000456e747279000000000000000"
    "0010000004d61696e000000000000c842000000000200000052657374000048c20000c842000000004265686176696f7244657369676e65722e52756e74696d652e536861726564466c6f6"
    "17400002040000000004265686176696f7244657369676e65722e52756e74696d652e536861726564426f6f6c0003000000537472696b65000048420000c84207000000000000000000f03"
    "f\n"
    "      Version: 1.7\n";

/** A NodeCanvas tree */
const char* const CanvasAsset =
    "%YAML 1.1\n"
    "%TAG !u! tag:unity3d.com,2011:\n"
    "--- !u!114 &11400000\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: 14a0f3f5d6c2d6e47a7f5a5b1f1b3f11, type: 3}\n"
    "  m_Name: Canvas\n"
    "  m_EditorClassIdentifier: \n"
    "  _serializedGraph: '{\"version\":3.0,\"type\":\"NodeCanvas.BehaviourTrees.BehaviourTree\",\"nodes\":[{\"_position\":{\"x\":500,\"y\":100},\"dynamic"
    "\":true,\"_comment\":\"Top choice\",\"$type\":\"NodeCanvas.BehaviourTrees.Selector\",\"$id\":\"1\"},{\"_position\":{\"x\":700,\"y\":200},\"isDynamic"
    "\":true,\"_condition\":{\"variable\":{\"_name\":\"Health\"},\"$type\":\"NodeCanvas.Tasks.Conditions.CheckVariable`1[[System.Single, mscorlib]]\"},\"$t"
    "ype\":\"NodeCanvas.BehaviourTrees.ConditionalEvaluator\",\"$id\":\"4\"},{\"_position\":{\"x\":300,\"y\":200},\"$type\":\"NodeCanvas.BehaviourTrees.Seq"
    "uencer\",\"$id\":\"2\"},{\"_position\":{\"x\":250,\"y\":300},\"_action\":{\"waitTime\":{\"_value\":1.5},\"$type\":\"NodeCanvas.Tasks.Actions.Wait\"},"
    "\"$type\":\"NodeCanvas.BehaviourTrees.ActionNode\",\"$id\":\"3\"},{\"_position\":{\"x\":350,\"y\":300},\"_action\":{\"strength\":{\"_name\":\"Health"
    "\"},\"title\":\"big\",\"$type\":\"Sample.Tests.Strike\"},\"$type\":\"NodeCanvas.BehaviourTrees.ActionNode\",\"$id\":\"5\"},{\"_position\":{\"x\":700,"
    "\"y\":300},\"timeout\":{\"_value\":4.0},\"$type\":\"NodeCanvas.BehaviourTrees.Timeout\",\"$id\":\"6\"},{\"_position\":{\"x\":700,\"y\":400},\"_action"
    "\":{\"$type\":\"NodeCanvas.Framework.ActionList\",\"actions\":[{\"log\":{\"_value\":\"hello\"},\"$type\":\"NodeCanvas.Tasks.Actions.DebugLogText\"},{"
    "\"_isDisabled\":true,\"$type\":\"NodeCanvas.Tasks.Actions.Wait\"},{\"valueA\":{\"_name\":\"Health\"},\"Operation\":1,\"valueB\":{\"_value\":5.0},\"$ty"
    "pe\":\"NodeCanvas.Tasks.Actions.SetFloat\"}]},\"$type\":\"NodeCanvas.BehaviourTrees.ActionNode\",\"$id\":\"7\"},{\"_position\":{\"x\":900,\"y\":200},"
    "\"childWeights\":[{\"_value\":3.0},{\"_value\":1.0}],\"$type\":\"NodeCanvas.BehaviourTrees.ProbabilitySelector\",\"$id\":\"8\"},{\"_position\":{\"x\":"
    "850,\"y\":300},\"_action\":{\"waitTime\":{\"_value\":1.0},\"$type\":\"NodeCanvas.Tasks.Actions.Wait\"},\"$type\":\"NodeCanvas.BehaviourTrees.ActionNod"
    "e\",\"$id\":\"9\"},{\"_position\":{\"x\":950,\"y\":300},\"$type\":\"NodeCanvas.BehaviourTrees.Inverter\",\"$id\":\"10\"},{\"_position\":{\"x\":950,\"y"
    "\":400},\"_action\":{\"waitTime\":{\"_value\":2.0},\"$type\":\"NodeCanvas.Tasks.Actions.Wait\"},\"$type\":\"NodeCanvas.BehaviourTrees.ActionNode\",\"$"
    "id\":\"11\"},{\"_position\":{\"x\":50,\"y\":900},\"_action\":{\"waitTime\":{\"_value\":8.0},\"$type\":\"NodeCanvas.Tasks.Actions.Wait\"},\"$type\":\"N"
    "odeCanvas.BehaviourTrees.ActionNode\",\"$id\":\"12\"}],\"connections\":[{\"_sourceNode\":{\"$ref\":\"1\"},\"_targetNode\":{\"$ref\":\"2\"},\"$type\":"
    "\"NodeCanvas.BehaviourTrees.BTConnection\"},{\"_sourceNode\":{\"$ref\":\"2\"},\"_targetNode\":{\"$ref\":\"5\"},\"$type\":\"NodeCanvas.BehaviourTrees.B"
    "TConnection\"},{\"_sourceNode\":{\"$ref\":\"2\"},\"_targetNode\":{\"$ref\":\"3\"},\"$type\":\"NodeCanvas.BehaviourTrees.BTConnection\"},{\"_sourceNode"
    "\":{\"$ref\":\"1\"},\"_targetNode\":{\"$ref\":\"4\"},\"$type\":\"NodeCanvas.BehaviourTrees.BTConnection\"},{\"_sourceNode\":{\"$ref\":\"4\"},\"_target"
    "Node\":{\"$ref\":\"6\"},\"$type\":\"NodeCanvas.BehaviourTrees.BTConnection\"},{\"_sourceNode\":{\"$ref\":\"6\"},\"_targetNode\":{\"$ref\":\"7\"},\"$ty"
    "pe\":\"NodeCanvas.BehaviourTrees.BTConnection\"},{\"_sourceNode\":{\"$ref\":\"1\"},\"_targetNode\":{\"$ref\":\"8\"},\"$type\":\"NodeCanvas.BehaviourTr"
    "ees.BTConnection\"},{\"_sourceNode\":{\"$ref\":\"8\"},\"_targetNode\":{\"$ref\":\"9\"},\"$type\":\"NodeCanvas.BehaviourTrees.BTConnection\"},{\"_sourc"
    "eNode\":{\"$ref\":\"8\"},\"_targetNode\":{\"$ref\":\"10\"},\"$type\":\"NodeCanvas.BehaviourTrees.BTConnection\"},{\"_sourceNode\":{\"$ref\":\"10\"},"
    "\"_targetNode\":{\"$ref\":\"11\"},\"$type\":\"NodeCanvas.BehaviourTrees.BTConnection\"}],\"canvasGroups\":[{\"name\":\"Combat\",\"rect\":{\"serialized"
    "Version\":\"2\",\"x\":200,\"y\":150,\"width\":300,\"height\":250}}],\"localBlackboard\":{\"_variables\":{\"Health\":{\"_value\":60.0,\"_name\":\"Healt"
    "h\",\"_id\":\"a\",\"$type\":\"NodeCanvas.Framework.Variable`1[[System.Single, mscorlib]]\"}}}}'\n"
    "  _objectReferences: []\n";

/** A tree whose nodes are objects of their own */
const char* const NodeAssets =
    "%YAML 1.1\n"
    "%TAG !u! tag:unity3d.com,2011:\n"
    "--- !u!114 &11400000\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000001, type: 3}\n"
    "  m_Name: Nodes\n"
    "  m_EditorClassIdentifier: \n"
    "  rootNode: {fileID: 1}\n"
    "  treeState: 0\n"
    "  nodes:\n"
    "  - {fileID: 1}\n"
    "  - {fileID: 2}\n"
    "  - {fileID: 3}\n"
    "  - {fileID: 4}\n"
    "  - {fileID: 5}\n"
    "  - {fileID: 6}\n"
    "  - {fileID: 7}\n"
    "  - {fileID: 8}\n"
    "  - {fileID: 9}\n"
    "  - {fileID: 10}\n"
    "  blackboard:\n"
    "    alert: 1\n"
    "    label: idle\n"
    "    goal: {x: 1, y: 2, z: 3}\n"
    "--- !u!114 &1\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000002, type: 3}\n"
    "  m_Name: RootNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: 0, y: 0}\n"
    "  child: {fileID: 2}\n"
    "--- !u!114 &2\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000003, type: 3}\n"
    "  m_Name: SequencerNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: 0, y: 150}\n"
    "  description: In order\n"
    "  children:\n"
    "  - {fileID: 4}\n"
    "  - {fileID: 3}\n"
    "  - {fileID: 7}\n"
    "--- !u!114 &3\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000004, type: 3}\n"
    "  m_Name: WaitNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: -100, y: 300}\n"
    "  duration: 2\n"
    "--- !u!114 &4\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000005, type: 3}\n"
    "  m_Name: RepeatNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: 100, y: 300}\n"
    "  child: {fileID: 5}\n"
    "  restartOnSuccess: 1\n"
    "  restartOnFailure: 0\n"
    "  maxRepeats: 3\n"
    "--- !u!114 &5\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000006, type: 3}\n"
    "  m_Name: DebugLogNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: 100, y: 450}\n"
    "  message: here\n"
    "--- !u!114 &7\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000007, type: 3}\n"
    "  m_Name: QuorumNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: 300, y: 300}\n"
    "  needed: 2\n"
    "  children:\n"
    "  - {fileID: 8}\n"
    "  - {fileID: 6}\n"
    "--- !u!114 &8\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000008, type: 3}\n"
    "  m_Name: StrikeNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: 250, y: 450}\n"
    "  power: 4\n"
    "  aim: {x: 0, y: 1, z: 0}\n"
    "--- !u!114 &6\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000009, type: 3}\n"
    "  m_Name: TimeoutNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: 350, y: 450}\n"
    "  duration: 6\n"
    "  child: {fileID: 9}\n"
    "--- !u!114 &9\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000008, type: 3}\n"
    "  m_Name: StrikeNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: 350, y: 600}\n"
    "  power: 5\n"
    "  aim: {x: 1, y: 0, z: 0}\n"
    "--- !u!114 &10\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 0}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: b0000000000000000000000000000004, type: 3}\n"
    "  m_Name: WaitNode\n"
    "  m_EditorClassIdentifier: \n"
    "  state: 0\n"
    "  started: 0\n"
    "  guid: abc\n"
    "  position: {x: 900, y: 900}\n"
    "  duration: 7\n";

/** A task of a project */
const char* const StrikeScript =
    "using UnityEngine;\n"
    "namespace Sample\n"
    "{\n"
    "    /* a task of the project */\n"
    "    [TaskDescription( \"Hits the target\" )]\n"
    "    public class Strike : Action\n"
    "    {\n"
    "        public enum Side { Left, Right = 4 }\n"
    "        [Tooltip( \"How hard, 1 to 9\" )] [Range( 1, 9 )] public int power = 3;\n"
    "        [SerializeField] private float delay = 0.25f;\n"
    "        public Side side = Side.Right;\n"
    "        [HideInInspector] public int hidden;\n"
    "        private int unseen;\n"
    "        public override TaskStatus OnUpdate() { int local = 4; return TaskStatus.Success; }\n"
    "    }\n"
    "}\n";

/** A condition of a project */
const char* const EnemyNearScript =
    "public class EnemyNear : Conditional\n"
    "{\n"
    "    public SharedFloat range = 5;\n"
    "    public SharedGameObject found;\n"
    "}\n";

/** A Behavior Designer tree in a component */
const char* const SentryPrefab =
    "%YAML 1.1\n"
    "%TAG !u! tag:unity3d.com,2011:\n"
    "--- !u!1 &1\n"
    "GameObject:\n"
    "  m_ObjectHideFlags: 0\n"
    "  serializedVersion: 6\n"
    "  m_Component:\n"
    "  - component: {fileID: 2}\n"
    "  - component: {fileID: 3}\n"
    "  m_Layer: 0\n"
    "  m_Name: Sentry\n"
    "  m_TagString: Untagged\n"
    "  m_IsActive: 1\n"
    "--- !u!4 &2\n"
    "Transform:\n"
    "  m_GameObject: {fileID: 1}\n"
    "  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n"
    "  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
    "  m_LocalScale: {x: 1, y: 1, z: 1}\n"
    "  m_Children: []\n"
    "  m_Father: {fileID: 0}\n"
    "--- !u!114 &3\n"
    "MonoBehaviour:\n"
    "  m_ObjectHideFlags: 0\n"
    "  m_GameObject: {fileID: 1}\n"
    "  m_Enabled: 1\n"
    "  m_Script: {fileID: 11500000, guid: 72ebf4a7b2cb3bd4b9a5fae33ab6a2a5, type: 3}\n"
    "  m_Name: \n"
    "  m_EditorClassIdentifier: \n"
    "  mBehaviorSource:\n"
    "    behaviorName: Behavior\n"
    "    behaviorDescription: A guard\n"
    "    mTaskData:\n"
    "      types: []\n"
    "      parentIndex: \n"
    "      startIndex: \n"
    "      variableStartIndex: \n"
    "      JSONSerialization: '{\"EntryTask\":{\"Type\":\"BehaviorDesigner.Runtime.Tasks.EntryTask\",\"NodeData\":{\"Offset\":\"(400,100)\"},\"ID\":0,\"Nam"
    "e\":\"Entry\",\"Instant\":true},\"RootTask\":{\"Type\":\"BehaviorDesigner.Runtime.Tasks.Selector\",\"NodeData\":{\"Offset\":\"(0,100)\",\"Comment\":"
    "\"Fight before patrol\"},\"ID\":1,\"Name\":\"Choose\",\"Instant\":true,\"AbortTypeabortType\":\"None\",\"Children\":[{\"Type\":\"BehaviorDesigner.Runt"
    "ime.Tasks.Sequence\",\"NodeData\":{\"Offset\":\"(-100,100)\"},\"ID\":2,\"Name\":\"Fight\",\"AbortTypeabortType\":\"LowerPriority\",\"Children\":[{\"Ty"
    "pe\":\"EnemyNear\",\"NodeData\":{\"Offset\":\"(-50,100)\"},\"ID\":3,\"Name\":\"Enemy near\",\"SharedFloatrange\":{\"Type\":\"BehaviorDesigner.Runtime."
    "SharedFloat\",\"Name\":null,\"SinglemValue\":12.5},\"SharedGameObjectfound\":{\"Type\":\"BehaviorDesigner.Runtime.SharedGameObject\",\"Name\":\"Enemy"
    "\",\"IsShared\":true,\"GameObjectmValue\":null}},{\"Type\":\"BehaviorDesigner.Runtime.Tasks.FloatComparison\",\"NodeData\":{\"Offset\":\"(50,100)\"},"
    "\"ID\":4,\"Name\":\"Fit\",\"Operationoperation\":\"GreaterThan\",\"SharedFloatfloat1\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":\"H"
    "ealth\",\"IsShared\":true,\"SinglemValue\":0},\"SharedFloatfloat2\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":null,\"SinglemValue\":"
    "10}},{\"Type\":\"Sample.Strike\",\"NodeData\":{\"Offset\":\"(90,100)\"},\"ID\":5,\"Name\":\"Strike\",\"Int32power\":3}]},{\"Type\":\"BehaviorDesigner."
    "Runtime.Tasks.Repeater\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":6,\"Name\":\"Again\",\"SharedIntcount\":{\"Type\":\"BehaviorDesigner.Runtime.Sha"
    "redInt\",\"Name\":null,\"Int32mValue\":2},\"SharedBoolrepeatForever\":{\"Type\":\"BehaviorDesigner.Runtime.SharedBool\",\"Name\":null,\"BooleanmValue"
    "\":false},\"SharedBoolendOnFailure\":{\"Type\":\"BehaviorDesigner.Runtime.SharedBool\",\"Name\":null,\"BooleanmValue\":true},\"Children\":[{\"Type\":"
    "\"BehaviorDesigner.Runtime.Tasks.RandomSequence\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":7,\"Name\":\"Mixed\",\"AbortTypeabortType\":\"None\","
    "\"Int32seed\":0,\"BooleanuseSeed\":false,\"Children\":[{\"Type\":\"BehaviorDesigner.Runtime.Tasks.Wait\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":"
    "8,\"Name\":\"Rest\",\"SharedFloatwaitTime\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":null,\"SinglemValue\":1},\"SharedBoolrandomWai"
    "t\":{\"Type\":\"BehaviorDesigner.Runtime.SharedBool\",\"Name\":null,\"BooleanmValue\":true},\"SharedFloatrandomWaitMin\":{\"Type\":\"BehaviorDesigner."
    "Runtime.SharedFloat\",\"Name\":null,\"SinglemValue\":1},\"SharedFloatrandomWaitMax\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":null,"
    "\"SinglemValue\":3}},{\"Type\":\"BehaviorDesigner.Runtime.Tasks.Log\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":9,\"Name\":\"Say\",\"SharedStringte"
    "xt\":{\"Type\":\"BehaviorDesigner.Runtime.SharedString\",\"Name\":null,\"StringmValue\":\"on patrol\"},\"SharedBoollogError\":{\"Type\":\"BehaviorDesi"
    "gner.Runtime.SharedBool\",\"Name\":null,\"BooleanmValue\":false}}]}]},{\"Type\":\"BehaviorDesigner.Runtime.Tasks.Wait\",\"NodeData\":{\"Offset\":\"(12"
    "0,100)\"},\"ID\":12,\"Name\":\"Off\",\"Disabled\":true,\"SharedFloatwaitTime\":{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":null,\"Sing"
    "lemValue\":9}},{\"Type\":\"Sample.Quorum\",\"NodeData\":{\"Offset\":\"(100,100)\"},\"ID\":10,\"Name\":\"Together\",\"Int32needed\":2,\"Children\":[{"
    "\"Type\":\"BehaviorDesigner.Runtime.Tasks.Idle\",\"NodeData\":{\"Offset\":\"(0,100)\"},\"ID\":11,\"Name\":\"Stand\"}]}]},\"DetachedTasks\":[{\"Type\":"
    "\"BehaviorDesigner.Runtime.Tasks.Wait\",\"NodeData\":{\"Offset\":\"(900,50)\"},\"ID\":13,\"Name\":\"Spare\",\"SharedFloatwaitTime\":{\"Type\":\"Behavi"
    "orDesigner.Runtime.SharedFloat\",\"Name\":null,\"SinglemValue\":4}}],\"Variables\":[{\"Type\":\"BehaviorDesigner.Runtime.SharedFloat\",\"Name\":\"Heal"
    "th\",\"IsShared\":true,\"SinglemValue\":75},{\"Type\":\"BehaviorDesigner.Runtime.SharedGameObject\",\"Name\":\"Enemy\",\"IsShared\":true,\"GameObjectm"
    "Value\":0}]}'\n"
    "      fieldSerializationData:\n"
    "        typeName: []\n"
    "        fieldNameHash: \n"
    "        startIndex: \n"
    "        dataPosition: \n"
    "        unityObjects: []\n"
    "        byteData: \n"
    "        byteDataArray: \n"
    "      Version: 1.6.8\n";

/** The classes of the nodes that are objects, the number of the GUID of a script is its place in the list from 1 */
const char* const NodeClasses[] = { "NodeTree", "RootNode", "SequencerNode", "WaitNode", "RepeatNode", "DebugLogNode", "QuorumNode", "StrikeNode", "TimeoutNode" };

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

/** Writes the files of the tests into an empty folder */
bool
WriteProject( void )
{GUCEF_TRACE;

    MakeWorkFolder( "behavior" );
    bool isWritten = true;
    for ( UInt32 n=0; n<9; ++n )
    {
        const CORE::CString path = CORE::CString( "behavior/Assets/" ) + NodeClasses[ n ] + ".cs";
        isWritten = WriteWorkText( path, CORE::CString( "public class " ) + NodeClasses[ n ] + " {}\n" ) && isWritten;
        isWritten = WriteWorkText( path + ".meta", "fileFormatVersion: 2\nguid: b000000000000000000000000000000" + CORE::UInt32ToString( n + 1 ) + "\n" ) && isWritten;
    }
    isWritten = WriteWorkText( "behavior/Assets/Patrol.asset", GraphAsset ) && isWritten;
    isWritten = WriteWorkText( "behavior/Assets/Guard.asset", TaskAsset ) && isWritten;
    isWritten = WriteWorkText( "behavior/Assets/BinaryDigest.asset", BinaryAsset ) && isWritten;
    isWritten = WriteWorkText( "behavior/Assets/BinarySum.asset", OlderBinaryAsset ) && isWritten;
    isWritten = WriteWorkText( "behavior/Assets/Canvas.asset", CanvasAsset ) && isWritten;
    isWritten = WriteWorkText( "behavior/Assets/Nodes.asset", NodeAssets ) && isWritten;
    isWritten = WriteWorkText( "behavior/Assets/Strike.cs", StrikeScript ) && isWritten;
    isWritten = WriteWorkText( "behavior/Assets/EnemyNear.cs", EnemyNearScript ) && isWritten;
    isWritten = WriteWorkText( "behavior/Assets/Sentry.prefab", SentryPrefab ) && isWritten;
    return isWritten;
}

/*-------------------------------------------------------------------------*/

bool
OpenProject( CAssetPackContext& context, const bool isBehaviorRead )
{GUCEF_TRACE;

    CAssetPackManifest manifest;
    manifest.id = "behavior";
    manifest.source = "/work/behavior";
    manifest.importer = "unity";
    manifest.intermediate = "/work/behavior_intermediate";
    if ( !isBehaviorRead )
        manifest.rules.AddChild( "unity" )->SetAttribute( "importBehaviorTrees", false );
    return context.Open( manifest );
}

/*-------------------------------------------------------------------------*/

bool
ImportAsset( CAssetPackContext& context, CUnityImporter& importer, const CORE::CString& name, const bool isBehaviorRead, CAssetScene& scene, CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString path = "Assets/" + name;
    CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
    importer.GetDefaultSettings( settings );
    if ( !isBehaviorRead )
        settings.FindChild( "unity" )->SetAttribute( "importBehaviorTrees", false );
    scene.name = CVfsPaths::StemOf( path );
    scene.settings = settings;
    report.SelectAsset( path );
    return importer.CanImport( context.ToVfsPath( path ), context ) && importer.Import( context.ToVfsPath( path ), context, scene, report );
}

/*-------------------------------------------------------------------------*/

/** Imports one file of the project with the default settings */
bool
ImportFile( const CORE::CString& name, CAssetScene& scene, CConversionReport& report )
{GUCEF_TRACE;

    CAssetPackContext context;
    CUnityImporter importer;
    return WriteProject() && OpenProject( context, true ) && importer.IndexPack( context ) && ImportAsset( context, importer, name, true, scene, report );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityBehaviorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.Behavior" );

    GUCEF_TESTFW_TESTCASE( "Unity Behavior: both graphs of an asset with their nodes, conditions, variables, notes and types; a class of the project keeps its children and values" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "Patrol.asset", scene, report ) );
        ASSERT_TRUE( IsSame( Describe( scene ),
            "behaviorTree Patrol\n"
            "name=Sequence type=sequence\n"
            "  decorators=(name=Cooldown parameters=(seconds=2.500000) type=cooldown) name=Wait parameters=(waitTime=1.500000 waitTimeKey=Pause) type=wait\n"
            "  decorators=(name=TimeOut parameters=(seconds=3.000000) type=timeLimit) name=Selector type=selector\n"
            "    class=gucef.finish decorators=(name=VariableComparison parameters=(floatValue=20.000000 key=Health operation=less) type=blackboard) name=Condition"
            "alGuard parameters=(result=succeeded) type=external\n"
            "    class=HideAction name=Hide parameters=(AgentKey=Self Place=1,2,3 PlaceKey=Home Speed=4.000000) type=external\n"
            "  name=BranchingCondition type=selector\n"
            "    class=gucef.log decorators=(class=Sample.Tests.IsAlarmedCondition name=IsAlarmed type=external) name=LogMessageToConsole parameters=(text=All clea"
            "r) type=external\n"
            "    decorators=(class=Sample.Tests.IsAlarmedCondition inverse=true name=IsAlarmed type=external) name=RunSubgraph parameters=(tree=Patrol.1) type=runB"
            "ehavior\n"
            "  class=gucef.setValue name=SetVariableValue parameters=(key=Health value=50.000000) type=external\n"
            "  name=ParallelAny parameters=(failureCount=1 successCount=1) type=parallel\n"
            "    name=WaitRange parameters=(randomDeviation=0.500000 waitTime=1.500000) type=wait\n"
            "    decorators=(parameters=(result=succeeded) type=forceResult; name=RepeatUntilFail parameters=(count=0 stopOnFailure=true) type=repeat) name=Navigat"
            "eToLocation parameters=(AgentKey=Self DistanceThreshold=0.500000 Location=1,2,3 LocationKey=Home acceptableRadius=0.500000 key=Home) type=moveTo\n"
            "  name=Random parameters=(attempts=1 childOrder=random) type=selector\n"
            "    class=HideAction decorators=(name=Inverter type=invert) name=Hide parameters=(Speed=4.000000) type=external\n"
            "    class=Sample.Tests.WaitForThreeComposite name=WaitForThree parameters=(Quorum=2) type=externalComposite\n"
            "      name=Wait parameters=(waitTime=1.000000) type=wait\n"
            "      name=Wait parameters=(waitTime=2.000000) type=wait\n"
            "  class=HideAction decorators=(class=Sample.Tests.IsAlarmedCondition flowAbortMode=self inverse=true name=IsAlarmed type=external) name=Hide parameter"
            "s=(Speed=4.000000) type=external\n"
            "blackboard Patrol\n"
            "format=gupbb keys=(baseClass=GameObject name=Self type=object; initialValue=80.000000 name=Health type=float; initialValue=1.500000 instanceSynced=tru"
            "e name=Pause type=float; initialValue=1,2,3 name=Home type=vector) name=Patrol version=1\n"
            "behaviorTreeView Patrol\n"
            "format=gupbtview nodes=(name=Sequence path=0 type=sequence x=10.000000 y=120.000000; class=HideAction name=Hide path=0/1/1 type=external x=-300.000000"
            " y=480.000000) notes=(text=Keep it calm x=500.000000 y=20.000000) placement=manual tree=Patrol version=1\n"
            "behaviorTypes Patrol\n"
            "format=gupbtypes name=Patrol types=(class=HideAction help=The agent hides at a place origin=Assets/Patrol.asset properties=(help=Metres per second nam"
            "e=Speed sourceType=BlackboardVariable<Single> type=float) role=task title=Hide type=external) version=1\n"
            "behaviorTree Patrol.1\n"
            "class=HideAction decorators=(name=Succeeder parameters=(result=succeeded) type=forceResult) name=Hide parameters=(Speed=4.000000) type=external\n"
            "behaviorTypes Patrol.1\n"
            "format=gupbtypes name=Patrol.1 types=(class=HideAction help=The agent hides at a place origin=Assets/Patrol.asset properties=(help=Metres per second n"
            "ame=Speed sourceType=BlackboardVariable<Single> type=float) role=task title=Hide type=external) version=1\n" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class HideAction: 3 objects" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class Sample.Tests.WaitForThreeComposite: 1 objects" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Behavior Designer, JSON form: the order of the tasks, abort types, shared variables, detached and switched off tasks, properties of the scripts" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "Guard.asset", scene, report ) );
        ASSERT_TRUE( IsSame( Describe( scene ),
            "behaviorTree Guard\n"
            "name=Choose type=selector\n"
            "  decorators=(class=EnemyNear flowAbortMode=lowerPriority name=Enemy near parameters=(foundKey=Enemy range=12.500000) type=external; flowAbortMode=low"
            "erPriority name=Fit parameters=(floatValue=10.000000 key=Health operation=greater) type=blackboard) name=Fight type=sequence\n"
            "    class=Sample.Strike name=Strike parameters=(power=3) type=external\n"
            "  decorators=(name=Again parameters=(count=2 stopOnFailure=true) type=repeat) name=Mixed parameters=(childOrder=random) type=sequence\n"
            "    name=Rest parameters=(randomDeviation=1.000000 waitTime=2.000000) type=wait\n"
            "    class=gucef.log name=Say parameters=(text=on patrol) type=external\n"
            "  class=Sample.Quorum name=Together parameters=(needed=2) type=externalComposite\n"
            "    decorators=(parameters=(count=0) type=repeat) name=Stand parameters=(waitTime=1.000000) type=wait\n"
            "blackboard Guard\n"
            "format=gupbb keys=(initialValue=75 name=Health type=float; baseClass=GameObject name=Enemy type=object) name=Guard version=1\n"
            "behaviorTreeView Guard\n"
            "format=gupbtview nodes=(name=Choose path=0 type=selector x=400.000000 y=200.000000; name=Fight path=0/0 type=sequence x=300.000000 y=300.000000; class"
            "=Sample.Strike name=Strike path=0/0/0 type=external x=390.000000 y=400.000000; name=Mixed path=0/1 type=sequence x=400.000000 y=400.000000; name=Rest "
            "path=0/1/0 type=wait x=400.000000 y=500.000000; class=gucef.log name=Say path=0/1/1 type=external x=400.000000 y=500.000000; class=Sample.Quorum name="
            "Together path=0/2 type=externalComposite x=500.000000 y=300.000000; name=Stand path=0/2/0 type=wait x=500.000000 y=400.000000) notes=(text=A guard; na"
            "me=Choose path=0 text=Fight before patrol type=selector) parked=(node=(name=Off parameters=(waitTime=9.000000) type=wait) x=520.000000 y=300.000000; n"
            "ode=(name=Spare parameters=(waitTime=4.000000) type=wait) x=900.000000 y=50.000000) placement=manual tree=Guard version=1\n"
            "behaviorTypes Guard\n"
            "format=gupbtypes name=Guard types=(class=EnemyNear origin=Assets/EnemyNear.cs properties=(default=5 name=range sourceType=SharedFloat type=float; name"
            "=found sourceType=SharedGameObject type=object) role=decorator title=EnemyNear type=external; class=Sample.Strike help=Hits the target origin=Assets/S"
            "trike.cs properties=(default=3 help=How hard, 1 to 9 maximum=9 minimum=1 name=power sourceType=int type=int; default=0.25 name=delay sourceType=float "
            "type=float; choiceValues=(0; 4) choices=(Left; Right) default=4 name=side sourceType=Side type=choice) role=task title=Strike type=external) version=1"
            "\n" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class EnemyNear: 1 objects" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class Sample.Quorum: 1 objects" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Behavior Designer, binary form: both ways to number the names of the properties give the same tree, a property without a known name keeps its bytes" )
    try
    {
        const char* const names[] = { "BinaryDigest.asset", "BinarySum.asset" };
        const char* const expected[] =
        {
            "behaviorTree BinaryDigest\n"
            "name=Main type=sequence\n"
            "  name=Rest parameters=(waitTime=2.500000) type=wait\n"
            "  class=Strike name=Strike parameters=(field_3004187238=000000000000f03f power=7) type=external\n"
            "blackboard BinaryDigest\n"
            "format=gupbb keys=(initialValue=33.000000 name=Health type=float) name=BinaryDigest version=1\n"
            "behaviorTreeView BinaryDigest\n"
            "format=gupbtview nodes=(name=Main path=0 type=sequence y=100.000000; name=Rest path=0/0 type=wait x=-50.000000 y=200.000000; class=Strike name=Strike "
            "path=0/1 type=external x=50.000000 y=200.000000) placement=manual tree=BinaryDigest version=1\n"
            "behaviorTypes BinaryDigest\n"
            "format=gupbtypes name=BinaryDigest types=(class=Strike help=Hits the target origin=Assets/Strike.cs properties=(default=3 help=How hard, 1 to 9 maximu"
            "m=9 minimum=1 name=power sourceType=int type=int; default=0.25 name=delay sourceType=float type=float; choiceValues=(0; 4) choices=(Left; Right) defau"
            "lt=4 name=side sourceType=Side type=choice) role=task title=Strike type=external) version=1\n",
            "behaviorTree BinarySum\n"
            "name=Main type=sequence\n"
            "  name=Rest parameters=(waitTime=2.500000) type=wait\n"
            "  class=Strike name=Strike parameters=(field_1146599073=000000000000f03f power=7) type=external\n"
            "blackboard BinarySum\n"
            "format=gupbb keys=(initialValue=33.000000 name=Health type=float) name=BinarySum version=1\n"
            "behaviorTreeView BinarySum\n"
            "format=gupbtview nodes=(name=Main path=0 type=sequence y=100.000000; name=Rest path=0/0 type=wait x=-50.000000 y=200.000000; class=Strike name=Strike "
            "path=0/1 type=external x=50.000000 y=200.000000) placement=manual tree=BinarySum version=1\n"
            "behaviorTypes BinarySum\n"
            "format=gupbtypes name=BinarySum types=(class=Strike help=Hits the target origin=Assets/Strike.cs properties=(default=3 help=How hard, 1 to 9 maximum=9"
            " minimum=1 name=power sourceType=int type=int; default=0.25 name=delay sourceType=float type=float; choiceValues=(0; 4) choices=(Left; Right) default="
            "4 name=side sourceType=Side type=choice) role=task title=Strike type=external) version=1\n"
        };
        for ( UInt32 i=0; i<2; ++i )
        {
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportFile( names[ i ], scene, report ) );
            ASSERT_TRUE( IsSame( Describe( scene ), expected[ i ] ) );
            ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "whose name the binary form does not tell" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NodeCanvas: the connections give the order of the children, task lists, weights, a dynamic condition, groups and a node without a connection" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "Canvas.asset", scene, report ) );
        ASSERT_TRUE( IsSame( Describe( scene ),
            "behaviorTree Canvas\n"
            "name=Selector parameters=(reactive=true) type=selector\n"
            "  name=Sequencer type=sequence\n"
            "    class=Sample.Tests.Strike name=Strike parameters=(strengthKey=Health title=big) type=external\n"
            "    name=Wait parameters=(waitTime=1.500000) type=wait\n"
            "  decorators=(class=NodeCanvas.Tasks.Conditions.CheckVariable`1[[System.Single, mscorlib]] flowAbortMode=self name=CheckVariable<Single> parameters=(v"
            "ariableKey=Health) type=external; name=Timeout parameters=(seconds=4.000000) type=timeLimit) name=ActionList type=sequence\n"
            "    class=gucef.log name=DebugLogText parameters=(text=hello) type=external\n"
            "    class=gucef.addToNumber name=SetFloat parameters=(amount=5.000000 key=Health) type=external\n"
            "  name=ProbabilitySelector parameters=(childOrder=weighted) type=selector\n"
            "    name=Wait parameters=(waitTime=1.000000) type=wait weight=3.000000\n"
            "    decorators=(name=Inverter type=invert) name=Wait parameters=(waitTime=2.000000) type=wait\n"
            "blackboard Canvas\n"
            "format=gupbb keys=(name=Health type=float) name=Canvas version=1\n"
            "behaviorTreeView Canvas\n"
            "format=gupbtview nodes=(name=Selector path=0 type=selector x=500.000000 y=100.000000; name=Sequencer path=0/0 type=sequence x=300.000000 y=200.000000;"
            " class=Sample.Tests.Strike name=Strike path=0/0/0 type=external x=350.000000 y=300.000000; name=Wait path=0/0/1 type=wait x=250.000000 y=300.000000; n"
            "ame=ActionList path=0/1 type=sequence x=700.000000 y=400.000000; name=ProbabilitySelector path=0/2 type=selector x=900.000000 y=200.000000; name=Wait "
            "path=0/2/0 type=wait x=850.000000 y=300.000000; name=Wait path=0/2/1 type=wait x=950.000000 y=400.000000) notes=(height=250.000000 text=Combat width=3"
            "00.000000 x=200.000000 y=150.000000; name=Selector path=0 text=Top choice type=selector) parked=(node=(name=Wait parameters=(waitTime=8.000000) type=w"
            "ait) x=50.000000 y=900.000000) placement=manual tree=Canvas version=1\n"
            "behaviorTypes Canvas\n"
            "format=gupbtypes name=Canvas types=(class=Sample.Tests.Strike help=Hits the target origin=Assets/Strike.cs properties=(default=3 help=How hard, 1 to 9"
            " maximum=9 minimum=1 name=power sourceType=int type=int; default=0.25 name=delay sourceType=float type=float; choiceValues=(0; 4) choices=(Left; Right"
            ") default=4 name=side sourceType=Side type=choice) role=task title=Strike type=external) version=1\n" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "is switched off" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Nodes that are objects: the children lists give the order, the scripts the classes, an unknown composite keeps its children" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "Nodes.asset", scene, report ) );
        ASSERT_TRUE( IsSame( Describe( scene ),
            "behaviorTree Nodes\n"
            "name=SequencerNode type=sequence\n"
            "  class=gucef.log decorators=(name=RepeatNode parameters=(count=3 stopOnFailure=true) type=repeat) name=DebugLogNode parameters=(text=here) type=exter"
            "nal\n"
            "  name=WaitNode parameters=(waitTime=2.000000) type=wait\n"
            "  class=QuorumNode name=QuorumNode parameters=(needed=2) type=externalComposite\n"
            "    class=StrikeNode name=StrikeNode parameters=(aim=0,1,0 power=4) type=external\n"
            "    class=StrikeNode decorators=(name=TimeoutNode parameters=(seconds=6.000000) type=timeLimit) name=StrikeNode parameters=(aim=1,0,0 power=5) type=ex"
            "ternal\n"
            "blackboard Nodes\n"
            "format=gupbb keys=(initialValue=1 name=alert type=float; initialValue=idle name=label type=string; initialValue=1,2,3 name=goal type=vector) name=Node"
            "s version=1\n"
            "behaviorTreeView Nodes\n"
            "format=gupbtview nodes=(name=SequencerNode path=0 type=sequence y=150.000000; class=gucef.log name=DebugLogNode path=0/0 type=external x=100.000000 y="
            "450.000000; name=WaitNode path=0/1 type=wait x=-100.000000 y=300.000000; class=QuorumNode name=QuorumNode path=0/2 type=externalComposite x=300.000000"
            " y=300.000000; class=StrikeNode name=StrikeNode path=0/2/0 type=external x=250.000000 y=450.000000; class=StrikeNode name=StrikeNode path=0/2/1 type=e"
            "xternal x=350.000000 y=600.000000) notes=(name=SequencerNode path=0 text=In order type=sequence) parked=(node=(name=WaitNode parameters=(waitTime=7.00"
            "0000) type=wait) x=900.000000 y=900.000000) placement=manual tree=Nodes version=1\n"
            "behaviorTypes Nodes\n"
            "format=gupbtypes name=Nodes types=(class=QuorumNode origin=Assets/QuorumNode.cs role=composite title=QuorumNode type=externalComposite; class=StrikeNo"
            "de origin=Assets/StrikeNode.cs role=task title=StrikeNode type=external) version=1\n" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Class StrikeNode: 2 objects" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Prefab: the tree of a component is imported beside the nodes and has the name of its object" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportFile( "Sentry.prefab", scene, report ) );
        ASSERT_TRUE( 1 == scene.nodes.size() );
        CAssetScene asset;
        ASSERT_TRUE( ImportFile( "Guard.asset", asset, report ) );
        ASSERT_TRUE( 4 == scene.dataObjects.size() && 4 == asset.dataObjects.size() );
        if ( 4 == scene.dataObjects.size() && 4 == asset.dataObjects.size() )
        {
            ASSERT_TRUE( scene.dataObjects[ 0 ].name == "Sentry.Sentry" );
            CORE::CString component, file;
            AddOutline( *scene.dataObjects[ 0 ].payload.FindChild( "root" ), "", component );
            AddOutline( *asset.dataObjects[ 0 ].payload.FindChild( "root" ), "", file );
            ASSERT_TRUE( component == file );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: without behavior trees a tree asset is not taken and a prefab has no trees" )
    try
    {
        CAssetPackContext context;
        CUnityImporter importer;
        CAssetScene scene, prefab;
        CConversionReport report;
        ASSERT_TRUE( WriteProject() );
        ASSERT_TRUE( OpenProject( context, false ) );
        ASSERT_TRUE( importer.IndexPack( context ) );
        ASSERT_FALSE( ImportAsset( context, importer, "Guard.asset", false, scene, report ) );
        ASSERT_TRUE( ImportAsset( context, importer, "Sentry.prefab", false, prefab, report ) );
        ASSERT_TRUE( prefab.dataObjects.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
