/**
 *  @author David Gonzalez Ledesma
 **/

#pragma once
#include <string>

class Utils
{
public:
  /**
   * It inits GLEW and default vertex and fragment shaders.
   * @return true when the environment is successfully initialized .
   */
  static bool SetupEnvironment();
  /**
   * It reads the file content.
   * @param _sFilename file's name to read.
   * @return string with the file content.
   */
  static std::string ReadFile(const char* _sFilename);
  /**
   * It concats the extracted path from the first argument with the second argument file name.
   * @param _sExtractPath file to extract the path.
   * @param _sFilename file name to add to the extracted path. If the parameter is nullptr, it will return only the extracted path.
   * @return path and the new file name concatenated.
   */
  static std::string ConcatPathToFile(const char* _sExtractPath, const char* _sFilename = nullptr);
};