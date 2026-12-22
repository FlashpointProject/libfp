// Unit Includes
#include "fp/settings/fp-preferences.h"

// Qx Includes
#include <qx/core/qx-json.h>

// Configure key generator for mappable types
namespace QxJson
{

template<>
QString keygen<QString, Fp::GameDataSource>(const Fp::GameDataSource& value)
{
    return value.name;
};

template<>
QString keygen<QString, Fp::GameMetadataSource>(const Fp::GameMetadataSource& value)
{
    return value.name;
};

}

// Json struct parsing implementation
QX_JSON_STRUCT_OUTSIDE(Fp::AppPathOverride,
    path,
    override,
    enabled
);

QX_JSON_STRUCT_OUTSIDE(Fp::GameDataSource,
    arguments,
    name,
    type
);

QX_JSON_MEMBER_OVERRIDE(Fp::GameDataSource, arguments,
    static Qx::JsonError fromJson(QStringList& arguments, const QJsonValue& jv)
    {
        /* This value is supposed to be a json-array[json-string], but in some releases it was just a string
         * (and preseumably should have been a one element array), so we need to account for both possibilities.
         * This is the same workaround used in fp-services for ServerDaemon aliases, see the TODOs there for more
         * context.
         */
        if(jv.isArray())
        {
            QStringList aliasList;
            auto err = QxJsonPrivate::standardParse<QStringList>(aliasList, jv);
            arguments = aliasList;
            return err;
        }
        else if(jv.isString())
        {
            QString alias;
            auto err = QxJsonPrivate::standardParse<QString>(alias, jv);
            arguments = !alias.isNull() ?  QStringList({alias}) : QStringList();
            return err;
        }
        else // TODO: Make private accessor to type conversion error
        {
            return Qx::JsonError(QxJsonPrivate::ERR_CONV_TYPE.arg(QxJsonPrivate::typeString<QJsonArray>()), Qx::JsonError::TypeMismatch)
            .withContext(QxJson::Array());
        }
    }

    static QJsonArray toJson(const QStringList& arguments)
    {
        Q_UNUSED(arguments);
        qFatal("Never used.");
        return {};
    }
)

QX_JSON_STRUCT_OUTSIDE(Fp::GameMetadataSource,
    baseUrl,
    name
);

QX_JSON_STRUCT_OUTSIDE(Fp::Preferences,
    fpfssBaseUrl,
    gameDataSources,
    gameMetadataSources,
    enablePlaytimeTracking,
    enablePlaytimeTrackingExtreme,
    imageFolderPath,
    logoFolderPath,
    playlistFolderPath,
    jsonFolderPath,
    htdocsFolderPath,
    dataPacksFolderPath,
    onDemandImages,
    onDemandImagesCompressed,
    onDemandBaseUrl,
    appPathOverrides,
    nativePlatforms,
    browserModeProxy,
    server
);

namespace Fp
{

//===============================================================================================================
// PreferencesReader
//===============================================================================================================

//-Constructor--------------------------------------------------------------------------------------------------------
//Public:
PreferencesReader::PreferencesReader(Preferences* targetPreferences, std::shared_ptr<QFile> sourceJsonFile) :
    SettingsReader(targetPreferences, sourceJsonFile)
{}

//-Instance Functions-------------------------------------------------------------------------------------------------
//Private:
Qx::JsonError PreferencesReader::parseDocument(const QJsonDocument& prefDoc)
{
    // Get derivation specific target
    Preferences* targetPreferences = static_cast<Preferences*>(mTargetSettings);

    // Parse
    return Qx::parseJson(*targetPreferences, prefDoc);
}

}
