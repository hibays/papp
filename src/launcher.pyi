__exec_path__: str
__launcher_dir__: str
__runtime_dir__: str

def create_directories(dir: str)-> bool :
	'''创建目录 dir 及其所有父目录
	return True 成功
	return False 失败'''
	...

def create_directory_symlink(target: str, link: str)-> int :
	'''创建目录符号链接 link 指向 target
	return 0 成功
	return 非0 失败'''
	...

def make_junction(target: str, junction: str)-> int :
	'''创建目录 junction 指向 target
	return 0 成功
	return 非0 失败'''
	...

def is_junction(target: str)-> bool :
	'''判断 target 是否为 junction
	return True 是
	return False 否'''
	...

def setenv(name: str, value: str)-> int :
	'''设置环境变量 name 为 value
	return 0 成功
	return 非0 失败'''
	...

def stimu_pipe_run(app_abs_path: str, app_args: str)-> str :
	'''运行 app_abs_path 并将输出返回
	return 输出内容'''
	...

def stimu_pipe_run_stream(app_abs_path: str, app_args: str, stream: bytearray)-> int :
	'''运行 app_abs_path 并将 stream 输出到管道
	return 0 成功
	return 非0 失败'''
	...

def shell_exec(cmd: str, runas: bool=False)-> bool :
	'''执行 cmd 并返回是否成功
	return True 成功
	return False 失败'''
	...

def msgbox(title: str, text: str)-> int :
	'''显示消息框
	return 0 成功
	return 非0 失败'''
	...
