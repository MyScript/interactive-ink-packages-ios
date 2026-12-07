// Copyright @ MyScript. All rights reserved.

#import <Foundation/Foundation.h>
#import <iink/IINKMathSolverController.h>


//==============================================================================
// MathSolverController
//==============================================================================

/**
 * The MathExternalExpression allows to manage an external math expression.
 *
 * @since 4.2
 */
@interface IINKMathExternalExpression : NSObject
{

}

//==============================================================================
#pragma mark - Properties
//==============================================================================

/**
 * The expression original string.
 */
@property (nonatomic, readonly, nonnull) NSString *expression;

/**
 * The list of variable names that can be evaluated.
 * An expression with no syntax error can be evaluated when it contains:
 * - a variable definition
 * - a single (multi-occurrence) undefined variable and no equal sign
 * - an equal sign and two undefined variables, with at least one being a single-occurrence
 * Returns an empty list if expression cannot be evaluated.
 *
 * Note: in case both variables can be evaluated interchangeably, the first returned `IINKMathEvaluationVariables`
 *   will use the (leftmost) isolated variable as output if any.
 *   Example: `"y = cos(x) + 1"` will always return: `{{ in:"x", out:"y" }, { in:"y", out:"x" }}` in that order.
 **/
@property (nonatomic, readonly, nonnull) NSArray<IINKMathEvaluationVariables *> *evaluables;

/**
 * Checks if expression represents a variable definition and returns the associated information.
 * An expression represents a variable definition if it is an equation with a single variable
 * on the left of the equal sign and a valid expression on the right (numeric values have priority).
 * Example: `"a = 1/2"` or `"b = 1/3 = 0.33"`
 */
@property (nonatomic, readonly, nonnull) IINKMathVariableDefinition* variableDefinition;

/**
 * Information about all variables associated with the expression.
 */
@property (nonatomic, readonly, nonnull) NSArray<IINKMathVariableInfo *> *variables;

/**
 * The variables context of the expression, so `setVariablesContext:error:` can restore it later.
 * E.g. once serialized along with `expression`. It holds every variable definition the expression resolves:
 *  * the ones copied from a block by `IINKMathSolverController` `extractExternalExpression:error:`
 *  * the ones set by `setVariableValue:value:error:` or `setVariableExpression:expression:mimeType:error:`, kept apart
 *    from the copied ones, which still apply again once removed
 *
 * It is a JSON string.
 *
 * @since 4.7
 */
@property (nonatomic, readonly, nonnull) NSString *variablesContext;



//==============================================================================
#pragma mark - Methods
//==============================================================================

/**
 * Returns the diagnostic info for the given task.
 *
 * @param task the task to diagnose. Only `"evaluation"` is currently supported.
 * @param overrideConfiguration the extra configuration used.
 * @param error the recipient for the error description object
 *  * IINKErrorInvalidArgument when `task` is invalid.
 *  * IINKErrorInvalidArgument when `overrideConfiguration` is invalid.
 *
 * @return a diagnostic code.
 */
- (nullable IINKMathDiagnosticValue *)getDiagnostic:(nonnull NSString *)task
                              overrideConfiguration:(nullable IINKParameterSet *)overrideConfiguration
                                              error:(NSError * _Nullable * _Nullable)error
                                      NS_SWIFT_NAME(diagnostic(forTask:overrideConfiguration:));


/**
 * Returns the list of points resulting from evaluating the given variables.
 *
 * Example: for `"y = 2x"`, `evaluate(blockId, { in:"x", out:"y" }, -1, 1, 3)`
 *   returns `{ {-1, -2}, {0, 0}, {1, 2} }`
 *
 * @param variables the variables to evaluate.
 * @param from the start of the range to evaluate.
 * @param to the end of the range to evaluate.
 * @param pointCount the number of values to evaluate between `from` and `to`.
 * @param overrideConfiguration the extra configuration used.
 * @param error the recipient for the error description object
 *  * IINKErrorInvalidArgument when `variables` are not evaluables.
 *  * IINKErrorInvalidArgument when `from` or `to` is not a number.
 *  * IINKErrorInvalidArgument when `from` is greater than `to`.
 *  * IINKErrorInvalidArgument when `pointCount` is not in `1..10000`.
 *  * IINKErrorInvalidArgument when `overrideConfiguration` is invalid.
 *
 * @return a list of evaluated points, representing continuous parts of a curve.
 *   With `point.x` being the input value and `point.y` the evaluated variable output (array of array of NSValue holding CGPoint).
 */
- (nullable NSArray<NSArray<NSValue *> *> *)evaluate:(nonnull IINKMathEvaluationVariables *)variables
                                                from:(double)from
                                                  to:(double)to
                                          pointCount:(int)pointCount
                               overrideConfiguration:(nullable IINKParameterSet *)overrideConfiguration
                                               error:(NSError * _Nullable * _Nullable)error
                                         NS_SWIFT_NAME(evaluate(variables:from:to:pointCount:overrideConfiguration:));

/**
 * Returns the value associated with the given variable name.
 *
 * @param name the variable name.
 * @param error the recipient for the error description object
 *  * IINKErrorInvalidArgument if `name` is not an existing variable name.
 *
 * @return a variable value.
 */
- (nullable IINKDoubleValue*)getVariableValue:(nonnull NSString *)name
                                        error:(NSError * _Nullable * _Nullable)error
                                  NS_SWIFT_NAME(getVariableValue(forName:));

/**
 * Sets the value associated with the given variable name.
 *
 * @param name the variable name.
 * @param value the variable value.
 * @param error the recipient for the error description object
 *  * IINKErrorInvalidArgument when `name` is an invalid variable name.
 *  * IINKErrorInvalidArgument when `value` is an invalid variable value.
 */
 - (BOOL)setVariableValue:(nonnull NSString *)name
                    value:(double)value
                    error:(NSError * _Nullable * _Nullable)error
              NS_SWIFT_NAME(setVariableValue(forName:value:));

/**
 * Removes the definition of the given variable name.
 *
 * @param name the variable name.
 * @param error the recipient for the error description object
 *  * IINKErrorInvalidArgument when `name` is an invalid variable name.
 *
 * @return a value that is `YES` if the variable existed, otherwise `NO`, or `nil` on error.
 *
 * @deprecated since 4.7, use `removeVariable:error:` instead.
 */
- (nullable IINKBoolValue *)removeVariableValue:(nonnull NSString *)name
                      error:(NSError * _Nullable * _Nullable)error
                 NS_SWIFT_NAME(removeVariableValue(forName:))
                 DEPRECATED_MSG_ATTRIBUTE("Use removeVariable:error: instead.");

/**
 * Returns what the given variable name is defined as for the expression.
 * This is the definition `getVariableValue:error:` reads, whatever its source:
 *  * set by `setVariableExpression:expression:mimeType:error:`: that expression, e.g. `\frac{1}{2}`
 *  * copied from a block by `IINKMathSolverController` `extractExternalExpression:error:`: as
 *    `IINKMathSolverController` `getVariableExpression:name:mimeType:error:` returned it for that block
 *  * set by `setVariableValue:value:error:`: that value
 *  * a predefined constant: its symbol, e.g. `\pi`
 *
 * @param name the variable name.
 * @param mimeType the MIME type of the returned expression. Only `IINKMimeTypeLaTeX` is currently supported.
 * @param error the recipient for the error description object
 *  * IINKErrorInvalidArgument when `name` is an invalid variable name, or is not defined.
 *  * IINKErrorInvalidArgument when the specified MIME type is not supported.
 *
 * @return the expression the variable is defined as.
 *
 * @since 4.7
 */
- (nullable NSString *)getVariableExpression:(nonnull NSString *)name
                                    mimeType:(IINKMimeType)mimeType
                                       error:(NSError * _Nullable * _Nullable)error
                                 NS_SWIFT_NAME(getVariableExpression(forName:mimeType:));

/**
 * Sets the expression the given variable name is defined as for the expression, as
 * `IINKMathSolverController` `setVariableExpression:name:expression:mimeType:error:` does for a block.
 * It replaces the value set by `setVariableValue:value:error:` for that name, if any, and `removeVariable:error:` removes it.
 * For an expression extracted from a block, it overrides the definition copied from that block, which applies
 * again once removed.
 *
 * An expression that is a number on its own (e.g. `\frac{1}{2}`) gives the variable that value, which
 * `getVariableValue:error:` returns. Any other expression (e.g. `2x + 1`) defines a symbolic variable, substituted
 * by the expression where it is used: it has no value, so `getVariableValue:error:` fails. The variables the expression
 * uses are resolved as the expression resolves its own.
 *
 * @note the expression uses a copy of the `Editor` configuration when it was created: later changes to the `Editor`
 *   configuration do not apply to it. For an expression extracted from a block, the definitions are copied as the
 *   block resolves them then: a symbolic one the configuration does not allow is replaced by what applies instead.
 *
 * @param name the variable name.
 * @param expression the expression the variable is defined as.
 * @param mimeType the MIME type of `expression`. Only `IINKMimeTypeLaTeX` is currently supported.
 * @param error the recipient for the error description object
 *  * IINKErrorInvalidArgument when `name` is an invalid or a predefined variable name.
 *  * IINKErrorInvalidArgument when the specified MIME type is not supported.
 *  * IINKErrorInvalidArgument when `expression` is empty or invalid, or when it uses `name`.
 *  * IINKErrorRuntime when "math.solver.type" is not "symbolic" or
 *    "math.solver.auto-variable-management.allow-symbolic" is `NO`.
 *
 * @return `YES` on success, otherwise `NO`.
 *
 * @since 4.7
 */
- (BOOL)setVariableExpression:(nonnull NSString *)name
                   expression:(nonnull NSString *)expression
                     mimeType:(IINKMimeType)mimeType
                        error:(NSError * _Nullable * _Nullable)error
                  NS_SWIFT_NAME(setVariableExpression(forName:expression:mimeType:));

/**
 * Removes the definition of the given variable name set on the expression,
 * whether by `setVariableValue:value:error:` or `setVariableExpression:expression:mimeType:error:`.
 * For an expression extracted from a block, the definition copied from that block then applies again.
 *
 * @param name the variable name.
 * @param error the recipient for the error description object
 *
 * @return a value that is `YES` if the variable existed, otherwise `NO`, or `nil` on error.
 *
 * @since 4.7
 */
- (nullable IINKBoolValue *)removeVariable:(nonnull NSString *)name
                 error:(NSError * _Nullable * _Nullable)error
           NS_SWIFT_NAME(removeVariable(forName:));

/**
 * Replaces the variables context of the expression with one returned by `variablesContext`.
 * An empty `context` resets it: the expression then resolves no definition, as one created by
 * `IINKMathSolverController` `parseExternalExpression:mimeType:error:`.
 *
 * @param context the variables context, as returned by `variablesContext`, or an empty string to reset it.
 * @param error the recipient for the error description object
 *  * IINKErrorInvalidArgument when `context` is not a valid variables context,
 *    or holds an expression that does not parse with the configuration of the expression.
 *  * IINKErrorRuntime when `context` holds a variable defined by `setVariableExpression:expression:mimeType:error:`
 *    without a numeric value, and "math.solver.type" is not "symbolic" or
 *    "math.solver.auto-variable-management.allow-symbolic" is `NO`.
 *
 * @return `YES` on success, otherwise `NO`.
 *
 * @since 4.7
 */
- (BOOL)setVariablesContext:(nonnull NSString *)context
                      error:(NSError * _Nullable * _Nullable)error
                NS_SWIFT_NAME(setVariablesContext(_:));

@end
