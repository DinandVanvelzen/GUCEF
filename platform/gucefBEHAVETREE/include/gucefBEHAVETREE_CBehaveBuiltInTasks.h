/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CIEXTERNALDECORATORHANDLER_H
#include "gucefBEHAVETREE_CIExternalDecoratorHandler.h"
#define GUCEF_BEHAVETREE_CIEXTERNALDECORATORHANDLER_H
#endif /* GUCEF_BEHAVETREE_CIEXTERNALDECORATORHANDLER_H ? */

#ifndef GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H
#include "gucefBEHAVETREE_CIExternalTaskHandler.h"
#define GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H
#endif /* GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The external tasks and decorators that every CBehaveTaskRegistry has. A handler that an application registers for one of
 *  the class names replaces it. Tasks, by class name, with their parameters:
 *  - gucef.setValue: key, value (the text form of CBlackboardValue).
 *  - gucef.clearValue: key.
 *  - gucef.addToNumber: key, amount (1); a key that is not set counts as zero.
 *  - gucef.copyValue: key, from; both keys have the same type.
 *  - gucef.log: text; writes the text to the log.
 *  - gucef.finish: result, "succeeded" (default) or "failed".
 *  They finish when they start, and fail when a key does not exist or does not take the value.
 *  Decorators:
 *  - gucef.compareKeys: key, otherKey, operation (equal, notEqual, less, lessOrEqual, greater, greaterOrEqual). Numbers are
 *    compared as numbers, other values only for equality. Keys that do not exist do not compare.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveBuiltInTasks : public CIExternalTaskHandler ,
                                                        public CIExternalDecoratorHandler
{
    public:

    static const CString SetValueClass;         /**< "gucef.setValue" */
    static const CString ClearValueClass;       /**< "gucef.clearValue" */
    static const CString AddToNumberClass;      /**< "gucef.addToNumber" */
    static const CString CopyValueClass;        /**< "gucef.copyValue" */
    static const CString LogClass;              /**< "gucef.log" */
    static const CString FinishClass;           /**< "gucef.finish" */
    static const CString CompareKeysClass;      /**< "gucef.compareKeys" */

    CBehaveBuiltInTasks( void );

    virtual ~CBehaveBuiltInTasks();

    static bool IsTaskClass( const CString& className );

    static bool IsDecoratorClass( const CString& className );

    virtual TBehaveNodeStatus Start( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual TBehaveNodeStatus Tick( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId, const Float32 deltaSeconds ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Abort( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Evaluate( const CString& className, const CORE::CDataNode& parameters, const CBlackboard& blackboard, const CIBehaveAgent& agent, const UInt32 nodeId ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */
