================================================================================
                  MFCApplication3 数据库连接应用概述
===============================================================================
首先我们封装一个数据库类：MySQLDatabase.h/MySQLDatabase.cpp。

在头文件中封装了数据库类的构造函数和析构函数、初始化数据库函数、打开数据库连接函数、
关闭数据库连接函数、执行插入删除更新的sql语句的函数（不需要返回结果集的 SQL）、
执行查询的sql语句的函数（结果通过vector容器传出，外层 vector 是行，内层 vector 是列）、
获取最后插入的id的函数以应对id自增的情况、判断连接是否有效的函数。
私有成员变量m_pMySQL（MySQL 连接句柄即mysql结构的指针）和m_bConnected（连接状态）记录内部状态。
这样我们通过Open()和Close()控制数据库连接的生命周期，IsConnected()可随时检查连接状态。
通过输出参数errorMsg返回错误信息，方便调试和异常处理。

在MySQLDatabase.cpp中我们具体实现了这些函数，通过构造函数，将成员变量m_pMySQL与
m_bConnected分别初始化为nullptr与false，调用close()，实现了析构函数，在程序结束时释放掉资源。

	--对init函数进行实现：
	如果之前就存在数据库连接，我们关闭它，如果不存在已有数据库连接，
	直接调用mysql_init()进行初始化，如果初始化失败，直接返回false，调用mysql_set_character_set()
	设置字符集为gb2312（解决中文乱码问题），如果失败则关闭数据库并返回false。

	--对open函数进行实现：
	先对连接句柄进行检查，无效则调用init函数初始化，调用mysql_real_connected()
	建立连接，提供参数包括：主机名、用户名、密码、数据库名、端口，后面两个参数则是非必要的设为NULL与0，
	连接成功后将m_bConnected设为true，失败则返回false。

	--对close函数进行实现：
	若连接句柄存在，调用mysql_close()关闭连接，清空句柄并更新连接状态。

	--对ExecuteSQL函数进行实现：
	这个函数用于执行执行无返回结果集的 SQL 语句（如插入、更新、删除），
	先检查是否已连接数据库，未连接则返回错误信息，如果已连接调用mysql_query()执行 SQL，
	失败则通过mysql_error()获取错误信息并返回false。

	--对Query函数进行实现：
	这个函数用于执行有返回结果集的SQL语句（如SELECT），并将结果通过参数传出。
	首先我们要清空输出参数（结果集和列名），避免残留数据。如果数据库未连接，直接返回false，
	如果数据库连接了，执行查询语句，调用 MySQL提供给C的API 的mysql_query函数执行输入的SQL语句。
	若执行失败（返回值非0），通过mysql_error(m_pMySQL)获取具体错误信息，存入errorMsg并返回false。
	调用mysql_store_result从 MySQL 服务器获取查询结果集，并且返回MYSQL_RES*类型的结果集指针。
	然后我们有必要对结果集合进行检查：若pResult为nullptr，需要区分两种情况：
		--语法正常情况：输入的 SQL 语句不是查询语句（如INSERT/UPDATE）
		mysql_field_count(m_pMySQL)会返回0，此时返回true。
		--语法错误情况：若确实是查询语句但无结果集，则通过mysql_error获取错误信息，返回false。
	然后我们将对数据进行格式化输出：
		--提取列名：mysql_fetch_field(pResult)：从结果集中逐个获取列信息，含列名、类型等。
		循环获取所有列，将列名（pField->name）存入columns向量中（如["id", "name", "age"]）。
	提取行数据：
		--mysql_fetch_row(pResult)：从结果集中逐个获取行数据，返回MYSQL_ROW类型。
		循环获取所有行，直到返回nullptr（所有行提取完毕）。
	每行处理：
		--mysql_num_fields(pResult)：获取当前结果集的列数（字段数）。
		定义一个rowData向量，用于存储当前行的所有列数据。
	提取列值：
		--循环遍历当前行的每一列（从 0 到numFields-1）。
		row[i]是当前列的值（char*类型），若为nullptr（表示数据库中的NULL），则存入空字符串""，
		否则直接存入值。将当前行的所有列值存入rowData。
	存储行数据：
		--将当前行的rowData（一行的所有列值）存入results二维向量中，
		最终results即为整个结果集（行 × 列）。
	释放资源：调用mysql_free_result释放结果集占用的内存（防止内存泄漏）。
	返回true：表示查询成功，结果已存入results和columns。

	--对GetLastInsertID函数进行实现：
	用于获取最后一次执行INSERT语句时自动生成的自增主键值，调用 MySQL C API 的mysql_insert_id函数，
	传入当前连接句柄，获取最后插入记录的自增 ID 并返回。
	--对IsConnected函数进行实现：
	直接返回类的私有成员变量m_bConnected，验证连接状态。
/////////////////////////////////////////////////////////////////////////////
然后对话框类进行了实现，我们有两个对话框类，一个是输入对话框，一个是主对话框
对于输入对话框，我们在资源文件的MFCApplication3.rc中新建一个dialog，
命名为IDD_MY_INPUT_DIALOG，然后正常绘制ui，自定义命名一些控件，完成后打开后右击添加类，
取类名为MyInputDialog，自动生成的头文件与源文件都不需要进行进一步处理，我们关注主对话框类。

在MFCApplication3Dlg.h中
我们添加了一些私有成员变量：m_strHost;m_strUser;m_strPassword;
m_strDatabase;m_nPort;m_db;m_listSqlInformation（用于关联ListBox控件）;
这是一些数据库中必要的成员变量，主机、用户、密码等。
m_db是之前实现的CMySQLDatabase类的实例，用于执行数据库操作，
m_listSqlInformation是列表控件对象，用于显示 SQL 查询结果。
一个公有的辅助函数ShowResultsInListBox;功能是将数据库查询结果和列名显示到列表控件中。
其他均为自动生成。

在MFCApplication3Dlg.cpp中，我们将整体的实现分为三个部分：
自定义输入对话框类（CMyInputDialog）及辅助函数，用于获取用户的输入。
对话框类的基础函数（构造函数、消息映射、初始化等）这部分基本都是创建时自动生成的。
数据库操作相关的按钮事件处理函数（连接、增删改查等）。

自定义对话框类：
	定义了一个继承自CDialogEx的对话框类，用于创建自定义输入框，成员变量m_strPrompt;m_strTitle;
	m_strValue;m_bPassword;分别用于：提示文本如"请输入用户名:"、对话框标题如"登录"、存储用户
	输入的内容、标记是否为密码框，TRUE则输入内容显示为*，配置对话框的外观和行为，并传递输入结果。

	重写OnInitDialog函数，在对话框显示前完成初始化配置。用于设置标题、提示文本、默认值，
	以及密码框的特殊处理（显示 *）。

	利用 MFC 的 DDX（Dialog Data Exchange）机制，自动同步输入框内容和成员变量。
	当用户点击 “确定” 按钮时，输入框中的内容会自动保存到m_strValue中；打开对话框时，
	m_strValue的默认值会显示在输入框中。

	辅助函数 ShowInputDialog，封装了CMyInputDialog的创建和显示过程，简化上层调用。
	lpszPrompt：提示文本（如 "请输入密码:"）。lpszTitle：对话框标题（如 "插入数据"）。
	strResult：输入输出参数，传入默认值，传出用户输入的内容。bPassword：是否为密码框（默认FALSE）。
	返回TRUE表示用户点击 “确定” 并输入了内容；FALSE表示用户取消操作。

从233行开始，我们逐步定义了数据库操作函数，完善了核心功能，这一部分均为调用封装好的方法比较机械：
	连接数据库（OnBnClickedConnectSql）：
	·通过ShowInputDialog方法弹出多个输入对话框获取数据库连接信息（主机、用户、密码等）
	转换为 MySQL API 所需的字符串格式，调用CMySQLDatabase类的Open方法连接数据库，并提示连接结果。

	关闭数据库连接（OnBnClickedCloseSql）
	·检查当前是否有活跃连接，若有则调用Close方法关闭，否则提示无连接。

	插入数据（OnBnClickedInsertData）
	·先检查有无链接，然后通过ShowInputDialog方法弹出多个输入对话框获取表名、字段名和值，
	构建INSERT语句，调用ExecuteSQL执行，提示成功（含自增 ID）或失败信息。

	删除数据（OnBnClickedDeleteData）
	·获取表名和删除条件（如id=1），构建DELETE语句执行，提示结果。

	更新数据（OnBnClickedUpdateData）
	·获取表名、更新内容（如name='new'）和条件，构建UPDATE语句执行，提示结果。

	查询数据（OnBnClickedSelectData）
	·获取用户输入的查询 SQL（如SELECT * FROM table），调用Query方法执行，
	将结果存储到results（数据行）和columns（列名）中，最后调用ShowResultsInListBox显示到界面。

	显示查询结果（ShowResultsInListBox）
	·将查询结果格式化后显示到 ListBox 控件中，先显示列名（用|分隔），再显示数据行，方便用户查看。

	ListBox 选择事件（OnLbnSelchangeSqlInformation）
	·当用户在 ListBox 中选择某行时，获取选中内容。

/////////////////////////////////////////////////////////////////////////////
