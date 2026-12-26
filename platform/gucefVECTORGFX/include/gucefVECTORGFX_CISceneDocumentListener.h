/*
 *  gucefVECTORGFX: hears of the changes of a scene document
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

#ifndef GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H
#define GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSceneDocument;
class CSceneOperation;

/*-------------------------------------------------------------------------*/

/** hears of the changes of a scene document */
class GUCEF_VECTORGFX_PUBLIC_CPP CISceneDocumentListener
{
    public:

    CISceneDocumentListener( void );

    virtual ~CISceneDocumentListener();

    /** After the change, on the thread that made it. The operation has its author and the previous values */
    virtual void OnOperationApplied( CSceneDocument& document, const CSceneOperation& operation, bool isUndo ) = 0;

    /** The elements were replaced as a whole: after a load, a copy or Clear() */
    virtual void OnDocumentReset( CSceneDocument& document ) = 0;

    private:

    CISceneDocumentListener( const CISceneDocumentListener& src );              /**< not implemented */
    CISceneDocumentListener& operator=( const CISceneDocumentListener& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H ? */
