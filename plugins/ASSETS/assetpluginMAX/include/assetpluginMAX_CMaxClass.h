/*
 *  assetpluginMAX: a class of the class directory of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCLASS_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXCLASS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_MAX_MACROS_H
#include "assetpluginMAX_macros.h"
#define GUCEF_ASSETPLUGIN_MAX_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAX_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A class of the ClassDirectory3 stream of a 3ds Max file. The identity of a class is its pair of class identifiers and
 *  its super class; the name is localised, so it is for messages only. A value type.
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxClass
{
    public:

    Int32 dllIndex;             /**< the plug-in DLL of the class; -1 for a class that is built in */
    UInt32 classIdA;
    UInt32 classIdB;
    UInt32 superClassId;
    CORE::CString name;

    CMaxClass( void );

    /** Whether the class has the identifiers: the pair of class identifiers and the super class */
    bool Is( UInt32 superClass, UInt32 idA, UInt32 idB ) const;

    /** Whether the class is of the super class and has the first class identifier; the second is not looked at */
    bool IsOfFamily( UInt32 superClass, UInt32 idA ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCLASS_H ? */
