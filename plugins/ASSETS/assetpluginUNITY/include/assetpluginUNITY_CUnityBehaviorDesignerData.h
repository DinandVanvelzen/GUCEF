/*
 *  assetpluginUNITY: the tasks and variables of a Behavior Designer tree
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERDATA_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H
#include "gucefBEHAVETREE_CBehaveSourceNode.h"
#define GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVESOURCENODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORREADER_H
#include "assetpluginUNITY_CUnityBehaviorReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The contents of a serialised tree of the "Behavior Designer" package before the conversion: its tasks, its variables and the
 *  assets that it names by number. The two forms that the package writes, JSON and binary, both give this. The places of the
 *  tasks are those in the diagram: the file has them relative to the parent task.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityBehaviorDesignerData
{
    public:

    typedef BEHAVETREE::CBehaveSourceNode::TNodeVector      TNodeVector;
    typedef BEHAVETREE::CBehaveSourceNode::TFieldVector     TFieldVector;
    typedef GUCEF::vector< CUnityReference >                TReferenceVector;

    static const char* const DisabledField;     /**< the property of a task that is switched off */
    static const char* const AbortField;        /**< "abortType" */

    BEHAVETREE::TBehaveSourceNodeNoLockPtr root;    /**< the first task below the entry, NULL for an empty tree */
    TNodeVector detachedTasks;
    TFieldVector variables;
    TReferenceVector objects;                       /**< what the numbers of object properties stand for */
    CORE::CString::StringVector notes;

    CUnityBehaviorDesignerData( void );

    /** Reads the member "mTaskData" of a serialised tree in either form */
    bool Read( const CORE::CDataNode& taskData, CORE::CString& problem );

    /** Sets the place that a task has relative to its parent, "(x,y)" in the file, as the place in the diagram */
    static void Place( BEHAVETREE::CBehaveSourceNode& task, const Float32 x, const Float32 y, const BEHAVETREE::CBehaveSourceNode* parent );

    private:

    bool ReadJson( const CORE::CString& text, CORE::CString& problem );

    BEHAVETREE::TBehaveSourceNodeNoLockPtr ReadTask( const CORE::CDataNode& task, const BEHAVETREE::CBehaveSourceNode* parent, const UInt32 depth );

    BEHAVETREE::CBehaveSourceField ReadVariable( const CORE::CString& name, const CORE::CDataNode& variable );

    /** The type and the name that the key of a property joins without a mark between them, "SharedFloatwaitTime" */
    static void SplitKey( const CORE::CString& key, const CORE::CDataNode* value, CORE::CString& typeName, CORE::CString& name );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORDESIGNERDATA_H ? */
